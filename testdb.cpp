#include "pgotypes.h"
#include "s/simul.h"

// returns non-zero corresponding to max battle cost if previous could dmax
static unsigned
prev_dmax(const species &s){
  const species *prev = s.previous_evolution();
  if(prev){
    if(prev->dmax){
      return prev->dmax;
    }
    return prev_dmax(*prev);
  }
  return 0;
}

// returns true if a previous evolution was available as a shadow
static bool
prev_shadow(const species &s){
  const species *prev = s.previous_evolution();
  if(prev){
    if(prev->shadow){
      return true;
    }
    return prev_shadow(*prev);
  }
  return false;
}

// certain properties ought be the same for lower family members.
static bool
test_family(const species &s){
  for(const species *prev = s.previous_evolution() ; prev ; prev = prev->previous_evolution()){
    if(prev_shadow(s) && !s.shadow){
      std::cerr << prev->name << " shadow != " << s.name << " shadow" << std::endl;
      throw std::exception();
    }
    if(prev->shiny != s.shiny){
      if(prev->name != "Cosmog" && prev->name != "Cosmoem"){
        std::cerr << prev->name << " shiny != " << s.name << " shiny" << std::endl;
        throw std::exception();
      }
    }
    if(prev_dmax(s) > s.dmax){
      std::cerr << prev->name << " dmax > " << s.name << " dmax" << std::endl;
      throw std::exception();
    }
    if(s.dmax > 5 && s.dmax != UINT_MAX){
      std::cerr << "dmax value illegal: " << s.dmax << std::endl;
      throw std::exception();
    }
  }
  return true;
}

static bool
test_species(const species &s){
  // verify that all attacks are in attack table, and that there is at least
  // one fast attack and one charged attack.
  bool sawf = false;
  bool sawc = false;
  for(auto ait = s.attacks.begin() ; ait != s.attacks.end() ; ++ait){
    const auto a = *ait;
    // check that fast attacks precede charged attacks in attack list
    if(fast_attack_p(*a)){
      if(sawc){
        std::cerr << "fast attack " << a->name << " followed charged attack in " << s.name << std::endl;
        throw std::exception();
      }
      sawf = true;
    }else if(charged_attack_p(*a)){
      sawc = true;
    }
    // check that all attacks are on the full attack list
    bool atkingtable = false;
    attackslist alist;
    const attack *ta;
    while( (ta = alist.next()) ){
      if(attack_named_p(ta, a->name)){
        atkingtable = true;
        break;
      }
    }
    if(!atkingtable){
      std::cerr << "table missing attack " << a->name << " learned by " << s.name << std::endl;
      throw std::exception();
    }
    // check that the attack isn't duplicated
    for(auto bit = ait + 1 ; bit != s.attacks.end() ; ++bit){
      if((*bit)->name == a->name){
        std::cerr << a->name << " was duplicated" << std::endl;
        throw std::exception();
      }
    }
  }
  // check that cost group is correct for category
  switch(s.category){
    case species::CAT_MYTHICAL:
    case species::CAT_LEGENDARY:
    case species::CAT_FUSION:
    case species::CAT_CROWNED:
    case species::CAT_ULTRABEAST:
      if(s.a2cost != 100){
        std::cerr << "expected cost 100, got " << s.a2cost << " for " << s.name << std::endl;
        throw std::exception();
      }
      break;
    case species::CAT_FPARTNER:
      if(s.a2cost != 10){
        std::cerr << "expected cost 10, got " << s.a2cost << " for " << s.name << std::endl;
        throw std::exception();
      }
      break;
    case species::CAT_NORMAL:
      if(s.a2cost >= 100){
        std::cerr << "expected cost < 100, got " << s.a2cost << " for " << s.name << std::endl;
        throw std::exception();
      }
      break;
    case species::CAT_BABY:
      if(s.a2cost != 10){
        std::cerr << "expected cost 10, got " << s.a2cost << " for " << s.name << std::endl;
        throw std::exception();
      }
      if(!s.from.empty()){
        std::cerr << "baby pokémon " << s.name << " shouldn't have precursors" << std::endl;
        throw std::exception();
      }
      if(s.shadow){
        std::cerr << "baby pokémon " << s.name << " can't be a shadow" << std::endl;
        throw std::exception();
      }
      break;
    default:
      std::cerr << "unhandled category " << s.category << std::endl;
      throw std::exception();
  }
  // check that anything with an evolution condition is an actual evolution
  if(!s.previous_evolution()){
    if(s.evolkm){
      std::cerr << "evolkm without base form for " << s.name << std::endl;
      throw std::exception();
    }
    if(s.evolitem != species::EVOL_NOITEM){
      if(!bidirectional_evol_p(s)){
        std::cerr << "evol item without base form for " << s.name << std::endl;
        throw std::exception();
      }
    }
  }
  // check that species has fast and charged attacks defined
  if(!sawf || !sawc){
    std::cerr << "missing fast/charged on " << s.name << std::endl;
    throw std::exception();
  }
  // check that the species's elite attacks are in the species's full attack list
  for(const auto &e : s.elite){
    bool found = false;
    for(const auto &a : s.attacks){
      if(a == e){
        found = true;
        break;
      }
    }
    if(!found){
      std::cerr << "elite attack " << e->name << " missing on " << s.name << std::endl;
      throw std::exception();
    }
  }
  // we claim in the typing chapter that ghost/rock is unpopulated when
  // discussing typings with triple resistances
  if(s.t1 == TYPE_GHOST || s.t2 == TYPE_GHOST){
    if(s.t1 == TYPE_ROCK || s.t2 == TYPE_ROCK){
      std::cerr << "ghost/rock became populated!" << std::endl;
      throw std::exception();
    }
  }
  test_family(s);
  return true;
}

