inline bool inflict_damage(uint16_t *hp, unsigned damage){
  *hp -= (*hp < damage ? *hp : damage);
  return !!*hp; // return true iff hp > 0
}

static inline void accumulate_energy(uint16_t *e, int addend){
  if((*e += addend) > ENERGY_MAX){
    *e = ENERGY_MAX;
  }
}
