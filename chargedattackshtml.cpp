#include "html.h"
#include <memory>
#include <cstring>
#include <cstdio>
#include <cstdlib>

static bool cmpatkNx1(const attack* a1, const attack* a2){
  // remember, energytrain is negative
  if(a1->animdur < a2->animdur){
    return true;
  }else if(a2->animdur < a1->animdur){
    return false;
  }
  float ppere1 = ((float)a1->powerraid) / a1->animdur;
  float ppere2 = ((float)a2->powerraid) / a2->animdur;
  if(ppere1 < ppere2){
    return true;
  }else if(ppere1 == ppere2){
    if(a1->energyraid < a2->energyraid){
      return true;
    }
  }
  return false;
}

static bool cmpatk3x3(const attack* a1, const attack* a2){
  // remember, energytrain is negative
  float ppere1 = ((float)a1->powertrain) / a1->energytrain;
  float ppere2 = ((float)a2->powertrain) / a2->energytrain;
  if(ppere1 > ppere2){
    return true;
  }else if(ppere1 == ppere2){
    if(a1->energytrain > a2->energytrain){
      return true;
    }
  }
  return false;
}

void emit_learner(std::ostream &fp, const species &s, const attack *a, bool &printed){
  if(printed){
    fp << ", ";
  }
  printed = true;
  bool stab = has_stab_p(s, a);
  bool excl = exclusive_attack_p(s, a);
  if(!stab){
    fp << "<i>";
  }
  if(excl){
    fp << "<b>";
  }
  link_to_name(fp, s.name, true);
  if(excl){
    fp << "</b>";
  }
  if(!stab){
    fp << "</i>";
  }
}

void print_table(const std::vector<const attack*>& as, bool raid){
    std::cout << "<style>"
"a { white-space: nowrap; }"
"#allcharged { table-layout: fixed; width: auto; }"
"#allcharged tr>:nth-child(1) { text-align: left; white-space: nowrap; }"
"#allcharged tr:not(:first-child) td { white-space: normal; overflow-wrap: break-word; }"
"#allcharged tbody tr:nth-child(2n+3) { font-size: small; }"
"#allcharged tr>:nth-child(n+2):nth-child(-n+6) { padding: 0 0 0 1em; text-align: right; }"
"</style>";
  std::cout << std::setprecision(3);
  std::cout << "<table class=\"evenshade\" id=\"allcharged\">" << std::endl;
  std::cout << "<tr>";
  std::cout << "<th>Attack</th>";
  if(raid){
    std::cout << "<th>T</th><th>E</th><th>P</th><th>PPE</th><th>PPT</th>";
  }else{
    std::cout << "<th>E</th><th>P</th><th>PPE</th><th>Buff</th>";
  }
  std::cout << "</tr>" << std::endl;
  unsigned shadnormals; // number of shadows with normal type
  auto shadows = shadow_count(&shadnormals); // number of shadows
  for(const auto a : as){
    float p = raid ? a->powerraid : a->powertrain;
    float e = raid ? a->energyraid : -a->energytrain;
    std::cout << "<tr>";
    std::cout << "<td>";
    html_type(std::cout, a->type, false);
    std::cout << "&nbsp;";
    link_to_attack(std::cout, a->name, true);
    std::cout << "</td>";
    if(raid){
      std::cout << "<td>" << a->animdur << "</td>";
    }
    std::cout << "<td>" << e << "</td>";
    std::cout << "<td>" << p << "</td>";
    if(raid){
      std::cout << "<td>" << (p / e) << "</td>";
      std::cout << "<td>" << (p / a->animdur) << "</td>";
    }else{
      std::cout << "<td>" << (p / e) << "</td>";
    }
    if(!raid){
      std::cout << "<td>";
      summarize_buffs_html(std::cout, *a, "", "");
      std::cout << "</td>";
    }
    std::cout << "</tr>";
    std::cout << "<tr><td colspan=\"" << (raid ? 6 : 5) << "\">";
    if(attack_named_p(a, "Frustration")){
      std::cout << "<a href=\"shadows.html\">Shadow Pokémon</a> (" << shadows << ")";
    }else if(attack_named_p(a, "Return")){
      std::cout << "<a href=\"shadows.html\">Purified Pokémon</a> (" << shadows << ")";
    }else{
      unsigned pop = 0;
      bool printed = false;
      for(auto s = species_begin() ; s != species_end() ; ++s){
        for(const auto &ass : s->attacks){
          if(attack_named_p(a, ass->name)){
            emit_learner(std::cout, *s, a, printed);
            ++pop;
            break;
          }
        }
        for(const auto &m : s->mforms){
          if(m.plusatk){
            if(attack_named_p(a, m.plusatk->name)){
              emit_learner(std::cout, {&*s, m}, m.plusatk, printed);
              ++pop;
              break;
            }
          }
        }
      }
      std::cout << " (" << pop << ")";
    }
    std::cout << "</td>";
    std::cout << "</tr>" << std::endl;
  }
  std::cout << "</table>" << std::endl;
}

static void
usage(const char* argv0){
  std::cerr << "usage: " << argv0 << " [ -r ] [ -h ]" << std::endl;
  std::cerr << " -r: use raid values, not trainer battles" << std::endl;
  std::cerr << " -h: ignored" << std::endl;
  exit(EXIT_FAILURE);
}

int main(int argc, const char **argv){
  std::vector<const attack*> charged{};
  bool raidvalues = false;
  bool (*sorter)(const attack* a1, const attack* a2) = cmpatk3x3;
  if(argc > 3){
    usage(argv[0]);
    exit(EXIT_FAILURE);
  }else if(argc == 3){
    if(strcmp(argv[2], "-h")){ // in there for compatability with fastattacks binary, ugh
      usage(argv[0]);
      exit(EXIT_FAILURE);
    }
    if(strcmp(argv[1], "-r")){
      usage(argv[0]);
      exit(EXIT_FAILURE);
    }
    raidvalues = true;
    sorter = cmpatkNx1;
  }else if(argc == 2){
    if(strcmp(argv[1], "-h")){
      if(strcmp(argv[1], "-r")){
        usage(argv[0]);
        exit(EXIT_FAILURE);
      }
      raidvalues = true;
      sorter = cmpatkNx1;
    }
  }
  attackslist alist;
  const attack *a;
  while( (a = alist.next()) ){
    if(a->energytrain < 0){
      charged.push_back(a);
    }
  }
  std::sort(charged.begin(), charged.end(), sorter);
  print_table(charged, raidvalues);
  return EXIT_SUCCESS;
}