bool test_form_family(const std::string &form, unsigned expectedsize){
  auto s = lookup_species(form);
  std::forward_list<species> store;
  std::vector<const species *> family;
  get_family(*s, family, store);
  if(family.size() != expectedsize){
    std::cerr << "unexpected " << form << " family size: " << family.size() << std::endl;
    return false;
  }
  return true;
}

bool test_family(void){
  if(!test_form_family("Charmander", 5)){
    return false;
  }
  if(!test_form_family("Charizard", 3)){
    return false;
  }
  if(!test_form_family("Zygarde 10%", 3)){
    return false;
  }
  if(!test_form_family("Tyrogue", 4)){
    return false;
  }
  return true;
}

bool test_form_manysiblings(const std::string &form, unsigned sibcount){
  auto s = lookup_species(form);
  std::vector<const species *> sibs;
  get_siblings(*s, sibs);
  if(sibs.size() != sibcount){
    std::cerr << "siblings: got " << sibs.size() << " for " << s->name << " expected " << sibcount << std::endl;
    return false;
  }
  return true;
}

bool test_form_siblings(const std::string &form, const std::string &sibname){
  auto s = lookup_species(form);
  std::vector<const species *> sibs;
  get_siblings(*s, sibs);
  if(sibs.size() < 1){
    std::cerr << "didn't find expected sibling for " << s->name << std::endl;
    return false;
  }
  if(sibs.size() > 1){
    std::cerr << "found unexpected siblings (" << sibs.size() << ") for " << s->name << std::endl;
    return false;
  }
  if(sibs[0]->name != sibname){
    std::cerr << "unexpected sibling " << sibs[0]->name << " for " << s->name << std::endl;
    return false;
  }
  return true;
}

bool test_form_nosiblings(const std::string &form){
  auto s = lookup_species(form);
  std::vector<const species *> sibs;
  get_siblings(*s, sibs);
  if(sibs.size()){
    std::cerr << "unexpected sibling " << sibs[0]->name << " for " << s->name << std::endl;
    return false;
  }
  return true;
}

