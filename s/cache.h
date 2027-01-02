#ifndef S_CACHE_H
#define S_CACHE_H

// we have 28 bits of discriminant. compared to 24, 28 adds significant startup
// time due to allocation / initialization, but also handles large trees
// substantially better.
constexpr auto MEMOMASK = 0xfffffff;
constexpr unsigned long CACHEELEMS = MEMOMASK + 1;

struct cacheelem {
  simulstate s;
  results r;
};

enum cachetag {
  ELEMINIT, // element has never been touched
  ELEMOPEN, // element is open and waiting to be closed
  ELEMSET,  // element is fully prepared for use
};

// we only have to initialize the tags, so keep them distinct
static cacheelem *elems;
static cachetag *tags;

static uint64_t cache_opens;  // opened a cache element
static uint64_t cache_hits;   // was set and valid for us
static uint64_t cache_misses; // was set but not us
static uint64_t cache_late;   // was open when we looked it up
static uint64_t cache_used;   // elements used

// We use the lower two bits of both fast attack turn counters, the
// lower five bits of each energy tally, and the lower six bits of
// each HP to get a lookup. We must then verify that the full state matches.
inline uint32_t hash_simulstate(const simulstate &s){
  uint64_t h[2];
  lmmh_x64_128(&s, sizeof(s), 0, h);
  h[1] &= MEMOMASK;
  return h[1];
}

void init_cache(bool nomemo){
  if(!nomemo){
//std::cout << "cache elem size: " << sizeof(*elems) << "b" << std::endl;
    try{
      // only need to initialize tags
      elems = new cacheelem[CACHEELEMS];
      tags = new cachetag[CACHEELEMS]{};
//std::cout << "cache elements: " << CACHEELEMS << std::endl;
    }catch(std::bad_alloc &e){
      std::cerr << "no cache for you, sorry" << std::endl;
      elems = nullptr;
      tags = nullptr;
    }
  }
  cache_opens = cache_hits = cache_misses = cache_late = cache_used = 0;
}

void init_elem(cacheelem &elem, cachetag &state, const simulstate &s, const results &r){
  memcpy(&elem.s, &s, sizeof(s));
  memcpy(&elem.r, &r, sizeof(r));
  state = ELEMOPEN;
  ++cache_opens;
}

int check_cache(const simulstate &s, results &r, uint32_t *h, int *dom){
  if(!elems){
    return -1;
  }
  *h = hash_simulstate(s);
  if(*h >= CACHEELEMS){
    std::cerr << "specified element " << *h << " of " << CACHEELEMS << std::endl;
    throw std::exception();
  }
  cacheelem &elem = elems[*h];
  if(tags[*h] == ELEMINIT){
    init_elem(elem, tags[*h], s, r);
    ++cache_used;
    return -1;
  }
  // if we got here, element must be set. check if it's valid for us. if not,
  // we'll blow it away.
  if(elem.s != s){
    ++cache_misses;
    if(tags[*h] == ELEMOPEN){
      return 1;
    }
    init_elem(elem, tags[*h], s, r);
    return -1;
  }
  if(tags[*h] == ELEMOPEN){
    ++cache_late;
    return 1;
  }
  if(~0ULL - r.wins[0] < elem.r.wins[0]){
    std::cerr << "team 0 wins overflowed" << std::endl;
    throw std::exception();
  }
  r.wins[0] += elem.r.wins[0];
  if(~0ULL - r.wins[1] < elem.r.wins[1]){
    std::cerr << "team 1 wins overflowed" << std::endl;
    throw std::exception();
  }
  r.wins[1] += elem.r.wins[1];
  if(~0ULL - r.draws < elem.r.draws){
    std::cerr << "draws overflowed" << std::endl;
    throw std::exception();
  }
  r.draws += elem.r.draws;
  *dom = elem.r.dom;
  ++cache_hits;
  return 0;
}

void update_cache(results &r, uint32_t h, int dom){
  if(elems){
    cacheelem &elem = elems[h];
    if(tags[h] != ELEMOPEN){
      std::cerr << "error: state was " << tags[h] << " for " << h << std::endl;
      throw std::exception();
    }
    elem.r.wins[0] = r.wins[0] - elem.r.wins[0];
    elem.r.wins[1] = r.wins[1] - elem.r.wins[1];
    elem.r.draws = r.draws - elem.r.draws;
    elem.r.dom = dom;
    tags[h] = ELEMSET;
  }
}

int stop_cache(bool verbose){
  if(elems){
    if(verbose){
      std::cout << "hits: " << cache_hits << " misses: " << cache_misses
        << " opens: " << cache_opens << " late: " << cache_late << std::endl;
      std::cout << " used: " << cache_used << "/" << CACHEELEMS << std::endl;
    }
    delete[] elems;
  }
  return 0;
}

#endif
