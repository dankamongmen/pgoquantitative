#include "html.h"

int main(void){
  std::cout << "<style>"
"#adveffects tr>:nth-child(1) { text-align: center; }"
"#adveffects tr>:nth-child(2) { text-align: left; }"
"#adveffects tr>:nth-child(n+3) { text-align: left; padding: 0 0 0 1em; }"
"</style>";
  attackslist alist;
  std::cout << "<table class=\"evenshade\" id=\"adveffects\">";
  std::cout << "<tr><th></th><th>Attack</th><th>User</th><th>Effect</th></tr>" << std::endl;
  const attack *a;
  while( (a = alist.next()) ){
    const auto adv = adventure_effect(a->name);
    if(adv.empty()){
      continue;
    }
    std::cout << "<tr>";
    std::cout << "<td>";
    html_type(std::cout, a->type, true);
    std::cout << "</td>";
    std::cout << "<td>";
    link_to_attack(std::cout, a->name, true, 0);
    std::cout << "</td>";
    std::cout << "<td>";
    for(auto s = species_begin() ; s != species_end() ; ++s){
      for(auto sa : s->attacks){
        if(sa->name == a->name){
          link_to_name(std::cout, s->name, true, 0);
        }
      }
      for(const auto &m : s->mforms){
        if(m.plusatk && m.plusatk->name == a->name){
          link_to_name(std::cout, m.name, true, 0);
        }
      }
    }
    std::cout << "</td>";
    std::cout << "<td>" << adv << "</td>";
    std::cout << "</tr>" << std::endl;
  }
  std::cout << "</table>" << std::endl;
  return EXIT_SUCCESS;
}