bool test_siblings(void){
  if(!test_form_siblings("Zorua", "Hisuian Zorua")){
    return false;
  }
  if(!test_form_siblings("Hisuian Zorua", "Zorua")){
    return false;
  }
  if(!test_form_siblings("Zoroark", "Hisuian Zorua")){
    return false;
  }
  if(!test_form_siblings("Hisuian Zoroark", "Zorua")){
    return false;
  }
  if(!test_form_siblings("Goomy", "Hisuian Sliggoo")){
    return false;
  }
  if(!test_form_siblings("Sliggoo", "Hisuian Sliggoo")){
    return false;
  }
  if(!test_form_siblings("Goodra", "Hisuian Sliggoo")){
    return false;
  }
  if(!test_form_siblings("Hisuian Goodra", "Goomy")){
    return false;
  }
  if(!test_form_siblings("Hisuian Sliggoo", "Goomy")){
    return false;
  }
  if(!test_form_manysiblings("Genesect", 4)){
    return false;
  }
  if(!test_form_manysiblings("Pichu", 6)){
    return false;
  }
  if(!test_form_manysiblings("Alolan Raichu", 6)){
    return false;
  }
  if(!test_form_manysiblings("Rotom", 5)){
    return false;
  }
  if(!test_form_nosiblings("Zygarde 10%")){
    return false;
  }
  return true;
}

bool test_stardust(){
  const std::vector<std::pair<std::string, unsigned>> tests = {
    { "Alolan Raichu", 300, },
    // FIXME
  };
  for(const auto &t : tests){
    const auto s = lookup_species(t.first);
    if(!s){
      throw std::exception();
    }
    auto r = s->stardust_reward();
    if(r != t.second){
      std::cerr << "stardust for " << t.first << " was " << r << std::endl;
      return false;
    }
  }
  return true;
}

bool test_sdex(){
  for(auto s = species_begin() ; s != species_end() ; ++s){
    if(!test_species(*s)){
      return false;
    }
  }
  if(!test_stardust()){
    return false;
  }
  if(!test_family()){
    return false;
  }
  if(!test_siblings()){
    return false;
  }
  return true;
}

// fast and charged attacks
static bool
test_attack(const attack *a){
  if(gmax_attack_p(*a)){
    std::cerr << "falsely identified as g-max attack: " << a->name << std::endl;
    throw std::exception();
  }
  if(max_attack_p(*a)){
    std::cerr << "falsely identified as max attack: " << a->name << std::endl;
    throw std::exception();
  }
  if(charged_attack_p(*a)){
    if(a->energytrain >= 0){
      std::cerr << "invalid 3x3 energy for charged attack " << a->name << std::endl;
      throw std::exception();
    }
    if(a->chance_opp_attack){
      if(!a->opp_attack){
        std::cerr << "chance opp attack without opp attack buff " << a->name << std::endl;
        throw std::exception();
      }
    }else if(a->opp_attack){
      std::cerr << "opp attack buff without chance " << a->name << std::endl;
      throw std::exception();
    }
    if(a->chance_opp_defense){
      if(!a->opp_defense){
        std::cerr << "chance opp defense without opp defense buff " << a->name << std::endl;
        throw std::exception();
      }
    }else if(a->opp_defense){
      std::cerr << "opp defense buff without chance " << a->name << std::endl;
      throw std::exception();
    }
    if(a->chance_user_attack){
      if(!a->user_attack){
        std::cerr << "chance user attack without user attack buff " << a->name << std::endl;
        throw std::exception();
      }
    }else if(a->user_attack){
      std::cerr << "user attack buff without chance " << a->name << std::endl;
      throw std::exception();
    }
    if(a->chance_user_defense){
      if(!a->user_defense){
        std::cerr << "chance user defense without user defense buff " << a->name << std::endl;
        throw std::exception();
      }
    }else if(a->user_defense){
      std::cerr << "user defense buff without chance " << a->name << std::endl;
      throw std::exception();
    }
    if(a->chance_opp_attack > 1000 || a->chance_opp_defense > 1000
        || a->chance_user_attack > 1000 || a->chance_user_defense > 1000){
      std::cerr << "invalid chance of buff " << a->name << std::endl;
      throw std::exception();
    }
    // we claim in attacks.tex that no attack buffs the opponent; if this
    // changes, we need remove that claim.
    if(a->opp_defense > 0 || a->opp_attack > 0){
      std::cerr << a->name << " buffs opponent" << std::endl;
      throw std::exception();
    }
    // 1 bar is 33, 2 bars are 50, and 3 bars are 100
    // struggle is 0 for whatever reason, ugh
    if(a->energyraid && a->energyraid != 33 && a->energyraid != 50 && a->energyraid != 100){
      std::cerr << a->name << " has invalid raid energy " << a->energyraid << std::endl;
      throw std::exception();
    }
  }else if(fast_attack_p(*a)){
    if(a->energytrain < 0){ // transform builds zero energy
      std::cerr << "invalid 3x3 energy for fast attack " << a->name << std::endl;
      throw std::exception();
    }
  }else{
    std::cerr << "uncategorized attack " << a->name << std::endl;
    throw std::exception();
  }
  // check attack power
  if(a->powerraid < 0){
    std::cerr << "invalid Nx1 power for attack " << a->name << std::endl;
    throw std::exception();
  }
  if(a->animdur <= 0){
    std::cerr << "invalid animation duration for attack " << a->name << std::endl;
    throw std::exception();
  }
  return true;
}

