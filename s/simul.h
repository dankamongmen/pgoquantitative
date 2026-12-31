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

#include "damage.h"

struct simulstate { // dynamic elements
  uint16_t hp[2][TEAMSIZE]; // hp of pokemon
  uint16_t e[2][TEAMSIZE];  // energy of pokemon         [0..100]
  uint16_t dam[2][TEAMSIZE];// precalc damage for attacks (for convenience)
  uint8_t turns[2];         // turns left in fast attack   [0..5]
  uint8_t subtimer[2];      // substitution timers        [0..90]
  int8_t buffleva[2];       // active attack buff levels  [-4..4]
  int8_t bufflevd[2];       // active defense buff levels [-4..4]
  uint8_t shields[2];       // number of shields available [0..2]
  uint8_t active[2];        // indexes of active pokémon   [0..2]
  int16_t ticks;            // timer ticks thus far
  int cmp;                  // <=> for charged move prio

  simulstate() :
    ticks(0),
    cmp(0)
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

  // whenever players change or a buff/debuff takes effect we must recalculate
  // the damages of the [4..6] attacks currently in play.
  inline void calculate_damages(const pmonstate pms){
    const pmon *p0 = &pms[0][active[0]];
    const pmon *p1 = &pms[1][active[1]];
    dam[0][0] = calc_damage(p0->s, p1->s, p0->fa, buffleva[0], bufflevd[1]);
    dam[0][1] = calc_damage(p0->s, p1->s, p0->ca1, buffleva[0], bufflevd[1]);
    if(p0->ca2){
      dam[0][2] = calc_damage(p0->s, p1->s, p0->ca2, buffleva[0], bufflevd[1]);
    }else{
      dam[0][2] = 0;
    }
    dam[1][0] = calc_damage(p1->s, p0->s, p1->fa, buffleva[1], bufflevd[0]);
    dam[1][1] = calc_damage(p1->s, p0->s, p1->ca1, buffleva[1], bufflevd[0]);
    if(p1->ca2){
      dam[1][2] = calc_damage(p1->s, p0->s, p1->ca2, buffleva[1], bufflevd[0]);
    }else{
      dam[1][2] = 0;
    }
    std::cout << "p0f " << dam[0][0] <<
      " p0c1 " << dam[0][1] <<
      " p0c2 " << dam[0][2] <<
      " p1f " << dam[1][0] <<
      " p1c1 " << dam[1][1] <<
      " p1c2 " << dam[1][2] << std::endl;
    const float a0 = p0->s.effa;
    const float a1 = p1->s.effa;
    cmp = a0 > a1 ? -1 : a1 > a0 ? 1 : 0;
  }

  // don't compare cmp or dam
  inline bool operator==(const simulstate& r) {
    /*if(ticks != r.ticks){
      return false;
    }*/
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

inline int other_player(int player){
  return !player; // player is always 0 or 1
}

inline const pmon *activemon(const simulstate *s, const pmonstate pms, int p){
  return &pms[p][s->active[p]];
}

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

bool slow_sim_side(unsigned hp, unsigned fd, unsigned c1d, unsigned c2d){
  unsigned cmax = c1d > c2d ? c1d : c2d;
  if(cmax < hp / 3 && fd <= 3){
    return true;
  }
  return false;
}

// detect very long simulations via heuristics, mostly damage vs hp
bool slow_sim(const pmonstate pm, const simulstate &s){
  // we just check the active team members
  const pmon *p0 = &pm[0][s.active[0]];
  const pmon *p1 = &pm[1][s.active[1]];
  if(slow_sim_side(p0->s.mhp, s.dam[1][0], s.dam[1][1], s.dam[1][2]) ||
     slow_sim_side(p1->s.mhp, s.dam[0][0], s.dam[0][1], s.dam[0][2])){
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
