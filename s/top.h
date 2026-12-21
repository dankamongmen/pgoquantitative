// cnum: slot of charged move (1 or 2, 0 is fast) for player 0
#define bottomhalf_p0charged(r, cnum, cond, a) do{ \
  if(cond){ \
    const auto c = pms[0][s->active[0]].a; \
    simulstate scopy{*s}; \
    dom = unite_doms(dom, bottomhalf_charged_fast(&scopy, pms, r, 0, c, cnum, sh1)); \
    if(p1c1){ \
      scopy = *s; \
      dom = unite_doms(dom, bottomhalf_charged_charged(&scopy, pms, r, c, p1ca1, cnum, 1, sh0, sh1)); \
    } \
    if(p1c2){ \
      scopy = *s; \
      dom = unite_doms(dom, bottomhalf_charged_charged(&scopy, pms, r, c, p1ca2, cnum, 2, sh0, sh1)); \
    } \
  } \
}while(0);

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
      const auto sh0 = s->shields[0];
      const auto sh1 = s->shields[1];
      const auto p0c1 = can_charged1(s, pms, 0);
      const auto p1c1 = can_charged1(s, pms, 1);
      const auto p1ca1 = pms[1][s->active[1]].ca1;
      const auto p0c2 = can_charged2(s, pms, 0);
      const auto p1c2 = can_charged2(s, pms, 1);
      const auto p1ca2 = pms[1][s->active[1]].ca2;
      dom = DOM_UNINIT;
      bottomhalf_p0charged(r, 1, p0c1, ca1);
      bottomhalf_p0charged(r, 2, p0c2, ca2);
      if(p1c1){ // now p1c1 and p0 fast, if p1c1 can happen
        simulstate scopy{*s};
        dom = unite_doms(dom, bottomhalf_charged_fast(&scopy, pms, r, 1, p1ca1, 1, sh0));
      }
      if(p1c2){ // now p1c2 and p0 fast, if p1c2 can happen
        simulstate scopy{*s};
        dom = unite_doms(dom, bottomhalf_charged_fast(&scopy, pms, r, 1, p1ca2, 2, sh0));
      } // always handle the fast-fast case
      dom = unite_doms(dom, bottomhalf_allfast(s, pms, r));
      if(ret < 0){
        update_cache(r, h, dom);
      }
    } // cache hit, skip the subtree
  }
  --s->ticks;
  return dom;
}