static bool
unit_test_types(void){
  static struct {
    const char* teststr;
    pgo_types_e testt;
  } tests[] = {
    { "flying", TYPE_FLYING, },
    { "ghOst", TYPE_GHOST, },
    { " ghost", TYPECOUNT, },
    { nullptr, TYPECOUNT, },
  };
  for(auto test = tests ; test->teststr ; ++test){
    pgo_types_e lext = lookup_type(test->teststr);
    if(lext != test->testt){
      std::cerr << "mislexed type \"" << test->teststr << "\"" << std::endl;
      throw std::exception();
    }
  }
  return true;
}

static bool
test_gmax(void){
  for(auto gatk = gmaxattacks_begin() ; gatk != gmaxattacks_end() ; ++gatk){
    if(!lookup_species(gatk->sname)){
      std::cerr << "couldn't find gmax species " << gatk->sname << std::endl;
      throw std::exception();
    }
    if(!gmax_attack_p(*gatk)){
      std::cerr << "didn't identify as g-max: " << gatk->sname << std::endl;
      throw std::exception();
    }
  }
  return true;
}

static bool
test_mega(void){
  for(auto s = species_begin() ; s != species_end() ; ++s){
    for(const auto &m : s->mforms){
      if(!m.initialcost || (m.initialcost % 100)){
        std::cerr << "invalid initial cost " << m.initialcost << " for " << m.name << std::endl;
        throw std::exception();
      }
      if(m.plusatk && !charged_attack_p(*m.plusatk)){
        std::cerr << "invalid non-charged plus attach " << m.plusatk->name << " for " << m.name << std::endl;
        throw std::exception();
      }
      // verify that the mega's name reduces to its base name
      if(!m.name.contains(s->name)){
        std::cerr << m.name << " didn't contain " << s->name << std::endl;
        throw std::exception();
      }
      if(m.plusatk){
        if(!m.plusatk->name.contains('+')){
          std::cerr << m.name << " had invalid +attack " << m.plusatk->name << std::endl;
          throw std::exception();
        }
        if(m.plusatk->energyraid != 100){
          std::cerr << m.name << " had +attack with invalid Nx1 energy cost " << m.plusatk->name << std::endl;
          throw std::exception();
        }
      }
    }
  }
  return true;
}

