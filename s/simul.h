#ifndef S_SIMUL
#define S_SIMUL

#include <cstdio>
#include <memory>
#include <cstdlib>
#include "../pgotypes.h"

struct results {
  uint64_t wins[2];
  uint64_t draws;
  uint64_t timeouts;
  int dom;
};

using pmonstate = pmon[2][TEAMSIZE];

inline int other_player(int player){
  return !player; // player is always 0 or 1
}

#include "damage.h"

struct simulstate { // dynamic elements
  uint16_t hp[2][TEAMSIZE]; // hp of pokemon
  uint16_t e[2][TEAMSIZE];  // energy of pokemon         [0..100]
  uint8_t turns[2];         // turns left in fast attack   [0..5]
  uint8_t subtimer[2];      // substitution timers        [0..90]
  int8_t buffleva[2];       // active attack buff levels  [-4..4]
  int8_t bufflevd[2];       // active defense buff levels [-4..4]
  uint8_t shields[2];       // number of shields available [0..2]
  uint8_t active[2];        // indexes of active pokémon   [0..2]
  int16_t ticks;            // timer ticks thus far

  simulstate() :
    ticks(0)
  { }

  simulstate(const pmonstate pms) :
    simulstate()
  {
    turns[0] = turns[1] = 0u;
    buffleva[0] = buffleva[1] = 0;
    bufflevd[0] = bufflevd[1] = 0;
    subtimer[0] = subtimer[1] = 1;
    shields[0] = shields[1] = 2;
    active[0] = active[1] = 0;
    calculate_damages(pms);
    for(int p = 0 ; p < 2 ; ++p){
      for(unsigned i = 0 ; i < TEAMSIZE ; ++i){
        hp[p][i] = pms[p][i].s.mhp;
        e[p][i] = 0;
      }
    }
  }

  inline const pmon *activemon(const pmonstate pms, int p) const {
    return &pms[p][active[p]];
  }

  // damage inflicted by player p on player other_player(p) including buffs
  unsigned damage(const pmonstate pms, int p, const attack *a) const {
    const pmon *con = activemon(pms, p);
    const pmon *opp = activemon(pms, other_player(p));
    return calc_damage(con->s, opp->s, a, buffleva[p], bufflevd[other_player(p)]);
  }

  inline int cmp(const pmonstate pms) const {
    const pmon *p0 = &pms[0][active[0]];
    const pmon *p1 = &pms[1][active[1]];
    const float a0 = p0->s.effa;
    const float a1 = p1->s.effa;
    return a0 > a1 ? -1 : a1 > a0 ? 1 : 0;
  }

  // whenever players change or a buff/debuff takes effect we must recalculate
  // the damages of the [4..6] attacks currently in play.
  inline void calculate_damages(const pmonstate pms){
    const pmon *p0 = &pms[0][active[0]];
    const pmon *p1 = &pms[1][active[1]];
    std::cout << "p0f " << damage(pms, 0, p0->fa) <<
      " p0c1 " << damage(pms, 0, p0->ca1);
    if(p0->ca2){
      std::cout << " p0c2 " << damage(pms, 0, p0->ca2);
    }
    std::cout << " p1f " << damage(pms, 1, p1->fa) <<
      " p1c1 " << damage(pms, 1, p1->ca1);
    if(p1->ca2){
      std::cout << " p0c2 " << damage(pms, 1, p1->ca2);
    }
    std::cout << std::endl;
  }

  // don't compare ticks
  inline bool operator==(const simulstate& r) const {
    for(unsigned p = 0 ; p < 2 ; ++p){
      if(turns[p] != r.turns[p] ||
          subtimer[p] != r.subtimer[p] ||
          buffleva[p] != r.buffleva[p] ||
          bufflevd[p] != r.bufflevd[p] ||
          shields[p] != r.shields[p] ||
          active[p] != r.active[p]){
        return false;
      }
      for(unsigned t = 0 ; t < TEAMSIZE ; ++t){
        if(hp[p][t] != r.hp[p][t] ||
            e[p][t] != r.e[p][t]){
          return false;
        }
      }
    }
    return true;
  }

};

inline void subin(simulstate *s, const pmonstate pms, int player, int pos){
  s->active[player] = pos;
  s->buffleva[player] = 0;
  s->bufflevd[player] = 0;
  s->calculate_damages(pms);
}

#include "sift.h"
#include "memo.h"
int tophalf(simulstate *s, const pmonstate pms, results &r);
#include "bottom.h"
#include "ko.h"
#include "top.h"

// since "tales of transformation", the switch timer is 45s (90 turns)
constexpr unsigned long SWITCH_TIMER_TURNS = 90;

bool slow_sim_side(const simulstate &s, const pmonstate pms, int player){
  const pmon *p = &pms[player][s.active[player]];
  const pmon *opp = &pms[other_player(player)][s.active[other_player(player)]];
  if(s.damage(pms, player, p->fa) < opp->s.mhp / 100){
    return true;
  }
  bool enough = false;
  if(s.damage(pms, player, p->ca1) >= opp->s.mhp / 3){
    enough = true;
  }
  if(p->ca2){
    if(s.damage(pms, player, p->ca2) >= opp->s.mhp / 3){
      enough = true;
    }
  }
  return !enough;
}

// detect very long simulations via heuristics, mostly damage vs hp
bool slow_sim(const pmonstate pm, const simulstate &s){
  // we just check the active team members
  if(slow_sim_side(s, pm, 0) || slow_sim_side(s, pm, 1)){
    return true;
  }
  return false;
}

#include <sys/resource.h>
int simulcore(bool nomemo, results &r, const pmonstate pm){
  // disable coredumps at this point, since we allocate a huge amount of memory
  // if not memoizing, leave them alone
  struct rlimit rlim{0, 0};
  if(!nomemo){
    setrlimit(RLIMIT_CORE, &rlim);
  }
  r.wins[0] = r.wins[1] = r.draws = r.timeouts = 0;
  bool valids[2]{false, false};
  for(unsigned i = 0 ; i < TEAMSIZE ; ++i){
    for(unsigned t = 0 ; t < 2 ; ++t){
      if(pm[t][i].s.s){
        if(!pm[t][i].fa || !pm[t][i].ca1){
          throw std::invalid_argument("player lacked required attacks");
        }
        valids[t] = true;
      }
    }
  }
  if(!valids[0] || !valids[1]){
    throw std::invalid_argument("no players were assigned");
  }
  simulstate s{pm};
  if(slow_sim(pm, s)){
    std::cout << "skipping overly slow simulation" << std::endl;
    return 0; // FIXME
  }
  init_cache(nomemo);
  int dom = tophalf(&s, pm, r);
  stop_cache(true);
  std::cout << "p0: " << r.wins[0] << " p1: " << r.wins[1] << " draws: " << r.draws << " tos: " << r.timeouts << std::endl;
  return dom;
}

#include "cache.h"

#endif
