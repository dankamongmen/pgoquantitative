#include "html.h"

static void
print_pop(pgo_types_e t1, pgo_types_e t2){
  if(t2 == t1){
    t2 = TYPECOUNT;
  }
  bool printed = false;
  for(auto s = species_begin() ; s != species_end() ; ++s){
    if((s->t1 != t1 || s->t2 != t2) && (s->t1 != t2 || s->t2 != t1)){
      continue;
    }
    if(printed){
      std::cout << ", ";
    }else{
      printed = true;
    }
    link_to_name(std::cout, s->name, true);
    for(const auto &m : s->mforms){
      if((m.t1 != t1 || m.t2 != t2) && (m.t1 != t2 || m.t2 != t1)){
        continue;
      }
      if(printed){
        std::cout << ", ";
      }else{
        printed = true;
      }
      link_to_name(std::cout, m.name, true);
    }
  }
  if(!printed){
    std::cout << "Unpopulated";
  }
}

struct ttyping {
  pgo_types_e t1, t2; // for monotypes, t2 == t1
  std::vector<pgo_types_e> tras[6];   // attack types with typing relation [ -3 .. 2 ]
  float dra;
  unsigned pop1, pop2;// population of {t1, t2} and {t2, t1}
                      // pop2 == 0 for all monotypes

  ttyping(pgo_types_e T1, pgo_types_e T2) :
    t1(T1),
    t2(T2) {
    for(pgo_types_e at = TYPESTART ; at < TYPECOUNT ; ++at){
      int tr = typing_relation(at, t1, t2);
      tras[tr + 3].push_back(at);
    }
    dra = 0;
    for(int i = -3 ; i < 3 ; ++i){
      dra += tras[i + 3].size() * type_effectiveness_mult(i);
    }
    dra /= static_cast<int>(TYPECOUNT);
    pop1 = typing_popcount(t1, t2);
    pop2 = typing_popcount(t2, t1);
  }

  void print() const {
    std::cout << "<tr>";
    std::cout << "<td>";
    html_types(t1, t2, false);
    if(t1 != t2){
      std::cout << "<br/>";
      html_types(t2, t1, false);
    }
    std::cout << "<br/><b>" << dra << "</b></td>";
    for(unsigned i = 0 ; i < sizeof(tras) / sizeof(*tras) ; ++i){
      std::cout << "<td class=\"" << reversecss[i] << "\">";
      if(tras[i].size()){
        std::cout << tras[i].size() << "<br/>";
        int x = 0;
        for(auto pt : tras[i]){
          html_type(std::cout, pt, false);
          if(++x % 3 == 0){
            std::cout << "<br/>";
          }else{
            std::cout << ' ';
          }
        }
      }
      std::cout << "</td>";
    }
    std::cout << "</tr>";
    std::cout << "<tr><td colspan=\"7\">";
    print_pop(t1, t2);
    std::cout << "</td>";
    std::cout << "</tr>" << std::endl;
  }

  inline bool operator<(const ttyping &rhs){
    if(dra < rhs.dra){
      return true;
    }else if(dra == rhs.dra){
      if(t1 < rhs.t1){
        return true;
      }else if(t1 == rhs.t1){
        if(t2 < rhs.t2){
          return true;
        }
      }
    }
    return false;
  }

};

// table of typings sorted by DRA
int main(){
  std::vector<ttyping> typings;
  for(pgo_types_e t1 = TYPESTART ; t1 < TYPECOUNT ; ++t1){
    for(pgo_types_e t2 = t1 ; t2 < TYPECOUNT ; ++t2){
      typings.emplace_back(t1, t2);
    }
  }
  std::sort(typings.begin(), typings.end());
  std::cout << "<style>"
"a { white-space: nowrap; }"
"#typesdra tr:not(:first-child) td { white-space: normal; overflow-wrap: break-word; }"
"#typesdra tr>:nth-child(1) { text-align: center; align-content: center; width: 3em; white-space: nowrap; }"
"#typesdra tbody tr:nth-child(2n+3) > :first-child { text-align: left; padding: 0 0 1em 0; font-size: small; }"
"#typesdra tr>:nth-child(n+2):nth-child(-n+7) { text-align: center; width: 4em; vertical-align: top; font-weight: bold; }"
"</style>";
  std::cout << std::fixed << std::setprecision(3);
  std::cout << "<table class=\"evenshade\" id=\"typesdra\">" << std::endl;
  std::cout << "<tr>";
  std::cout << "<th></th>";
  for(int i = -3 ; i < 3 ; ++i){
    std::cout << "<th class=\"" << reversecss[i + 3] << "\">E<sub>" << i << "</sub></th>";
  }
  std::cout << "</tr>" << std::endl;
  for(const auto &t : typings){
    t.print();
  }
  std::cout << "</table>" << std::endl;
  return EXIT_SUCCESS;
}