static bool
test_tnames(void){
  const char* bug = tname_capitalized(TYPE_BUG);
  if(strcmp(bug, "Bug")){
    return false;
  }
  const char* water = tname_capitalized(TYPE_WATER);
  if(strcmp(water, "Water")){
    return false;
  }
  return true;
}

static bool
test_costs(void){
  const struct {
    const std::string name;
    unsigned cost;
  } tests[] = {
    { "Meltan",     0, },
    { "Melmetal",   400, },
    { "Gastly",     0, },
    { "Haunter",    25, },
    { "Gengar",     100, },
    { "Toxel",      0, },
    { "Toxtricity", 400, },
    { "Sneasler",   100, },
    { "Tyrogue",    0, },
    { "Hitmontop",  25, },
    { "Marill",     25, },
    { "Azumarill",  25, },
    { "Pidgeotto",  12, },
    { "Pidgeot",    50, },
    { "Pikachu",    25, },
    { "Raichu",     50, },
    { "Roserade",   100, },
    { "Gourgeist",  200, },
    { "Roserade",   100, },
    { "Mega Abomasnow",  0, },
    { "Abomasnow",  50, },
    { "Mega Chandelure",  0, },
    { "Chandelure", 100, },
  };
  for(const auto &t : tests){
    species smeg;
    auto s = lookup_species(t.name);
    if(!s){
      if(!lookup_mega(t.name, &smeg)){
        std::cerr << "error looking up " << t.name << std::endl;
        return false;
      }
      s = &smeg;
    }
    auto c = evolcost(*s);
    if(c != t.cost){
      std::cerr << "expected " << t.cost << " for " << t.name << " got " << c << std::endl;
      return false;
    }
  }
  return true;
}

struct leaguetest {
  const std::string name;
  bool gl, ul, ml;
};

bool test_usable_league(void){
  std::vector<leaguetest> tests{
    { "Necrozma Dawn Wings", false, true, true, },
    { "Morpeko", true, true, false, },
    { "Wobbuffet", true, false, false, },
    { "Swampert", true, true, true, },
  };
  for(const auto &t : tests){
    const species *s = lookup_species(t.name);
    if(!s){
      throw std::exception();
    }
    if(usable_in_gl(*s) != t.gl){
      std::cerr << "unexpected result for " << t.name << " in gl" << std::endl;
      return false;
    }
    if(usable_in_ul(*s) != t.ul){
      std::cerr << "unexpected result for " << t.name << " in ul" << std::endl;
      return false;
    }
    if(usable_in_ml(*s) != t.ml){
      std::cerr << "unexpected result for " << t.name << " in ml" << std::endl;
      return false;
    }
  }
  return true;
}

bool test_order_ivs(void){
  const auto s = lookup_species("Wartortle");
  if(!s){
    throw std::exception();
  }
  unsigned vcount;
  auto st = order_ivs(*s, ULCPCAP, GLCPCAP, statscmp_sprod, &vcount, true);
  if(vcount != 8192){
    std::cerr << "order_ivs() returned " << vcount << " sets, expected 8192" << std::endl;
    return false;
  }
  const auto sttop = st[vcount - 1];
  if(sttop.ia != MAXIVELEM || sttop.id != MAXIVELEM || sttop.is != MAXIVELEM){
    std::cerr << "order_ivs() returned " << sttop.ia << "-" << sttop.id << "-" << sttop.is << ", expected 15-15-15" << std::endl;
    return false;
  }
  // FIXME
  delete[] st;
  return true;
}

bool test_attacks(void) {
  attackslist alist;
  const attack *a;
  while( (a = alist.next()) ){
    if(!test_attack(a)){
      return false;
    }
  }
  if(!lookup_attack("return")){
    std::cerr << "couldn't look up return" << std::endl;
    return false;
  }
  return true;
}

