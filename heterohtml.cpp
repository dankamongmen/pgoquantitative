#include <algorithm>
#include <vector>
#include "html.h"

static bool
hetero_p(const species &s){
  if(s.from.empty()){
    return false;
  }
  const species* from = lookup_species(s.from.c_str());
  if(from->t1 == s.t1 && from->t2 == s.t2){
    return false;
  }
  return true;
}

static int
print_hetero_evol(const species &base, const species &evol){
  std::cout << "<tr>";
  std::cout << "<td>";
  species_with_icons(std::cout, base, true, false);
  std::cout << "</td>";
  std::cout << "<td>";
  species_with_icons(std::cout, evol, true, false);
  std::cout << "</td>";
  std::cout << "</tr>";
  return 0;
}

static int
print_hetero_evols(void){
  std::vector<const species *> hetero;
  std::forward_list<species> store;
  for(auto s = species_begin() ; s != species_end() ; ++s){
    if(hetero_p(*s)){
      hetero.emplace_back(&*s);
    }
    for(const auto &m : s->mforms){
      if(m.t1 != s->t1 || m.t2 != s->t2){
        auto &smeg = store.emplace_front(&*s, m);
        hetero.emplace_back(&smeg);
      }
    }
  }
  std::sort(hetero.begin(), hetero.end(),
      [](const species *l, const species *r){
        const auto *lf = lookup_species(l->from);
        const auto *rf = lookup_species(r->from);
        return lf->name < rf->name;
      });
  for(const auto &s : hetero){
    const species* from = lookup_species(s->from);
    print_hetero_evol(*from, *s);
  }
  return 0;
}

static int
type_heterotable(void){
  std::cout << "<table class=\"evenshade\" id=\"heteroevols\">";
  std::cout << "<tr><th/><th>Base</th><th/><th>Evolution</th></tr>";
  if(print_hetero_evols()){
    return -1;
  }
  std::cout << "</table>";
  return 0;
}

static int
print_hetero_costs(unsigned* pcount){
  for(auto s = species_begin() ; s != species_end() ; ++s){
    if(s->from.empty()){
      continue;
    }
    const species *from = lookup_species(s->from.c_str());
    if(!from){
      fprintf(stderr, "Bad ancestor (%s) for %s, exiting\n", s->from.c_str(), s->name.c_str());
      return -1;
    }
    if(from->a2cost == s->a2cost){
      continue;
    }
    printf("%s → %s & %d → %d", from->name.c_str(), s->name.c_str(), from->a2cost, s->a2cost);
    if(++*pcount % 2){
      printf(" & ");
    }else{
      printf("\\\\\n");
    }
  }
  return 0;
}

static void cost_heterotable(void){
  printf("\n\n\\begin{table}[b]\\centering\\footnotesize");
  printf("\\begin{tabular}{lr|lr}");
  unsigned count = 0;
  puts("Evolution & Change & Evolution & Change\\\\\\Midrule");
  if(print_hetero_costs(&count)){
    exit(EXIT_FAILURE);
  }
  if(count % 2){
    printf("&\\\\\n");
  }
  printf("\\end{tabular}");
  printf("\\caption{Evolutions that change cost group\\label{table:heterocost}}");
  printf("\\end{table}");
}

static void
usage(const char *a0){
  std::cerr << "usage: " << a0 << " cost | type" << std::endl;
  exit(EXIT_FAILURE);
}

// print a latex table of evolutions which change types
int main(int argc, const char **argv){
  if(argc != 2){
    usage(argv[0]);
  }
  if(strcmp(argv[1], "cost") == 0){
    cost_heterotable();
  }else if(strcmp(argv[1], "type") == 0){
    type_heterotable();
  }else{
    usage(argv[0]);
  }
  return EXIT_SUCCESS;
}
