#include "html.h"
#include <set>

void species_with_megas(std::vector<species> &pop){
  for(auto s = species_begin() ; s != species_end() ; ++s){
    pop.push_back(*s);
    for(const auto &m : s->mforms){
      pop.emplace_back(&*s, m);
    }
  }
}

int main(){
  std::vector<typeset> tsets;
  std::vector<species> megapop;
  species_with_megas(megapop);
  build_pop_typesets(megapop.begin(), megapop.end(), tsets, {});
  std::sort(tsets.begin(), tsets.end(), std::greater<typeset>());
  combine_typesets(tsets);
  std::cout << "<style>"
"a { white-space: nowrap; }"
"#setsara { table-layout: fixed; width: auto; }"
"#setsara tr:not(:first-child) td { white-space: normal; overflow-wrap: break-word; }"
"#setsara tr>:nth-child(1) { text-align: center; white-space: nowrap; }"
"#setsara tbody tr:nth-child(2n+3) > :first-child { text-align: left; font-size: small; }"
"#setsara tr>:nth-child(n+2):nth-child(-n+9) { text-align: right; padding: 0 0 0 1em; }"
"</style>";
  std::cout << std::fixed << std::setprecision(3);
  std::cout << "<table class=\"evenshade\" id=\"setsara\">" << std::endl;
  std::cout << "<tr>";
  std::cout << "<th/>";
  for(int i = -3 ; i < 3 ; ++i){
    std::cout << "<th class=\"" << css[i + 3] << "\">" << i << "</th>";
  }
  std::cout << "<th>ARA</th>";
  std::cout << "<th>sARA</th>";
  std::cout << "</tr>" << std::endl;
  for(const auto &ts : tsets){
    ts.emit_with_pop(std::cout, true, true, false);
  }
  std::cout << "</table>" << std::endl;
  return EXIT_SUCCESS;
}
