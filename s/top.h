// invoke f(a...). if it indicates P_0 dominance, set p1 true. if it indicates
// P_1 dominance, set p0 true. if it indicates no dominance, set both true.
template <typename F, typename... Args>
decltype(auto) dom_takeup(bool &p0, bool &p1, F&& f, Args&&... a){
  auto dom = std::forward<F>(f)(std::forward<Args>(a)...);
  if(dom < 0){
    p1 = true;
  }else if(dom > 0){
    p0 = true;
  }else{
    p0 = p1 = true;
  }
}

// player 0 is trying a charged move against p1's fast and charged moves
// cnum: slot of charged move (1 or 2, 0 is fast) for player 0
#define bottomhalf_p0charged(r, cnum, a) do{ \
  const auto c = pms[0][s->active[0]].a; \
  simulstate scopy{*s}; \
  dom_takeup(domb[0][cnum], domb[1][0], \
    bottomhalf_charged_fast, &scopy, pms, r, 0, c, cnum, sh1); \
  if(p1c1){ \
    scopy = *s; \
    dom_takeup(domb[0][cnum], domb[1][1], \
      bottomhalf_charged_charged, &scopy, pms, r, c, p1ca1, cnum, 1, sh0, sh1); \
  } \
  if(p1c2){ \
    scopy = *s; \
    dom_takeup(domb[0][cnum], domb[1][2], \
      bottomhalf_charged_charged, &scopy, pms, r, c, p1ca2, cnum, 2, sh0, sh1); \
  } \
}while(0);

int dom_determine(const bool dom[2][TEAMSIZE]){
  bool fdom[2]{};
  if(!dom[0][0] || !dom[0][1] || !dom[0][2]){
      fdom[0] = true;
  }
  if(!dom[1][0] || !dom[1][1] || !dom[1][2]){
      fdom[1] = true;
  }
  if(fdom[0] && fdom[1]){
    std::cerr << "dual dominators" << std::endl; // FIXME should never happen
    throw std::exception();
  }else if(fdom[0]){
    return -1;
  }else if(fdom[1]){
    return 1;
  }
  return 0;
}

// simulate one turn of a 3x3 battle (and by recursion, the entire game subtree).
// we memoize the simulstate and check our cache, in which case we can elide
// said subtree in its entirety. we return the dominator of the subtree: -1 for
// team 0, 0 for no dominator, and 1 for team 1 (it is obvious that one can
// have a subtree with no dominator, e.g. that in which both players are
// immediately kod).
int tophalf(simulstate *s, const pmonstate pms, results &r){
  constexpr uint16_t TICKSMAX = 270 * 2; // four and a half minutes
  const int hp0 = s->hp[0][s->active[0]];
  const int hp1 = s->hp[1][s->active[1]];

  if(++s->ticks >= TICKSMAX){
    ++r.timeouts;
    return 0;
  }
//std::cerr << s->ticks << "] hp0: " << hp0 << " e0: " << s->e[0][s->active[0]]
//          << " hp1: " << hp1 << " e1: " << s->e[1][s->active[1]] << std::endl;
  s->subtimer[0] = s->subtimer[0] ? s->subtimer[0] - 1 : 0;
  s->subtimer[1] = s->subtimer[1] ? s->subtimer[1] - 1 : 0;
  int dom;
  if(!hp0){
    if(hp1){
      dom = handle_one_ko(s, pms, r, 0);
    }else{
      dom = handle_dual_kos(s, pms, r);
    }
  }else if(!hp1){
    dom = handle_one_ko(s, pms, r, 1);
  }else{
    // handle_*_ko{s}() called through to tophalf(), so we only do this if we
    // didn't take one of those paths.
    uint32_t h;
    int ret = check_cache(*s, r, &h, &dom);
    if(ret){
      // there are nine combinations of moves we might need check from the
      // six (2x3) moves in play. a player is dominant if any of their moves
      // are dominant, but we need track the moves individually until th end.
      bool domb[2][TEAMSIZE]{};
      const auto sh0 = s->shields[0];
      const auto sh1 = s->shields[1];
      const auto p0c1 = can_charged1(s, pms, 0);
      const auto p1c1 = can_charged1(s, pms, 1);
      const auto p1ca1 = pms[1][s->active[1]].ca1;
      const auto p0c2 = can_charged2(s, pms, 0);
      const auto p1c2 = can_charged2(s, pms, 1);
      const auto p1ca2 = pms[1][s->active[1]].ca2;
      // p0 tries its charged moves with all of p1's moves (3 combos/path)
      if(p0c1){
        bottomhalf_p0charged(r, 1, ca1);
      }else{
        domb[0][1] = true;
      }
      if(p0c2){
        bottomhalf_p0charged(r, 2, ca2);
      }else{
        domb[0][2] = true;
      }
      // now we have p1 try its charged moves against p0's fast move
      if(p1c1){ // now p1c1 and p0 fast, if p1c1 can happen
        simulstate scopy{*s};
        dom_takeup(domb[0][0], domb[1][1],
            bottomhalf_charged_fast, &scopy, pms, r, 1, p1ca1, 1, sh0);
      }else{
        domb[1][1] = true;
      }
      if(p1c2){ // now p1c2 and p0 fast, if p1c2 can happen
        simulstate scopy{*s};
        dom_takeup(domb[0][0], domb[1][2],
            bottomhalf_charged_fast, &scopy, pms, r, 1, p1ca2, 2, sh0);
      }else{
        domb[1][2] = true;
      }
      // always handle the fast-fast case
      dom_takeup(domb[0][0], domb[1][0], bottomhalf_allfast, s, pms, r);
      // check all six moves to see if either player was dominant
      dom = dom_determine(domb);
      if(ret < 0){
        update_cache(r, h, dom);
      }
    } // cache hit, skip the subtree
  }
  --s->ticks;
//std::cerr << s->ticks << "] " << dom << std::endl;
  return dom;
}
