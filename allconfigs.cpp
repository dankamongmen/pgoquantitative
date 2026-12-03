#include <cstdlib>
#include "html.h"

[[noreturn]] void usage(const char *argv0){
  std::cerr << "usage: " << argv0 << " lowcp highcp" << std::endl;
  exit(EXIT_FAILURE);
}

void write_method(std::ostream &fp, const species &s, const stats &st, const char *method){
  fp << "<tr>";
  fp << "<td>";
  if(st.shadow){
    fp << "Shadow ";
  }
  fp << s.name << "</td>";
  fp << "<td>" << st.ia << "-" << st.id << "-" << st.is << "x";
  emit_halflevel_as_level(fp, st.hlevel);
  fp << "</td>";
  fp << "<td>" << st.effa << "</td>";
  fp << "<td>" << st.effd << "</td>";
  fp << "<td>" << st.mhp << "</td>";
  fp << "<td>" << st.cp << "</td>";
  fp << "<td>" << st.geommean << "</td>";
  fp << "<td>" << method << "</td>";
  fp << "</tr>" << std::endl;
}

int find_first_xshadow(const stats *sets, unsigned count, bool x){
  while(count--){
    if(sets[count].hlevel == 0){
      continue;
    }
    if(sets[count].shadow == x){
      return count;
    }
  }
  return -1;
}

int find_first_nonshadow(const stats *sets, unsigned count){
  return find_first_xshadow(sets, count, false);
}

int find_first_shadow(const stats *sets, unsigned count){
  return find_first_xshadow(sets, count, true);
}

int find_last_xshadow(const stats *sets, unsigned count, bool x){
  for(unsigned idx = 0 ; idx < count ; ++idx){
    if(sets[idx].hlevel == 0){
      continue;
    }
    if(sets[idx].shadow == x){
      return idx;
    }
  }
  return -1;
}

int find_last_nonshadow(const stats *sets, unsigned count){
  return find_last_xshadow(sets, count, false);
}

int find_last_shadow(const stats *sets, unsigned count){
  return find_last_xshadow(sets, count, true);
}

void write_both(const species &s, const stats *sets, unsigned count,
                const char *methlow, const char *methhigh){
  auto idx = find_first_nonshadow(sets, count);
  if(idx >= 0){
    const auto st = sets[idx];
    write_method(std::cout, s, st, methhigh);
  }
  idx = find_first_shadow(sets, count);
  if(idx >= 0){
    const auto st = sets[idx];
    write_method(std::cout, s, st, methhigh);
  }
  idx = find_last_nonshadow(sets, count);
  if(idx >= 0){
    const auto st = sets[idx];
    write_method(std::cout, s, st, methlow);
  }
  idx = find_last_shadow(sets, count);
  if(idx >= 0){
    const auto st = sets[idx];
    write_method(std::cout, s, st, methlow);
  }
}

void write_form(int lbound, int ubound, const species &s){
  unsigned count;
  auto sets = order_ivs(s, ubound, lbound, statscmp_sprod, &count, true);
  write_both(s, sets, count, "GmeanLow", "Gmean");
  delete[] sets;
  /*
  sets = order_ivs(s, ubound, lbound, statscmp_atk, &count, true);
  write_both(s, sets, count, "EffALow", "EffA");
  delete[] sets;
  sets = order_ivs(s, ubound, lbound, statscmp_def, &count, true);
  write_both(s, sets, count, "EffDLow", "EffD");
  delete[] sets;
  */
}

void write_table(int lbound, int ubound){
  std::vector<species> megas;
  for(auto sp = species_begin() ; sp != species_end() ; ++sp){
    if(pvp_banned_p(*sp)){
      continue;
    }
    for(const auto &m : sp->mforms){
      megas.emplace_back(&*sp, m);
    }
    write_form(lbound, ubound, *sp);
  }
  for(const auto &sp : megas){
    write_form(lbound, ubound, sp);
  }
}

// generate a single html table with points for each form within the specified
// bound. we then use R to generate graphs, where each mon's graph makes a
// polygon of their points, otherwise only plotting the optimal one. output
// is left unsorted.
int main(int argc, const char **argv){
  if(argc != 3){
    usage(argv[0]);
  }
  char *e;
  auto lowcp = strtol(argv[1], &e, 10);
  if(*e || lowcp < 0){
    std::cerr << "couldn't get cp low bound from " << argv[1] << std::endl;
    usage(argv[0]);
  }
  auto highcp = strtol(argv[2], &e, 10);
  if(*e || highcp < 0){
    std::cerr << "couldn't get cp high bound from " << argv[2] << std::endl;
    usage(argv[0]);
  }
  std::cout << "<table>";
  std::cout << "<tr><th>Form</th><th>IVxL</th><th>EffA</th><th>EffD</th><th>MHP</th><th>CP</th><th>Gmean</th><th>Method</th></tr>" << std::endl;
  write_table(lowcp, highcp);
  std::cout << "</table>";
  return EXIT_SUCCESS;
}
