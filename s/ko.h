// handle the case where one and only one player was knocked out.
int handle_one_ko(simulstate *s, const pmonstate pms, results &r, int player){
  bool replaced = false;
  if(s->turns[other_player(player)]){ // end fast move and credit any energy
    s->turns[other_player(player)] = 0;
    accumulate_energy(&s->e[other_player(player)][s->active[other_player(player)]],
      s->activemon(pms, other_player(player))->fa->energytrain);
  }
  int dom = DOM_UNINIT;
  for(unsigned p = 0 ; p < TEAMSIZE ; ++p){
    if(s->hp[player][p]){
      simulstate snew = *s;
      subin(&snew, pms, player, p);
      dom = unite_doms(dom, tophalf(&snew, pms, r));
      replaced = true;
    }
  }
  if(!replaced){
    ++r.wins[other_player(player)];
    return other_player(player) ? 1 : -1;
  }
  return dom;
}

// both active contestants just got knocked out
int handle_dual_kos(simulstate *s, const pmonstate pms, results &r){
  s->buffleva[0] = s->buffleva[1] = 0;
  s->bufflevd[0] = s->buffleva[1] = 0;
  bool foundq = false;
  bool foundp = false;
  s->turns[0] = s->turns[1] = 0;
  int dom = DOM_UNINIT;
  for(unsigned p = 0 ; p < TEAMSIZE ; ++p){
    if(s->hp[0][p]){
      foundp = true;
      for(unsigned q = 0 ; q < TEAMSIZE ; ++q){
        if(s->hp[1][q]){
          foundq = true;
          simulstate snew = *s;
          subin(&snew, pms, 0, p);
          subin(&snew, pms, 1, q); // runs calculate_damages twice =[
          dom = unite_doms(dom, tophalf(&snew, pms, r));
        }
      }
    }
  }
  if(foundp){ // player 0 had more
    if(!foundq){ // player 1 did not; p0 wins
      ++r.wins[0];
      return -1;
    } // player 1 also had more, no result
  }else{ // need check to see if p1 had more
    for(unsigned q = 0 ; q < TEAMSIZE ; ++q){
      if(s->hp[1][q]){ // p1 did, they win
        ++r.wins[1];
        return 1;
      }
    }
    ++r.draws; // zorn, all dead
    return 0;
  }
  return dom;
}

int handle_timeout(const simulstate *s, const pmonstate pms, results &r){
  int standing[2];
  float hppct[2];
  for(auto t = 0 ; t < 2 ; ++t){
    standing[t] = 0;
    float sumremain = 0; // sum of remaining hp
    float sumtotal = 0;  // sum of total hp
    for(unsigned i = 0 ; i < TEAMSIZE ; ++i){
      if(s->hp[t][i]){
        ++standing[t];
        sumremain += s->hp[t][i];
      }
      sumtotal += pms[t][i].s.mhp;
    }
    hppct[t] = sumremain / sumtotal;
  }
  // first tiebreaker: who has more standing mons
  if(standing[0] > standing[1]){
    ++r.wins[0];
    return -1;
  }
  if(standing[1] > standing[0]){
    ++r.wins[1];
    return 1;
  }
  // second tiebreaker: who has greater % of hp remaining
  // (presumably sum of remaining / sum of maximum, but unsure)
  if(hppct[0] > hppct[1]){
    ++r.wins[0];
    return -1;
  }
  if(hppct[1] > hppct[0]){
    ++r.wins[1];
    return 1;
  }
  // otherwise it's a true tie
  ++r.draws;
  return 0;
}
