#include "unique.h"

// if no fast attack is ongoing, launch one. either way, decrement turns. if
// the attack concludes as a result, inflict damage and add energy.
void account_fast_move(simulstate *s, const pmonstate pms, int player){
  if(!s->turns[player]){
    s->turns[player] = s->activemon(pms, player)->fa->turns;
  }
  if(--s->turns[player] == 0){
    if(s->is_aegislash_shield(player)){
      aegislash_shield_fast(s, player);
    }else{
      accumulate_energy(&s->e[player][s->active[player]],
        s->activemon(pms, player)->fa->energytrain);
      int op = other_player(player);
      inflict_damage(&s->hp[op][s->active[op]], s->damage(pms, player, s->activemon(pms, player)->fa));
    }
  }
}

void inflict_charged_effect(unsigned chance, int eff, int8_t *lev){
  if(chance){ // if 0 < chance < 1000, we need simulate both paths FIXME
    if((*lev += eff) > MAXCHARGEDBUFF){
      *lev = MAXCHARGEDBUFF;
    }else if(*lev < -MAXCHARGEDBUFF){
      *lev = -MAXCHARGEDBUFF;
    }
  }
}

void inflict_effect(simulstate *s, int p, const attack *a, int op){
  inflict_charged_effect(a->chance_user_attack, a->user_attack, &s->buffleva[p]);
  inflict_charged_effect(a->chance_user_defense, a->user_defense, &s->bufflevd[p]);
  inflict_charged_effect(a->chance_opp_attack, a->opp_attack, &s->buffleva[op]);
  inflict_charged_effect(a->chance_opp_defense, a->opp_defense, &s->bufflevd[op]);
}

// returns false if we KO the opponent. a must be a charged move, and the
// player must have sufficient energy. oshield may only be set if the
// opponent has a shield. aid is index into s->dam[player].
inline bool throw_charged_move(simulstate *s, const pmonstate pms, int p,
                               const attack *a, bool oshield){
  assert(charged_attack_p(*a));
  if(s->is_aegislash_shield(p)){
    s->become_aegislash_sword(p);
  }
  if(s->is_cramorant_baseform(p)){
    s->become_cramorant_altform(pms, p, a);
  }
  int op = other_player(p);
  accumulate_energy(&s->e[p][s->active[p]], a->energytrain);
  inflict_effect(s, p, a, op);
  // we don't copy the simulstate here because this branch exits at its end.
  // the forking has already been performed at a higher level.
  if(oshield){
    --s->shields[other_player(p)];
    if(s->is_aegislash_sword(other_player(p))){
      s->become_aegislash_shield(other_player(p));
    }
    return inflict_damage(&s->hp[op][s->active[op]], 1);
  }
  // cramorant only switches back to baseform when hit; shielded doesn't count
  if(s->is_cramorant_altform(op)){
    s->become_cramorant_baseform(op, true);
  }
  return inflict_damage(&s->hp[op][s->active[op]], s->damage(pms, p, a));
}

inline int bottomhalf_allfast(simulstate *s, const pmonstate pms, results &r){
  account_fast_move(s, pms, 0);
  account_fast_move(s, pms, 1);
  return tophalf(s, pms, r);
}

constexpr auto DOM_UNINIT = INT_MAX;

// combine two dominator values, where the first might be uninitialized
// (DOM_UNINIT). unequal dominators cancel to 0.
inline int unite_doms(int d0, int d1){
  if(d1 == DOM_UNINIT){
    return d0;
  }else if(d0 == DOM_UNINIT){
    return d1;
  }
  if(d0 == d1){
    return d1;
  }
  return 0;
}

// to handle the potentially-shielded vs fast case, we need know which player
// is throwing the charged attack. d1 cannot be DOM_UNINIT.
inline int bias_doms(int player, int d0, int d1){
  if(d0 == DOM_UNINIT){
    return d1;
  }else if(player == 1){  // prefer player 0
    if(d0 < 0 || d1 < 0){
      return -1;
    }
  }else if(player == 0){  // prefer player 1
    if(d0 > 0 || d1 > 0){
      return 1;
    }
  }
  if(d0 == d1){
    return d1;
  }
  return 0;
}

// one player (player) is throwing a charged attack (c)
// aid is index into s->dam[player] to determine damage of c.
// if shielded > 0, opponent has a shield remaining, and we simulate both
// shielded and unshielded options. otherwise, simulate only unshielded.
// to simulate shielded case, we just recurse with shielded set to 0.
// our base case calls throw_charged_move(), and then runs the next tick
// of the simulation. so this can represent one or two paths.
inline int bottomhalf_charged_fast(simulstate *s, const pmonstate pms, results &r,
                                   int player, const attack *c,
                                   int shielded){
  int dom = DOM_UNINIT;
  if(shielded){
    simulstate scopy = *s;
    dom = bottomhalf_charged_fast(&scopy, pms, r, player, c, 0);
  }
  if(throw_charged_move(s, pms, player, c, shielded)){
    s->turns[other_player(player)] = 1; // charged concludes opposing fast move
    account_fast_move(s, pms, other_player(player));
  }
  return bias_doms(player, dom, tophalf(s, pms, r));
}

// pass three 2-vectors of player id, attacks used/aids, and shield state.
// both players are throwing a charged move, and the order has been
// determined. ps[0] will be throwing first.
inline int bottomhalf_cc_ordered(simulstate *s, const pmonstate pms, results &r,
                                 const int *ps, const attack **as,
                                 const int *aids, const int *ss){
  int dom = DOM_UNINIT;
  if(ss[0]){
    simulstate scopy = *s;
    int sss[2] = { 0, ss[1] };
    dom = bottomhalf_cc_ordered(&scopy, pms, r, ps, as, aids, sss);
  }
  if(throw_charged_move(s, pms, ps[0], as[0], ss[0])){
    throw_charged_move(s, pms, ps[1], as[1], ss[1]);
  }
  return bias_doms(ps[0], dom, tophalf(s, pms, r));
}

// both players are throwing a charged move. cmp will come into play. if cmp is
// a tie, it's a coin flip, and we must simulate both orders. dominance
// requires both paths in such a case, so use unite_doms().
inline int bottomhalf_charged_charged(simulstate *s, const pmonstate pms, results &r,
                                      const attack *p0c, const attack *p1c,
                                      int aid0, int aid1,
                                      int p0shield, int p1shield){
  int ps[2], ss[2], aids[2];
  const attack *as[2];

  int dom = DOM_UNINIT;
  as[0] = p0c; as[1] = p1c;
  aids[0] = aid0; aids[1] = aid1;
  ss[0] = p1shield; ss[1] = p0shield;
  ps[0] = 0; ps[1] = 1;
  if(s->cmp(pms) == 0){ // simulate both paths
    simulstate s2 = *s;
    dom = bottomhalf_cc_ordered(&s2, pms, r, ps, as, aids, ss);
  }
  if(s->cmp(pms) >= 0){
    as[0] = p1c; as[1] = p0c;
    aids[0] = aid1; aids[1] = aid0;
    ss[0] = p0shield; ss[1] = p1shield;
    ps[0] = 1; ps[1] = 0;
  }
  return unite_doms(dom, bottomhalf_cc_ordered(s, pms, r, ps, as, aids, ss));
}
