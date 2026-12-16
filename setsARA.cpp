#include "html.h"
#include <set>

int main(){
  std::vector<typeset> tsets;
  build_pop_typesets(species_begin(), species_end(), tsets);
  std::sort(tsets.begin(), tsets.end(), std::greater<typeset>());
  combine_typesets(tsets);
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
