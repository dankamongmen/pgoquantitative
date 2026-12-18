// cnum: slot of charged move (1 or 2, 0 is fast)
#define bottomhalf_p0charged(cnum, cond, a) do{ \
  if(cond){ \
    const auto c = pmons[0][s->active[0]].a; \
    memcpy(&scopy, s, sizeof(*s)); \
    bottomhalf_charged_fast(&scopy, 0, c, cnum, sh1); \
    if(p1c1){ \
      memcpy(&scopy, s, sizeof(*s)); \
      dom = unite_doms(dom, bottomhalf_charged_charged(&scopy, c, p1ca1, cnum, 1, sh0, sh1)); \
    } \
    if(p1c2){ \
      memcpy(&scopy, s, sizeof(*s)); \
      dom = unite_doms(dom, bottomhalf_charged_charged(&scopy, c, p1ca2, cnum, 2, sh0, sh1)); \
    } \
  } \
}while(0);

// simulate one turn of a 3x3 battle (and by recursion, the entire game subtree).
// we memoize the simulstate and check our cache, in which case we can elide
// said subtree in its entirety. we return the dominator of the subtree: -1 for
// team 0, 0 for no dominator, and 1 for team 1 (it is obvious that one can
// have a subtree with no dominator, e.g. that in which both players are
// immediately kod).
int tophalf(simulstate *s){
  constexpr uint16_t TICKSMAX = 270 * 2; // four and a half minutes
  const int hp0 = s->hp[0][s->active[0]];
  const int hp1 = s->hp[1][s->active[1]];

  if(++s->ticks >= TICKSMAX){
    ++resglobal.timeouts;
    return 0;
  }
  s->subtimer[0] = s->subtimer[0] ? s->subtimer[0] - 1 : 0;
  s->subtimer[1] = s->subtimer[1] ? s->subtimer[1] - 1 : 0;
  int dom;
  // FIXME need continue to run following handle_*_ko{s}() unless dom is set!
  if(!hp0){
    if(hp1){
      dom = handle_one_ko(s, 0);
    }else{
      dom = handle_dual_kos(s);
    }
  }else if(!hp1){
    dom = handle_one_ko(s, 1);
  }else{
    uint32_t h;
    int ret = check_cache(s, &h);
    if(ret){
      const auto sh0 = s->shields[0];
      const auto sh1 = s->shields[1];
      const auto p0c1 = can_charged1(s, 0);
      const auto p1c1 = can_charged1(s, 1);
      const auto p1ca1 = pmons[1][s->active[1]].ca1;
      const auto p0c2 = can_charged2(s, 0);
      const auto p1c2 = can_charged2(s, 1);
      const auto p1ca2 = pmons[1][s->active[1]].ca2;
      simulstate scopy;
      dom = DOM_UNINIT;
      bottomhalf_p0charged(1, p0c1, ca1);
      bottomhalf_p0charged(2, p0c2, ca2);
      if(p1c1){ // now p1c1 and p0 fast, if p1c1 can happen
        memcpy(&scopy, s, sizeof(*s));
        dom = unite_doms(dom, bottomhalf_charged_fast(&scopy, 1, p1ca1, 1, sh0));
      }
      if(p1c2){ // now p1c2 and p0 fast, if p1c2 can happen
        memcpy(&scopy, s, sizeof(*s));
        dom = unite_doms(dom, bottomhalf_charged_fast(&scopy, 1, p1ca2, 2, sh0));
      } // always handle the fast-fast case
      dom = unite_doms(dom, bottomhalf_allfast(s));
      resglobal.dom = dom;
      if(ret < 0){
        update_cache(h);
      }
    }else{ // cache hit, skip the subtree
      dom = resglobal.dom;
    }
  }
  --s->ticks;
  return dom;
}
