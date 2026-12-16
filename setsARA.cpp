#include "html.h"
#include <set>

// split t up into distinct typing populations
void split_tset(std::vector<typeset> &tsets, const typeset &t){
  std::set<std::pair<pgo_types_e, pgo_types_e>> pops;
  for(const auto *s : t.learnpop){
    std::pair<pgo_types_e, pgo_types_e> p0{s->t1, s->t2};
    std::pair<pgo_types_e, pgo_types_e> p1{s->t2, s->t1};
    if(pops.find(p0) == pops.end() && pops.find(p1) == pops.end()){
      pops.emplace(s->t1, s->t2);
      tsets.emplace_back(t.t0, t.t1, t.plustype, s->t1, s->t2,
                         species_begin(), species_end());
    }
  }
  for(const auto m : t.learnpopm){
    std::pair<pgo_types_e, pgo_types_e> p0{m->t1, m->t2};
    std::pair<pgo_types_e, pgo_types_e> p1{m->t2, m->t1};
    if(pops.find(p0) == pops.end() && pops.find(p1) == pops.end()){
      pops.emplace(m->t1, m->t2);
      tsets.emplace_back(t.t0, t.t1, t.plustype, m->t1, m->t2,
                         species_begin(), species_end());
    }
  }
}

// build all attack sets effected by the population iterated over through begin..end.
void build_pop_typesets(speciesit begin, speciesit end, std::vector<typeset> &tsets){
  // first, build the 171 functionally distinct typings of 1 or 2 types...
  for(pgo_types_e t0 = TYPESTART ; t0 < TYPECOUNT ; ++t0){
    for(pgo_types_e t1 = t0 ; t1 < TYPECOUNT ; ++t1){
      typeset t{t0, t1, TYPECOUNT, TYPECOUNT, TYPECOUNT, begin, end};
      split_tset(tsets, t);
      if(t1 != t0){
        for(pgo_types_e plust = TYPESTART ; plust < TYPECOUNT ; ++plust){
          if(plust != t0 && plust != t1){
            typeset mt{t0, t1, plust, TYPECOUNT, TYPECOUNT, begin, end};
            split_tset(tsets, mt);
          }
        }
      }
    }
  }
}

int main(){
  std::vector<typeset> tsets;
  build_pop_typesets(species_begin(), species_end(), tsets);
  std::sort(tsets.begin(), tsets.end(), std::greater<typeset>());
  bool removed;
  do{
    removed = false;
    auto t = tsets.begin();
    while(tsets.size() > 1 && t != tsets.end()){
      auto tnext = t + 1;
      if(tnext != tsets.end() && *t == *tnext){
        for(const auto s : tnext->learnpop){
          if(std::find(t->learnpop.begin(), t->learnpop.end(), s) == t->learnpop.end()){
            t->learnpop.push_back(s);
          }
        }
        for(const auto &m : tnext->learnpopm){
          if(std::find(t->learnpopm.begin(), t->learnpopm.end(), m) == t->learnpopm.end()){
            t->learnpopm.push_back(m);
          }
        }
        tsets.erase(tnext);
        removed = true;
        break;
      }
      ++t;
    }
  }while(removed);
  std::cout << std::fixed << std::setprecision(3);
  std::cout << "<table class=\"evenshade\" id=\"setsara\">" << std::endl;
  std::cout << "<tr>";
  std::cout << "<th/>";
  std::cout << "<th>E<sub>-3</sub></th>";
  std::cout << "<th>E<sub>-2</sub></th>";
  std::cout << "<th>E<sub>-1</sub></th>";
  std::cout << "<th>E<sub>0</sub></th>";
  std::cout << "<th>E<sub>1</sub></th>";
  std::cout << "<th>E<sub>2</sub></th>";
  std::cout << "<th>ARA</th>";
  std::cout << "<th>sARA</th>";
  std::cout << "<th style=\"width: 80%\">Pop</th>";
  std::cout << "</tr>" << std::endl;
  for(const auto &ts : tsets){
    ts.emit_with_pop(std::cout, true, false);
  }
  std::cout << "</table>" << std::endl;
  return EXIT_SUCCESS;
}