bool test_candy(void) {
  std::vector<std::pair<std::string, std::string>> tests{
    { "Gloom", "Oddish", },
    { "Elekid", "Electabuzz", },
    { "Electabuzz", "Electabuzz", },
    { "Electivire", "Electabuzz", },
    { "Alolan Ninetales", "Vulpix", },
    { "Enamorus Therian", "Enamorus", },
    { "Thundurus Incarnate", "Thundurus", },
    { "Genesect Douse Drive", "Genesect", },
    { "Indeedee Female", "Indeedee", },
    { "Urshifu Rapid Strike", "Kubfu", },
    { "Kleavor", "Scyther", },
    { "Alolan Marowak", "Cubone", },
    { "Mega Mewtwo X", "Mewtwo", },
    { "Pikachu Libre", "Pikachu", },
    { "Captain Pikachu", "Pikachu", },
    { "Burmy Trash", "Burmy", },
    { "Wormadam Trash", "Burmy", },
    { "Mothim", "Burmy", },
  };
  for(const auto &t : tests){
    const auto n = candy_name(t.first);
    if(n != t.second){
      std::cerr << "expected " << t.second << " got " << n << std::endl;
      return false;
    }
  }
  return true;
}

struct kotest {
  struct {
    const std::string n;
    const attack *f;
    const attack *c1;
    const attack *c2;
    unsigned turns;
  } p1, p2;
};

bool test_time_to_ko(){
  const std::vector<kotest> tests{
    { { "Greninja", &ATK_Water_Shuriken, &ATK_Hydro_Cannon, &ATK_Brutal_Swing, 10, },
      { "Skeledirge", &ATK_Incinerate, &ATK_Blast_Burn, &ATK_Shadow_Ball, 26, } },
  };
  for(const auto &t : tests){
    auto s = lookup_species(t.p1.n);
    auto st = find_optimal_set(*s, GLCPCAP, 0, false, calc_pok_sprod);
    s = lookup_species(t.p2.n);
    auto opps = find_optimal_set(*s, GLCPCAP, 0, false, calc_pok_sprod);
    auto ti = st->time_to_ko(*opps, t.p1.f, t.p1.c1, t.p1.c2);
    if(ti != t.p1.turns){
      std::cerr << "expected " << t.p1.turns << " turns, got " << ti << std::endl;
      return false;
    }
    ti = opps->time_to_ko(*st, t.p2.f, t.p2.c1, t.p2.c2);
    if(ti != t.p2.turns){
      std::cerr << "expected " << t.p2.turns << " turns, got " << ti << std::endl;
      return false;
    }
    while(st){
      auto tmp = st->next;
      delete st;
      st = tmp;
    }
    while(opps){
      auto tmp = opps->next;
      delete opps;
      opps = tmp;
    }
  }
  return true;
}

struct simul {
  struct {
    const std::string n;
    const attack *f;
    const attack *c1;
    const attack *c2;
    unsigned wins;
  } p1, p2;
  int dominator;
};

void seed_pmon(pmon &p, const stats *s, const attack *f, const attack *c1, const attack *c2){
  p.s = *s;
  p.fa = f;
  p.ca1 = c1;
  p.ca2 = c2;
}

bool check_results(int dom, const results &r, const simul &test){
  if(dom != test.dominator){
    std::cerr << "unexpected dominator, got " << dom << ", expected " << test.dominator << std::endl;
    return false;
  }
  if(r.wins[0] != test.p1.wins){
    std::cerr << "unexpected p0 wins, got " << r.wins[0] << ", expected " << test.p1.wins << std::endl;
    return false;
  }
  if(r.wins[1] != test.p2.wins){
    std::cerr << "unexpected p1 wins, got " << r.wins[1] << ", expected " << test.p2.wins << std::endl;
    return false;
  }
  return true;
}

