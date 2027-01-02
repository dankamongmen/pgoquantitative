#ifndef S_UNIQUE_H
#define S_UNIQUE_H

// implementation of unique behaviors

// aegislash shield's fast attacks always do 1 damage and generate 6 energy,
// but retain their usual durations.
void aegislash_shield_fast(simulstate *s, const pmonstate pms, int player){
  accumulate_energy(&s->e[player][s->active[player]], 6);
  int op = other_player(player);
  // aegislash shield always does damage of 1 with its fast attack
  inflict_damage(&s->hp[op][s->active[op]], 1);
}

#endif
