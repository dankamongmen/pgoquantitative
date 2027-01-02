#include "html.h"
#include <unordered_map>

struct ohkoa {
  const species *s; // who does the knocking out
  const attack *a;  // with what
};

struct ohko {
  const species *ko;        // who gets knocked out
  std::vector<ohkoa> ohkos; // how
};

int write_ohkos(std::ostream &fp, const cup &c){
  const std::string style = "<style>"
"a { white-space: nowrap; }"
"table#ohko tr>:nth-child(n+1) { text-align: left; }"
"</style>";
  std::vector<species> pop;
  if(generate_population(c, pop)){
    return -1;
  }
  std::vector<stats> sols;
  if(generate_optstats(c.cpbound, pop, sols)){
    return -1;
  }
  for(auto &s : pop){
    if(s.shadow){
      s.attacks.push_back(&ATK_Return);
    }
  }
  std::unordered_map<std::string, ohko> omap;
  for(const auto &s : sols){
    for(const auto &opp : sols){
      for(const auto a : s.s->attacks){
        if(!charged_attack_p(*a)){
          continue;
        }
        auto d = calc_damage(s, opp, a, 0, 0);
        if(d >= opp.mhp){
          const auto o = omap.try_emplace(opp.s->name);
          o.first->second.ohkos.emplace_back(s.s, a);
        }
      }
    }
  }
  fp << style;
  fp << "<table class=\"evenshade\" id=\"ohko\">" << std::endl;
  //fp << "<tr><th>Attacker</th><th>Attack</th><th>Opponent</th></tr>" << std::endl;
  for(const auto &o : omap){
    fp << "<tr><td>";
    link_to_name(fp, o.first, true, 0);
    fp << "<br/>";
    for(const auto &ko : o.second.ohkos){
      link_to_name(fp, ko.s->name, true, 0);
      fp << " (";
      link_to_attack(fp, ko.a->name, true, 0);
      fp << ") ";
    }
    fp << "</td></tr>" << std::endl;
  }
  fp << "</table>" << std::endl;
  return 0;
}

[[noreturn]] void usage(const char *argv0){
  std::cout << "usage: " << argv0 << " format" << std::endl;
  // FIXME list formats
  exit(EXIT_FAILURE);
}

// generate lists of one hit knockouts in the specified format
int main(int argc, const char **argv){
  if(argc != 2){
    usage(argv[0]);
  }
  for(const auto &c : cups){
    if(strcasecmp(argv[1], c.name) == 0){
      return write_ohkos(std::cout, c);
    }
  }
  std::cerr << "unknown format: " << argv[1] << std::endl;
  usage(argv[0]);
}
