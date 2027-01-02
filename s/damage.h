inline bool inflict_damage(uint16_t *hp, unsigned damage){
  *hp -= (*hp < damage ? *hp : damage);
  return !!*hp; // return true iff hp > 0
}

// implement damage as a percent of maximum HP. 0 < pct < 100
inline bool inflict_damage_pct(uint16_t *hp, unsigned mhp, unsigned pct){
  auto dam = (mhp * (100 - pct)) / 100;
  return inflict_damage(hp, dam);
}

static inline void accumulate_energy(uint16_t *e, int addend){
  if((*e += addend) > ENERGY_MAX){
    *e = ENERGY_MAX;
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