bool test_simul(){
  const std::vector<simul> tests{
    { { "Greninja", &ATK_Water_Shuriken, &ATK_Hydro_Cannon, nullptr, 0, },
      { "Arboliva", &ATK_Razor_Leaf, &ATK_Trailblaze, nullptr, 7, }, 1, },
    { { "Greninja", &ATK_Water_Shuriken, &ATK_Hydro_Cannon, &ATK_Brutal_Swing, 172276, },
      { "Skeledirge", &ATK_Incinerate, &ATK_Blast_Burn, &ATK_Shadow_Ball, 49549, }, -1, },
    { { "Clodsire", &ATK_Poison_Sting, &ATK_Megahorn, nullptr, 1507686, },
      { "Sawk", &ATK_Low_Kick, &ATK_Focus_Blast, nullptr, 816321, }, -1, },
    { { "Morpeko", &ATK_Thunder_Shock, &ATK_Aura_Wheel, &ATK_Psychic_Fangs, 22134216, },
      { "Jellicent", &ATK_Hex, &ATK_Surf, &ATK_Shadow_Ball, 4554539, }, -1, },
    { { "Cramorant", &ATK_Peck, &ATK_Surf, &ATK_Fly, 351, },
      { "Crustle", &ATK_Smack_Down, &ATK_Rock_Wrecker, &ATK_Return, 402, }, 1, },
  };
  auto cacheelems = new cacheelem[CACHEELEMS];
  auto cachetags = new cachetag[CACHEELEMS];
  for(const auto &t : tests){
    auto s = lookup_species(t.p1.n);
    auto st = find_optimal_set(*s, GLCPCAP, 0, false, calc_pok_sprod);
    s = lookup_species(t.p2.n);
    auto opps = find_optimal_set(*s, GLCPCAP, 0, false, calc_pok_sprod);
    pmonstate pm;
    seed_pmon(pm[0][0], st, t.p1.f, t.p1.c1, t.p1.c2);
    seed_pmon(pm[1][0], opps, t.p2.f, t.p2.c1, t.p2.c2);
    results r;
    std::cout << "Simulating " << pm[0][0].s.s->name << " vs. " << pm[1][0].s.s->name << std::endl;
    auto res = simulcore(false, r, pm, cacheelems, cachetags);
    if(!check_results(res, r, t)){
      return false;
    }
    // swap p0/p1 and ensure dominator is inverted
    seed_pmon(pm[1][0], st, t.p1.f, t.p1.c1, t.p1.c2);
    seed_pmon(pm[0][0], opps, t.p2.f, t.p2.c1, t.p2.c2);
    std::cout << "Simulating " << pm[0][0].s.s->name << " vs. " << pm[1][0].s.s->name << std::endl;
    results rinv;
    auto resinv = simulcore(false, rinv, pm, cacheelems, cachetags);
    if(!check_results(-resinv, r, t)){
      return false;
    }
    while(st){
      auto tmp = st->next;
      delete st;
      st = tmp;
    }
    while(opps){
      auto tmp = opps->next;
      delete opps;
      opps = tmp;
    }
  }
  delete[] cacheelems;
  delete[] cachetags;
  return true;
}

// sanity check the pgotypes db
int main(void){
  if(!test_tnames()){
    exit(EXIT_FAILURE);
  }
  if(!unit_test_types()){
    exit(EXIT_FAILURE);
  }
  if(!test_gmax()){
    exit(EXIT_FAILURE);
  }
  if(!test_mega()){
    exit(EXIT_FAILURE);
  }
  if(!test_candy()){
    exit(EXIT_FAILURE);
  }
  if(!test_sdex()){
    exit(EXIT_FAILURE);
  }
  if(!test_costs()){
    exit(EXIT_FAILURE);
  }
  if(!test_attacks()){
    exit(EXIT_FAILURE);
  }
  if(!test_order_ivs()){
    exit(EXIT_FAILURE);
  }
  if(!test_usable_league()){
    exit(EXIT_FAILURE);
  }
  if(!test_time_to_ko()){
    exit(EXIT_FAILURE);
  }
  if(!test_simul()){
    exit(EXIT_FAILURE);
  }
  return EXIT_SUCCESS;
}
