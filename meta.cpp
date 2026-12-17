#include "html.h"

// definition of a GBL format, often called a "Cup".
// priority is:
//  outforms
//  informs
//  outcats
//  outtypes
//  intypes
// but it doesn't make sense to have overlap between in and out of a given type.
struct cup {
  const char *name;
  const char *longname;
  unsigned cpbound;
  std::vector<pgo_types_e> intypes;  // if empty, interpreted as all types
  std::vector<pgo_types_e> outtypes;
  std::vector<std::string> informs;
  std::vector<std::string> outforms;
  std::vector<species::species_cat> outcats; // most will have CAT_MEGA set
};

const std::vector<cup> cups{
  { "ogl", "Open Great League",
    GLCPCAP, {}, {}, {}, {}, { species::CAT_MEGA, }, },
  { "oul", "Open Ultra League",
    ULCPCAP, {}, {}, {}, {}, { species::CAT_MEGA, }, },
  { "oml", "Open Master League",
    0, {}, {}, { }, {}, { species::CAT_MEGA, }, },
  { "megagl", "Mega Great League",
    GLCPCAP, {}, {}, {}, {}, {}, },
  { "megaul", "Mega Ultra League",
    ULCPCAP, {}, {}, {}, {}, {}, },
  { "megaml", "Mega Master League",
    0, {}, {}, { }, {}, {}, },
  { "premierml", "Master League Premier", 0, {}, {}, { }, {},
    { species::CAT_LEGENDARY, species::CAT_MYTHICAL, species::CAT_ULTRABEAST, species::CAT_CROWNED, species::CAT_FUSION, }, },
  { "electric", "Electric Cup", 1500,
    { TYPE_ELECTRIC, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "fighting", "Fighting Cup", 1500,
    { TYPE_FIGHTING, }, { TYPE_FLYING, TYPE_GHOST, TYPE_PSYCHIC, }, {}, {}, { species::CAT_MEGA, }, },
  { "flying", "Flying Cup", 1500,
    { TYPE_FLYING, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "psychic", "Psychic Cup", 1500,
    { TYPE_PSYCHIC, }, {}, {}, { "Mew", }, { species::CAT_MEGA, }, },
  { "color", "Color Cup", 1500,
    { TYPE_ELECTRIC, TYPE_FIRE, TYPE_GRASS, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "megacolor", "Mega Color Cup", 1500,
    { TYPE_ELECTRIC, TYPE_FIRE, TYPE_GRASS, TYPE_WATER, }, {}, {}, {}, {}, },
  { "fantasy", "Fantasy Cup", 1500,
    { TYPE_DRAGON, TYPE_FAIRY, TYPE_STEEL, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "fossil", "Fossil Cup", 1500,
    { TYPE_ROCK, TYPE_STEEL, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "halloween", "Halloween Cup", 1500,
    { TYPE_BUG, TYPE_DARK, TYPE_FAIRY, TYPE_GHOST, TYPE_POISON, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "megaween", "Mega Halloween Cup", 1500,
    { TYPE_BUG, TYPE_DARK, TYPE_FAIRY, TYPE_GHOST, TYPE_POISON, }, {}, {}, {}, {}, },
  { "holiday", "Holiday Cup", 1500,
    { TYPE_ELECTRIC, TYPE_FLYING, TYPE_GHOST, TYPE_GRASS, TYPE_ICE, TYPE_NORMAL, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "jungle", "Jungle Cup", 1500,
    { TYPE_BUG, TYPE_DARK, TYPE_ELECTRIC, TYPE_FLYING, TYPE_GRASS, TYPE_GROUND, TYPE_NORMAL, TYPE_POISON, },
    {}, {}, {}, { species::CAT_MEGA, }, },
  { "mountain", "Mountain Cup", 1500,
    { TYPE_GROUND, TYPE_ICE, TYPE_ROCK, TYPE_STEEL, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "scroll", "Scroll Cup", 1500,
    { TYPE_DARK, TYPE_FIGHTING, TYPE_WATER, }, {}, {}, { "Primarina", }, { species::CAT_MEGA, }, },
  { "spring", "Spring Cup", 1500,
    { TYPE_FAIRY, TYPE_GRASS, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "summer", "Summer Cup", 1500,
    { TYPE_BUG, TYPE_ELECTRIC, TYPE_FIRE, TYPE_GRASS, TYPE_NORMAL, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "sunshine", "Sunshine Cup", 1500,
    { TYPE_FIRE, TYPE_GRASS, TYPE_GROUND, TYPE_NORMAL, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "weather", "Weather Cup", 1500,
    { TYPE_FIRE, TYPE_ICE, TYPE_ROCK, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "willpower", "Willpower Cup", 1500,
    { TYPE_DARK, TYPE_FIGHTING, TYPE_PSYCHIC, }, {}, {}, {}, { species::CAT_MEGA, }, },
};

[[noreturn]] void usage(const char *argv0){
  std::cerr << "usage: " << argv0 << " format" << std::endl;
  std::cerr << "formats:" << std::endl;
  for(const auto &c : cups){
    std::cerr << " " << c.name << ": " << c.longname << std::endl;
  }
  std::cerr << " index: write the index file" << std::endl;
  exit(EXIT_FAILURE);
}

// set empty to interpret an empty tvec as all types (used for intypes)
void vec_to_tarray(const std::vector<pgo_types_e> tvec, tarray &ta, bool empty){
  for(auto &t : ta){
    t = false;
  }
  if(!tvec.size()){
    if(empty){
      for(auto t = TYPESTART ; t < TYPECOUNT ; ++t){
        ta[t] = true;
      }
    }
  }else{
    for(auto t : tvec){
      ta[t] = true;
    }
  }
}

bool strings_to_specvec(const std::vector<std::string> &strs, std::vector<const species *> &svec){
  for(const auto &s : strs){
    auto sp = lookup_species(s);
    if(!sp){
      return false;
    }
    svec.push_back(sp);
  }
  return true;
}

void print_sol_set(std::ostream &fp, const stats &sols){
  fp << "<tr><td>";
  html_types(fp, sols.s->t1, sols.s->t2, 1);
  fp << "</td>";
  fp << "<td>";
  link_to_name(fp, sols.s->name, 1, 1);
  fp << "</td><td>";
  sols.emit_config(fp);
  fp << "</td><td>";
  fp << sols.cp;
  fp << "</td><td>";
  fp << sols.geommean;
  fp << "</td></tr>";
}

// get the optimal stats for each member of the population, and sort them
// according to gmean. remove any member of the population that is less than
// 2/3 of the maximum.
int generate_optstats(const cup &c, std::vector<species> &pop, std::vector<stats> &sols){
  for(const auto &p : pop){
    auto s = find_optimal_set(p, c.cpbound, 0, false, calc_pok_sprod);
    sols.push_back(*s);
    delete s;
  }
  if(sols.empty()){
    return -1;
  }
  std::sort(sols.begin(), sols.end(), [](const stats &lhs, const stats &rhs){
      if(lhs.geommean < rhs.geommean){
        return false;
      }else if(lhs.geommean > rhs.geommean){
        return true;
      }else if(lhs.s->name < rhs.s->name){
        return false;
      }else if(lhs.s->name > rhs.s->name){
        return true;
      }
      return false;
      });
  auto thresh = sols[0].geommean * 2 / 3;
  std::vector<std::string> tocut;
  bool cut;
  do{
    cut = false;
    auto &popped = sols.back();
    if(popped.geommean < thresh){
      tocut.push_back(popped.s->name);
      sols.pop_back();
      cut = true;
    }
  }while(cut && sols.size());
  if(pop.size() != sols.size()){
    while(!tocut.empty()){
      auto it = std::find_if(pop.begin(), pop.end(), [=](const species &s){ return s.name == tocut.back(); });
      pop.erase(it);
      tocut.pop_back();
    }
    sols.clear(); // our old data is invalidated; toss and recompute
    return generate_optstats(c, pop, sols); // find a fixed point
  }
  return 0;
}

void write_stats(std::ostream &fp, const cup &c, const std::vector<species> &pop,
                 const std::vector<stats> &sols){
  std::cout << std::fixed << std::setprecision(2);
  fp << "<h2>by stats</h2>";
  fp << "<table class=\"evenshade\" id=\"stats\">";
  fp << "<tr><th/><th>Form</th><th>Config</th><th>CP</th><th>Gmean</th></tr>";
  // FIXME put up leaguestats summary
  for(const auto &s : sols){
    print_sol_set(fp, s);
  }
  fp << "</table>";
}

int write_basics(std::ostream &fp, const cup &c, std::vector<species> &pop,
                 const std::vector<std::pair<pgo_types_e, pgo_types_e>> targtypings){
  fp << "<h1>" << c.longname << "</h1>";
  fp << "<p class=\"intro\">Considering " << pop.size() << " participants. ";
  std::vector<std::vector<pgo_types_e>> out;
  if(!compute_coversets(targtypings, 0, out)){
    return -1;
  }
  if(out.size() == 1){
    fp << "There is a single minimal coverset" ;
  }else{
    fp << "There are " << out.size() << " minimal coversets" ;
  }
  fp << " of size " << out[0].size() << ":";
  fp << "<table class=\"coverset\">" << std::endl;
  fp << "<tr><th></th><th></th></tr>" << std::endl;
  int setidx = 1;
  for(const auto &clean : out){
    fp << "<tr><td>" << setidx << "</td><td>";
    for(auto p : clean){
      html_type(fp, p, true);
      fp << ' ';
    }
    fp << "</td></tr>";
    ++setidx;
  }
  fp << "</table></p>";
  return 0;
}

void write_rankings(std::ostream &fp){
  std::cout << std::fixed << std::setprecision(3);
  fp << "<h2>rankings</h2>";
  fp << "<p><b>coming soon...</b></p>";
  fp << "<table class=\"evenshade\" id=\"rankings\">";
  // FIXME
  fp << "</table>";
}

void write_saras(std::ostream &fp, const std::vector<species> &pop,
                 const std::vector<typing> &typings){
  std::cout << std::fixed << std::setprecision(3);
  std::vector<typeset> tsets;
  build_pop_typesets(pop.begin(), pop.end(), tsets, typings);
  std::sort(tsets.begin(), tsets.end(), std::greater<typeset>());
  combine_typesets(tsets);
  fp << "<h2>by type effectiveness</h2>";
  fp << "<table class=\"evenshade\" id=\"saras\">";
  fp << "<tr>";
  fp << "<th/>";
  for(int i = -3 ; i < 3 ; ++i){
    fp << "<th class=\"" << css[i + 3] << "\">" << i << "</th>";
  }
  fp << "<th>mARA</th>";
  fp << "<th>smARA</th>";
  fp << "<th>Population</th>";
  fp << "</tr>";
  for(const auto &t : tsets){
    t.emit_with_pop(fp, 1, 1);
  }
  fp << "</table>";
}

void write_dras(std::ostream &fp, const std::vector<typing> &typings){
  std::cout << std::fixed << std::setprecision(3);
  fp << "<h2>by typing</h2>";
  fp << "<table class=\"evenshade\" id=\"typings\">";
  fp << "<tr>";
  fp << "<th/>";
  for(int i = -3 ; i < 3 ; ++i){
    fp << "<th class=\"" << reversecss[i + 3] << "\">" << i << "</th>";
  }
  fp << "<th>DRA</th>";
  fp << "<th>";
  fp << "Population";
  fp << "</th>";
  fp << "</tr>";
  for(const auto &t : typings){
    fp << "<tr>";
    fp << "<td>";
    html_types(t.t1, t.t2, 1);
    fp << "</td>";
    html_emit_effectiveness(fp, t.t1, t.t2);
    fp << "<td>" << t.dra << "</td>";
    fp << "<td>";
    for(const auto &s : t.pop){
      link_to_name(fp, s.name, 1, 1);
      fp << "<br/>";
    }
    fp << "</td>";
    fp << "</tr>";
  }
  fp << "</table>";
}

void generate_typings(const std::vector<species> &pop,
                      const std::vector<std::pair<pgo_types_e, pgo_types_e>> &targtypings,
                      std::vector<typing> &typings){
  for(auto &tt : targtypings){
    typings.emplace_back(tt.first, tt.second, pop.begin(), pop.end());
  }
  std::sort(typings.begin(), typings.end(), [](const typing &lhs, const typing &rhs){
        if(lhs.dra < rhs.dra){
          return true;
        }else if(lhs.dra > rhs.dra){
          return false;
        }else if(lhs.t1 < rhs.t1){
          return true;
        }else if(lhs.t1 > rhs.t1){
          return false;
        }
        return false;
      });
}

int write_format(std::ostream &fp, const cup &c){
  const std::string style = "<style>"
"a { white-space: nowrap; }"
"table.coverset { margin: 0 0 0 2em; }"
"table#rankings tr>:nth-child(1) { text-align: center; }"
"table#stats tr>:nth-child(1) { text-align: center; }"
"table#stats tr>:nth-child(2) { text-align: left; }"
"table#stats tr>:nth-child(3) { text-align: right; }"
"table#stats tr>:nth-child(n+4) { text-align: right; padding: 0 0 0 1em; }"
"table#typings tr>:nth-child(n-7) { text-align: center; }"
"table#typings tr>:nth-child(8) { text-align: right; }"
"table#typings tr>:nth-child(9) { text-align: left; padding: 0 0 0 1em; }"
"table#saras tr>:nth-child(1) { white-space: nowrap; text-align: center; }"
"table#saras tr>:nth-child(n+2):nth-child(-n+7) { text-align: right; padding: 0 0 0 1em; }"
"table#saras tr>:nth-child(8) { text-align: right; padding: 0 0 0 1em; }"
"table#saras tr>:nth-child(9) { text-align: right; padding: 0 0 0 1em; }"
"table#saras tr>:nth-child(10) { text-align: left; padding: 0 0 0 1em; }"
"</style>";
  write_header(fp, c.longname, style, 1, "");
  tarray intypes, outtypes;
  vec_to_tarray(c.intypes, intypes, true);
  vec_to_tarray(c.outtypes, outtypes, false);
  std::vector<const species *> informs;
  std::vector<const species *> outforms;
  if(!strings_to_specvec(c.informs, informs)){
    return -1;
  }
  if(!strings_to_specvec(c.outforms, outforms)){
    return -1;
  }
  std::vector<species> pop;
  bool (*usable_pred)(const species &) = c.cpbound == 0 ? usable_in_ml :
    c.cpbound == ULCPCAP ? usable_in_ul :
    c.cpbound == GLCPCAP ? usable_in_gl : nullptr;
  generate_population(intypes, outtypes, informs, outforms, c.outcats, usable_pred, pop);
  std::vector<stats> sols;
  generate_optstats(c, pop, sols);
  std::vector<std::pair<pgo_types_e, pgo_types_e>> targtypings;
  generate_targtypes(pop.begin(), pop.end(), targtypings);
  if(write_basics(fp, c, pop, targtypings)){
    return -1;
  }
  write_stats(fp, c, pop, sols);
  std::vector<typing> typings;
  generate_typings(pop, targtypings, typings);
  write_dras(fp, typings);
  write_saras(fp, pop, typings);
  write_rankings(fp);
  write_footer(fp, false);
  return 0;
}

void list_types(std::ostream &fp, const std::vector<pgo_types_e> &tvec, const std::string &def){
  for(auto t : tvec){
    html_type(fp, t, 1);
  }
  if(tvec.empty()){
    fp << def;
  }
}

int write_index(std::ostream &fp){
  const std::string style = "<style>"
"table#cups tr>:nth-child(1) { text-align: left; }"
"table#cups tr>:nth-child(2) { text-align: right; }"
"table#cups tr>:nth-child(3) { text-align: center; }"
"table#cups tr>:nth-child(4) { text-align: left; }"
"</style>";
  write_header(fp, "Pokémon GO GBL formats", style, 1, "");
  fp << "<h1>GBL formats</h1>";
  fp << "<table class=\"evenshade\" id=\"cups\">";
  fp << "<tr><th>Name</th><th>Max CP</th><th>Types</th><th>Banned</th></tr>";
  for(const auto &c : cups){
    fp << "<tr>";
    fp << "<td><a href=\"" << c.name << ".html\">" << c.longname << "</a></td>";
    if(c.cpbound){
      fp << "<td>" << c.cpbound << "</td>";
    }else{
      fp << "<td>none</td>";
    }
    fp << "<td>";
    list_types(fp, c.intypes, "all");
    fp << "</td><td>";
    list_types(fp, c.outtypes, "");
    bool printed = false;
    for(const auto &s : c.outforms){
      if(!printed){
        printed = true;
      }else{
        fp << ", ";
      }
      link_to_name(fp, s, 1, 1);
    }
    fp << "</td></tr>";
  }
  fp << "</table>";
  write_footer(fp, false);
  return 0;
}

// for a given cup, list participants, cover sets, and determine the meta
int main(int argc, const char **argv){
  if(argc != 2){
    usage(argv[0]);
  }
  for(const auto &c : cups){
    if(strcasecmp(argv[1], c.name) == 0){
      return write_format(std::cout, c);
    }
  }
  if(strcmp(argv[1], "index") == 0){
    return write_index(std::cout);
  }
  std::cerr << "unknown format: " << argv[1] << std::endl;
  usage(argv[0]);
}
