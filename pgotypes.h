#ifndef PGOTYPES_H
#define PGOTYPES_H

#include <map>
#include <set>
#include <cmath>
#include <print>
#include <vector>
#include <string>
#include <cstdio>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <forward_list>
#include "pokemon.h"

constexpr unsigned TEAMSIZE = 3;
constexpr int MAXCHARGEDBUFF = 4;
constexpr unsigned MAXIVELEM = 15;
constexpr unsigned ENERGY_MAX = 100;
// one can reach the 99th halflevel (50) through powering up.
// past that, one can get two temporary half-levels through active
// best buddy status, and two temporary half-levels by mega level 4,
// for a total of four extra half-levels.
constexpr unsigned MAX_HALFLEVEL = MAX_HALFLEVEL_BASIC + 4;
static constexpr auto GLCPCAP = 1500;
static constexpr auto ULCPCAP = 2500;
static constexpr auto MAXLEVEL = 80;

// reported on silph road as "average tier 5 mhp" erp!
constexpr unsigned MAXBATTLE_TIER5_MHP = 17000;

// returns integer part, sets *half to 1 if it's a +0.5
// (aren't guaranteed exact representation with floats)
static inline unsigned
halflevel_to_level(unsigned hl, unsigned* half){
  if(hl == 0){
    throw std::invalid_argument("bad halflevel");
  }
  *half = !(hl % 2);
  return (hl + 1) / 2;
}

// input: halflevel (0..10x)
static inline std::ostream &
emit_halflevel_as_level(std::ostream &fp, int hlevel){
  unsigned half;
  unsigned l = halflevel_to_level(hlevel, &half);
  fp << l;
  if(half){
    fp << ".5";
  }
  return fp;
}

// there are 171 distinct species types (18 + C(18, 2))
constexpr unsigned TYPINGCOUNT = 171;

enum pgo_weather_t {
  WEATHER_CLEAR,
  WEATHER_RAIN,
  WEATHER_PARTLY_CLOUDY,
  WEATHER_CLOUDY,
  WEATHER_WINDY,
  WEATHER_SNOW,
  WEATHER_FOG,
  WEATHER_EXTREME,
  WEATHERCOUNT
};

extern const char* WNames[WEATHERCOUNT];
extern const char* WSNames[WEATHERCOUNT]; // secondary names for weather

extern const int trelations[TYPECOUNT][TYPECOUNT]; // FIXME hide this (currently used by dualtypes.cpp)

static const char* tnames[TYPECOUNT + 1] = {
  "bug",
  "dark",
  "dragon",
  "electric",
  "fairy",
  "fighting",
  "fire",
  "flying",
  "ghost",
  "grass",
  "ground",
  "ice",
  "normal",
  "poison",
  "psychic",
  "rock",
  "steel",
  "water",
  "various"
};

int type_relation(pgo_types_e atype, pgo_types_e ttype);

// ranges from -3 to 2, inclusive
inline int typing_relation(pgo_types_e atype, pgo_types_e ttype1, pgo_types_e ttype2){
  int r1 = type_relation(atype, ttype1);
  if(ttype2 == ttype1 || ttype2 == TYPECOUNT){
    return r1;
  }
  int r2 = type_relation(atype, ttype2);
  return r1 + r2;
}

// the range of possible type effect is [ -3 .. 2 ]
constexpr int TEFFECT_MIN = -3;
constexpr int TEFFECT_MAX = 2;
constexpr int TEFFECTRANGE = TEFFECT_MAX - TEFFECT_MIN + 1;

inline float type_effectiveness_mult(int te){
  if(te < TEFFECT_MIN || te > TEFFECT_MAX){
    throw std::invalid_argument("bad type effectiveness");
  }
  // the first four numbers can be represented without error in a 32-bit
  // IEEE754 float, but 1.6 and 2.56 cannot be represented without error in
  // either 32 or 64 bit floats, sadly... all values are just 8/5 ^ t_eff
  constexpr float pow16[TEFFECTRANGE] = { 0.244140625, 0.390625, 0.625, 1, 1.6, 2.56 };
  return pow16[te - TEFFECT_MIN];
}

// calculate type relation of at on dt0 + dt1
static inline float
type_effectiveness(pgo_types_e at, pgo_types_e dt0, pgo_types_e dt1){
  return type_effectiveness_mult(typing_relation(at, dt0, dt1));
}

static inline float mapbuff(int bufflevel){
  static const float buffmap[9] = { 4.0 / 8, 4.0 / 7, 4.0 / 6, 4.0 / 5,
                                    1,
                                    5 / 4.0, 6 / 4.0, 7 / 4.0, 8 / 4.0 };
  return buffmap[bufflevel + 4];
}

// either a fast attack with all charged attacks it can be paired with (on some
// form or another), or a charged attack with all fast attacks yadda yadda.
class attackset {
 public:
  attackset(const attack *a) :
   A(a) {}

  // add if not already present
  void add(const attack *paired) {
    As.try_emplace(paired->name, paired);
  }

  const attack *A;
  std::map<std::string, const attack *> As;
};

static inline bool
fast_attack_p(const attack &a){
  return a.energytrain >= 0; // need 0 to pick up Transform
}

static inline bool
charged_attack_p(const attack &a){
  return a.energytrain < 0;
}

using pairmap = std::map<std::string, attackset>;

// return the dmax attack type corresponding to this fast attack. it is simply
// the attack's type, except for Hidden Power, which always maps to Normal.
static inline pgo_types_e
dmax_attack_type(const attack *a){
  if(a->name == "Hidden Power"){
    return TYPE_NORMAL;
  }
  return a->type;
}

int purification_cost(const species &s);

gmaxattack *lookup_gmax_attack(const species &s);
gmaxattack *gmaxattacks_begin();
gmaxattack *gmaxattacks_end();

static inline bool
gmax_attack_p(const attack &a){
  const std::string prefix = "G-Max";
  if(a.name.compare(0, prefix.length(), prefix) == 0){
    return true;
  }
  return false;
}

static inline bool
max_attack_p(const attack &a){
  const std::string prefix = "Max";
  if(a.name.compare(0, prefix.length(), prefix) == 0){
    return true;
  }
  return false;
}

static inline double
calc_eff_a_raw(unsigned atk, unsigned halflevel){
  return cpm(halflevel) * atk;
}

// calculate eff_a and apply the shadow bonus, if appropriate.
// provide mod_a as atk.
static inline double
calc_eff_a(unsigned atk, unsigned halflevel, bool isshadow){
  auto effa = calc_eff_a_raw(atk, halflevel);
  if(isshadow){
    effa = effa * 6 / 5;
  }
  return effa;
}

// calculate eff_d and apply the shadow penalty, if appropriate.
// provide mod_d as def.
static inline double
calc_eff_d(unsigned def, unsigned halflevel, bool isshadow){
  auto s = cpm(halflevel) * def;
  if(isshadow){
    s = s * 5 / 6;
  }
  return s;
}

// provide mod_s
static inline unsigned
calc_mhp(unsigned sta, unsigned halflevel){
  return floor(cpm(halflevel) * sta);
}

static inline double
calc_sprod(double effa, double effd, unsigned mhp){
  return effa * effd * mhp;
}

static inline double
calc_amean(double effa, double effd, unsigned mhp){
  return (effa + effd + mhp) / 3;
}

static inline double
calc_gmean(double effa, double effd, unsigned mhp){
  return cbrt(calc_sprod(effa, effd, mhp));
}

static inline float
calc_ppe(const attack *a){
  return a->powertrain / static_cast<float>(-a->energytrain);
}

struct stats {
  const species *s;
  unsigned hlevel;          // halflevel 1..99
  unsigned ia, id, is;      // individual vector components
  double effa, effd;        // effective attack and defense
  unsigned mhp;             // max hit points
  int cp;                   // combat power
  double average;           // arithemetic mean of effa, effd, mhp
  double geommean;          // geometric mean of effa, effd, mhp
  float apercent;           // geommean advantage over pessimal level-maxed iv
                            // (not filled out at creation/init time)
  bool shadow;              // is this the shadow variant?
  struct stats* next;

  stats() :
    s(nullptr),
    hlevel(0),
    ia(0),
    id(0),
    is(0),
    effa(0),
    effd(0),
    mhp(0),
    cp(0),
    average(0),
    geommean(0),
    apercent(0),
    shadow(false),
    next(nullptr)
  { }

  void init(const species *S, unsigned Hlevel, unsigned IA, unsigned ID, unsigned IS, bool Shadow){
    s = S;
    hlevel = Hlevel;
    ia = IA;
    id = ID;
    is = IS;
    shadow = Shadow;
    auto moda = s->atk + ia;
    auto modd = s->def + id;
    auto mods = s->sta + is;
    effa = calc_eff_a(moda, hlevel, shadow);
    effd = calc_eff_d(modd, hlevel, shadow);
    mhp = calc_mhp(mods, hlevel);
    cp = calccp(moda, modd, mods, hlevel);
    average = calc_amean(effa, effd, mhp);
    geommean = calc_gmean(effa, effd, mhp);
    next = nullptr;
  }

  stats(const species *S, unsigned Hlevel, unsigned IA, unsigned ID, unsigned IS, bool Shadow) :
    stats()
  {
    if(Hlevel != 0){
      init(S, Hlevel, IA, ID, IS, Shadow);
    }
  }

  auto bulk() const {
    return sqrt(mhp * effd);
  }

  auto statprod() const {
    return effa * effd * mhp;
  }

  void emit_config(std::ostream &fp) const;

  // return the minimum number of turns necessary to ko the opponent using the
  // specified fast attack and charged attack (and optional charged attack)
  unsigned time_to_ko(const stats &opp, const attack *f, const attack *c1, const attack *c2) const;

  private:
  void dfs_time_to_ko(const stats &opp, const attack *f, const attack *c1, const attack *c2,
                      int abuff, int energy, unsigned turns, unsigned &minturns, unsigned hp) const;
  void handle_time_to_ko(const stats &copp, const attack *f, const attack *c,
                         int abuff, int energy, unsigned turns,
                         unsigned &minturns, const attack *cother, unsigned hp) const;

};

inline void summarize_stat(const stats &st){
  std::cout << st.geommean << " " << st.average << " ";
  std::cout << st.cp;
  std::cout << " " << st.effa << " " << st.effd << " " << st.mhp << " ";
  unsigned half;
  unsigned l = halflevel_to_level(st.hlevel, &half);
  std::cout << "\\ivlev{" << st.ia << "}{" << st.id << "}{" << st.is << "}{" << l;
  if(half){
    std::cout << ".5";
  }
  std::cout << "}";
  if(st.shadow){
    std::cout << " \\shadow";
  }
  std::cout << std::endl;
}

static inline int
statscmp_cp(const void *vst1, const void *vst2){
  const stats *st1 = static_cast<const stats*>(vst1);
  const stats *st2 = static_cast<const stats*>(vst2);
  int cp1 = st1->cp;
  int cp2 = st2->cp;
  return cp1 < cp2 ? -1 : cp1 > cp2 ? 1 : 0;
}

static inline int
statscmp_sprod(const void *vst1, const void *vst2){
  const stats *st1 = static_cast<const stats*>(vst1);
  const stats *st2 = static_cast<const stats*>(vst2);
  return st1->statprod() < st2->statprod() ? -1 :
          st1->statprod() > st2->statprod() ? 1 : 0;
}

static inline int
statscmp_gmean(const void *vst1, const void *vst2){
  const stats *st1 = static_cast<const stats*>(vst1);
  const stats *st2 = static_cast<const stats*>(vst2);
  return st1->geommean < st2->geommean ? -1 :
          st1->geommean > st2->geommean ? 1 : 0;
}

static inline int
statscmp_amean(const void *vst1, const void *vst2){
  const stats *st1 = static_cast<const stats*>(vst1);
  const stats *st2 = static_cast<const stats*>(vst2);
  return st1->average < st2->average ? -1 :
          st1->average > st2->average ? 1 : 0;
}

static inline int
statscmp_atk(const void *vst1, const void *vst2){
  const stats *st1 = static_cast<const stats*>(vst1);
  const stats *st2 = static_cast<const stats*>(vst2);
  return st1->effa < st2->effa ? -1 :
          st1->effa > st2->effa ? 1 : 0;
}

static inline int
statscmp_def(const void *vst1, const void *vst2){
  const stats *st1 = static_cast<const stats*>(vst1);
  const stats *st2 = static_cast<const stats*>(vst2);
  return st1->effd < st2->effd ? -1 :
          st1->effd > st2->effd ? 1 : 0;
}

static inline int
statscmp_mhp(const void *vst1, const void *vst2){
  const stats *st1 = static_cast<const stats*>(vst1);
  const stats *st2 = static_cast<const stats*>(vst2);
  return st1->mhp < st2->mhp ? -1 :
          st1->mhp > st2->mhp ? 1 : 0;
}

static inline int
statscmp_bulk(const void *vst1, const void *vst2){
  const stats *st1 = static_cast<const stats*>(vst1);
  const stats *st2 = static_cast<const stats*>(vst2);
  const auto b1 = st1->bulk();
  const auto b2 = st2->bulk();
  return b1 < b2 ? -1 : b1 > b2 ? 1 : 0;
}

static inline unsigned
has_stab_rawest_p(pgo_types_e t0, pgo_types_e t1, pgo_types_e atype){
  if(atype == TYPECOUNT){ // handle Hidden Power as no-stab
    return false;
  }
  return atype == t0 || atype == t1;
}

static inline unsigned
has_stab_raw_p(const species &s, pgo_types_e atype){
  return has_stab_rawest_p(s.t1, s.t2, atype);
}

static inline unsigned
has_stab_p(const species &s, const attack *a){
  return has_stab_raw_p(s, a->type);
}

// apply the 1.2x stab multiplier to a damage calculation
static inline float
calc_stab(float d){
  return d * 6.0 / 5.0;
}

// weather boost in Nx1 mode is 20%
static inline float
calc_wboost(float d){
  return d * 6.0 / 5.0;
}

// get the power of the attack considering STAB (if it applies)
static inline float
calc_eff_power(const species &s, const attack* a){
  unsigned stab = has_stab_p(s, a);
  float power = a->powertrain;
  if(stab){
    power = calc_stab(power);
  }
  return power;
}

static inline float
calc_eff_power_nx1(const species &s, const attack* a){
  unsigned stab = has_stab_p(s, a);
  float power = a->powerraid;
  if(stab){
    power = calc_stab(power);
  }
  return power;
}

unsigned maxlevel_cp_bounded(const species &s, unsigned atk, unsigned def, unsigned sta,
                             int cpceil, int cpfloor, int *cp);

static inline double
calc_pok_sprod(const stats *s){
  return s->statprod();
}

static inline double
calc_pok_amean(const stats *s){
  return s->average;
}

static inline double
calc_pok_gmean(const stats *s){
  return s->geommean;
}

static inline double
calc_pok_cp(const stats *s){
  return s->cp;
}

static inline double
calc_pok_effa(const stats *s){
  return s->effa;
}

static inline double
calc_pok_effd(const stats *s){
  return s->effd;
}

static inline double
calc_pok_mhp(const stats *s){
  return s->mhp;
}

static inline double
calc_pok_bulk(const stats *s){
  return s->bulk();
}

static constexpr unsigned IVLEVVEC =
  (MAXIVELEM + 1) * (MAXIVELEM + 1) * (MAXIVELEM + 1);

// generate stats for each possible IV at its maximum level (subject to cpceil
// and cpfloor). the resulting vector is ordered with ivs changing most
// rapidly, then ivd, then iva.
void generate_ivs_maxlevel(const species &s, int cpceil, int cpfloor,
                           stats *svec, bool shadow);

// generate the stats for each possible IV at its maximum level subject to the
// cpceiling and cpfloor (0 for don't cares), ordered according to fitfxn.
// if doshadows is true AND s->shadow is true, sets will also be created for
// the shadow form.
stats *order_ivs(const species &s, int cpceil, int cpfloor,
                 int(*cmpfxn)(const void*, const void*),
                 unsigned *vcount, bool doshadows);

// instantiation of a pokémon -- species, IVs, and known attacks
struct pmon { // static elements
  struct stats s;
  const attack *fa, *ca1, *ca2;

  pmon() :
    fa(nullptr),
    ca1(nullptr),
    ca2(nullptr)
  {}

};

static inline double
calc_fitfxn(double(*fitfxn)(const stats *), const species &s,
            unsigned ia, unsigned id, unsigned is, unsigned hl,
            bool shadow){
  stats st{&s, hl, ia, id, is, shadow};
//std::cerr << s->name << " " << ia << " " << id << " " << is << " " << hl << std::endl;
  return fitfxn(&st);
}

// returns the optimal levels+ivs (using provided comparable fitness function)
// with a CP less than or equal to cpceil and greater than or equal to cpfloor.
stats *find_optimal_set(const species &s, int cpceil, int cpfloor,
                        bool isshadow, double(*fitfxn)(const stats *));

// t must match some type (case insensitive). there cannot be leading or trailing
// characters, even whitespace.
static inline pgo_types_e
lookup_type(const char *t){
  for(unsigned i = 0 ; i < TYPECOUNT ; ++i){
    if(strcasecmp(t, tnames[i]) == 0){
      return static_cast<pgo_types_e>(i);
    }
  }
  return TYPECOUNT;
}

static inline const species*
lookup_species(const std::string &name){
  for(auto s = species_begin() ; s != species_end() ; ++s){
    if(std::ranges::equal(s->name, name, {},
        [](const auto& c){ return tolower(c); },
        [](const auto& c){ return tolower(c); })){
      return &*s;
    }
  }
  return nullptr;
}

// look up the mega by name. if it is found, return a species synthesized from
// the mega in sbacking
static inline bool
lookup_mega(const std::string &name, species *sbacking){
  for(auto s = species_begin() ; s != species_end() ; ++s){
    for(const auto &m : s->mforms){
      if(std::ranges::equal(m.name, name, {},
          [](const auto& c){ return tolower(c); },
          [](const auto& c){ return tolower(c); })){
        sbacking->synth_mega_species(&*s, m);
        return true;
      }
    }
  }
  return false;
}

static inline void
print_type(pgo_types_e t){
  if(t != TYPECOUNT){
    printf("\\calign{\\includegraphics[height=1em,keepaspectratio]{images/%s.png}}", tnames[t]);
  }
}

// emit the symbols for some typing. nothing is shown for TYPECOUNT, and
// monotypes are only displayed once.
static inline void
print_types(pgo_types_e t1, pgo_types_e t2){
  print_type(t1);
  if(t1 != t2 && t2 != TYPECOUNT){
    putc(' ', stdout);
    print_type(t2);
  }
}

static inline void
print_type_big(pgo_types_e t){
  if(t != TYPECOUNT){
    printf("\\calign{\\includegraphics[height=1.5em,keepaspectratio]{images/%s.png}}", tnames[t]);
  }
}

static inline int
print_types_big(pgo_types_e t1, pgo_types_e t2){
  print_type_big(t1);
  if(t1 != t2){
    putc(' ', stdout);
    print_type_big(t2);
    return 2;
  }
  return 1;
}

// case-insensitive check of attack name
static inline bool
attack_named_p(const attack *a, const std::string &name){
  return std::ranges::equal(a->name, name, {},
      [](const auto& c){ return tolower(c); },
      [](const auto& c){ return tolower(c); }
      );
}

// how many species can learn this attack? we don't count mega/primal forms.
// number that have STAB written to *stab.
static inline unsigned
learner_count(const attack* as, unsigned* stab){
  *stab = 0;
  unsigned count = 0;
  for(auto s = species_begin() ; s != species_end() ; ++s){
    for(const auto &a : s->attacks){
      if(attack_named_p(as, a->name)){
        if(has_stab_p(*s, as)){
          ++*stab;
        }
        ++count;
        break;
      }
    }
    for(const auto &m : s->mforms){
      if(m.plusatk){
        if(attack_named_p(as, m.plusatk->name)){
          if(has_stab_p({&*s, m}, as)){
            ++*stab;
          }
          ++count;
          break;
        }
      }
    }
  }
  return count;
}

// observes order, which might be unexpected. i.e. TYPE_BUG, TYPE_FIGHTING
// matches only bug+fighting, not the functionally equivalent fighting+bug.
static inline unsigned
typing_popcount(pgo_types_e t1, pgo_types_e t2){
  if(t2 == t1){
    t2 = TYPECOUNT;
  }
  unsigned pcnt = 0;
  for(auto s = species_begin() ; s != species_end() ; ++s){
    if((s->t1 == t1 && s->t2 == t2)){// || (s->t2 == t1 && s->t1 == t2)){
      ++pcnt;
    }
  }
  return pcnt;
}

static inline int
escape_cpp_string(const std::string &s){
  for(char c : s){
    if(c != '%'){
      std::cout << c;
    }else{
      std::cout << "\\%";
    }
  }
  return 0;
}

static inline bool
exclusive_attack_p(const species &s, const attack *a){
  for(const auto &atk : s.elite){
    if(a->name == atk->name){
      return true;
    }
  }
  return false;
}

// does this species have one or more mega form?
static inline bool
has_mega(const species &s){
  if(s.mforms.size()){
    return true;
  }
  return false;
}

// does this species have a Dynamax form?
static inline bool
has_dmax(const species &s){
  return s.dmax;
}

// does this species have a Gigantamax form?
static inline bool
has_gmax(const species &s){
  return !!lookup_gmax_attack(s);
}

static inline bool
has_max_attack(const species &s){
  if(has_dmax(s)){
    return true;
  }
  // don't use has_gmax() -- that's based on name lookup. an actual gmax
  // species will have dmax set to GMAX_TIER and thus have already matched.
  if(s.name.contains("Crowned")){
    return true;
  }
  if(s.name == "Eternatus"){
    return true;
  }
  return false;
}

// fill in vec with persistent evolution target(s), if there are any.
// return true if there was at least one, and false otherwise.
static bool
get_persistent_evolutions(const species &s, std::vector<const species*>& vec){
  for(auto t = species_begin() ; t != species_end() ; ++t){
    if(t->from == s.name){
      vec.push_back(&*t);
    }
  }
  return vec.size() > 0;
}

// fill in vec with immediate evolution target(s), if there are any.
// return true if there was at least one, and false otherwise.
static inline bool
get_evolutions(const species &s, std::vector<const species*> &vec,
               std::forward_list<species> &store){
  for(auto t = species_begin() ; t != species_end() ; ++t){
    if(t->from == s.name){
      vec.push_back(&*t);
    }
  }
  for(const auto &m : s.mforms){
    store.emplace_front(&s, m);
    vec.push_back(&store.front());
  }
  return vec.size() > 0;
}

// fill in vec with evolutionary line depth-first starting with s (not
// necessarily the base of the family!). includes mega evolutions and other
// form changes, but not siblings, nor their lines.
void get_family(const species &s, std::vector<const species*> &vec,
                std::forward_list<species> &store);

// get siblings of s -- root of anything in the same family as s, but is not on
// its evolutionary tree. usually regional forms.
void get_siblings(const species &s, std::vector<const species *> &sibs);

#define REGION_COUNT 11

static inline int
region_idx_first(unsigned region){
  static const int regfirst[] = {
    1, 152, 252, 387, 494, 650, 722, 808, 810, 899, 906
  };
  if(region > sizeof(regfirst) / sizeof(*regfirst)){
    std::cerr << "don't know region " << region << std::endl;
    throw std::invalid_argument("bad region");
  }
  return regfirst[region];
}

static inline int
region_idx_last(unsigned region){
  if(region == REGION_COUNT - 1){
    return 1025;
  }
  return region_idx_first(region + 1) - 1;
}

// determine generation from pokédex entry. return -1 on failure.
// returns 0..GENERATION_COUNT - 1, which map to 1..GENERATION_COUNT.
static inline int
idx_to_region_int(int idx){
  for(int i = 0 ; i < REGION_COUNT ; ++i){
    if(idx <= region_idx_last(i)){
      return i;
    }
  }
  throw std::invalid_argument("bad idx");
}

static inline const char *
idx_to_region(int idx){
  static const char *regions[] = {
    "Kanto", "Johto", "Hoenn", "Sinnoh", "Unova", "Kalos",
    "Alola", "Unknown", "Galar", "Hisui", "Paldea",
  };
  int r = idx_to_region_int(idx);
  return regions[r];
}

#define GENERATION_COUNT 9

static inline int
generation_idx_last(unsigned gen){
  static const int genlast[GENERATION_COUNT] = {
    151, 251, 386, 493, 649, 721, 809, 905, 1025
  };
  if(gen > sizeof(genlast) / sizeof(*genlast)){
    std::cerr << "don't know generation " << gen << std::endl;
    throw std::invalid_argument("bad generation");
  }
  return genlast[gen];
}

static inline int
generation_idx_first(int gen){
  if(gen == 0){
    return 1;
  }
  return generation_idx_last(gen - 1) + 1;
}

// determine generation from pokédex entry. return -1 on failure.
// returns 0..GENERATION_COUNT - 1, which map to 1..GENERATION_COUNT.
static inline int
idx_to_generation_int(int idx){
  for(int i = 0 ; i < GENERATION_COUNT ; ++i){
    if(idx <= generation_idx_last(i)){
      return i;
    }
  }
  throw std::invalid_argument("bad idx");
}

static inline const char *
idx_to_generation(int idx){
  int g = idx_to_generation_int(idx);
  if(g >= 0 && g < GENERATION_COUNT){
    static const char *genstrs[GENERATION_COUNT] = {
      "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"
    };
    return genstrs[g];
  }
  return nullptr;
}

// get the number of persistent evolutions above this species. e.g. for ralts
// return 3 (kirlia, gallade, gardevoir), for kirlia return 2, for gallade
// return 0. the vector is populated with all evolutions, topologically sorted,
// and the return value is equal to its size.
static inline unsigned
get_evolution_count(const species &s, std::vector<const species*>& vec){
  unsigned ret = 0;
  std::vector<const species*> evols;
  get_persistent_evolutions(s, evols);
  ret += evols.size();
  for(const auto e : evols){
    vec.push_back(e);
    ret += get_evolution_count(*e, vec);
  }
  return ret;
}

// return the named charged attack iff s can learn it
static inline const attack *
species_charged_attack(const species *s, const char *aname){
  if(attack_named_p(&ATK_Return, aname)){
    return s->shadow ? &ATK_Return : nullptr;
  }
  for(const auto a : s->attacks){
    if(!charged_attack_p(*a)){
      continue;
    }
    if(!attack_named_p(a, aname)){
      continue;
    }
    return a;
  }
  return nullptr;
}

// return the named fast attack iff s can learn it
static inline const attack *
species_fast_attack(const species *s, const char *aname){
  for(const auto a : s->attacks){
    if(!fast_attack_p(*a)){
      continue;
    }
    if(!attack_named_p(a, aname)){
      continue;
    }
    return a;
  }
  return nullptr;
}

// pass in argv at the start of the pmon spec with argc downadjusted
int lex_pmon(pmon* p, int *argc, char ***argv);

static inline bool
aset_can_throw_p(const std::vector<const attack*>& atks, pgo_types_e t0, pgo_types_e t1){
  bool b0 = false;
  bool b1 = false;
  for(const auto a : atks){
    if(fast_attack_p(*a)){
      continue;
    }
    if(a->type == t0){
      b0 = true;
    }
    if(a->type == t1){
      b1 = true;
    }
  }
  return b0 && (b1 || t1 == TYPECOUNT);
}

// can the specified species throw a charged attack of type t0, and (if
// t1 is not TYPECOUNT) a charged attack of type t1?
static inline bool
species_can_throw_p(const species *s, pgo_types_e t0, pgo_types_e t1){
  return aset_can_throw_p(s->attacks, t0, t1);
}

// calculate DRA for the given typing
float calc_dra(pgo_types_e t1, pgo_types_e t2);

// track typing sets and DRA
struct typing {
  pgo_types_e t1, t2;
  float dra;
  std::vector<species> pop;

  typing(pgo_types_e T1, pgo_types_e T2, speciesit begin, speciesit end) :
    t1(T1),
    t2(T2)
  {
    dra = calc_dra(t1, t2);
    for(auto s = begin ; s != end ; ++s){
      if((s->t1 == t1 && s->t2 == t2) || (s->t1 == t2 && s->t2 == t1)){
        pop.push_back(*s);
      }
    }
  }
};

// calculate Attack Relation Average--the average attack multiplier achived by
// the provided attack type set, considering all possible target typings (even
// those which are unpopulated).
float calc_mara(pgo_types_e t0, pgo_types_e t1, pgo_types_e plustype,
                int totals[TEFFECTRANGE], const std::vector<typing> &typings);

// track attack sets and firing typings by ARA/sARA
struct typeset {
  pgo_types_e t0;
  pgo_types_e t1; // can be the same as t1 if we only have one attack type
  pgo_types_e plustype; // megas can have a third "plus" attack; TYPECOUNT indicates no such thing
  // throwing typing. tt1 is TYPECOUNT for monotypings.
  pgo_types_e tt0;
  pgo_types_e tt1;
  int totals[6];  // we range from -3 to 2, inclusive
  // population that can learn charged attacks of these types, and have the specified typing
  std::vector<const species*> learnpop;
  std::vector<const mega*> learnpopm;
  float ara;      // either ARA or mARA, depending on whether we got an empty target typing set
  float sara;     // likewise either sARA or smARA

  typeset(pgo_types_e T0, pgo_types_e T1, pgo_types_e Plustype,
          pgo_types_e TT0, pgo_types_e TT1,
          speciesit begin, speciesit end,
          const std::vector<typing> &typings) :
      t0(T0),
      t1(T1),
      plustype(Plustype),
      tt0(TT0),
      tt1(TT1)
  {
    const std::vector<typing> *ourtypes = &typings;
    std::vector<typing> alltypes;
    if(typings.empty()){
      all_typings(alltypes, begin, end);
      ourtypes = &alltypes;
    }
    ara = calc_mara(t0, t1, plustype, totals, *ourtypes);
    if(plustype != TYPECOUNT){
      // for 3-sets, only consider the megas
      for(auto s = begin ; s != end ; ++s){
        if(!species_can_throw_p(&*s, t0, t1)){
          continue;
        }
        for(const auto &m : s->mforms){
          if(!m.plusatk){
            continue;
          }
          if(m.plusatk->type != plustype){
            continue;
          }
          if((m.t1 == tt0 && m.t2 == tt1) || (m.t2 == tt0 && m.t1 == tt1)
              || (s->t1 == tt0 && tt1 == TYPECOUNT) || (tt0 == TYPECOUNT)){
            // need to ensure this derived mega is actually in our population
            if(std::find_if(begin, end, [=](const species &s){ return s.name == m.name; }) != end){
              learnpopm.emplace_back(&m);
            }
          }
        }
      }
    }else{
      // do *not* check the megas; mega evolution doesn't otherwise change attack sets
      // FIXME that seems incorrect in an age of sARAs?
      for(auto s = begin ; s != end ; ++s){
        if(species_can_throw_p(&*s, t0, t1)){
          // only consider monadic attack sets if that's all we can do
          if(t1 == t0){
            bool monoattacktype = true;
            for(const auto *a : s->attacks){
              if(charged_attack_p(*a) && a->type != t0){
                monoattacktype = false;
                break;
              }
            }
            if(!monoattacktype){
              continue;
            }
          }
          if((s->t1 == tt0 && s->t2 == tt1) || (s->t2 == tt0 && s->t1 == tt1)
              || (s->t1 == tt0 && tt1 == TYPECOUNT) || (tt0 == TYPECOUNT)){
            learnpop.emplace_back(&*s);
          }
        }
      }
    }
    sara = sARA(*ourtypes);
  }

  // only emits if there is a population
  // if poprow, population goes in its own row, stretched the full width
  void emit_with_pop(std::ostream &fp, bool poprow, bool subdir, bool pdir) const;

  // always emits, includes sARA, and leaves out population info
  void emit(std::ostream &fp, bool pdir) const;

  // for equality, we check that the attack types are the same, that the
  // type effectiveness counts are the same, and that ara/sara are
  // equivalent. we do *not* check that the typing is equivalent, since
  // this is used to fold distinct typings back up.
  friend bool operator==(const typeset &l, const typeset &r) {
    if(l.sara != r.sara){
      return false;
    }
    if(l.ara != r.ara){
      return false;
    }
    const auto totsize = sizeof(l.totals);
    if(memcmp(l.totals, r.totals, totsize)){
      return false;
    }
    return true;
  }

  friend bool operator<(const typeset &l, const typeset &r) {
    if(l.sara < r.sara){
      return true;
    }else if(r.sara < l.sara){
      return false;
    }
    if(l.ara < r.ara){
      return true;
    }else if(r.ara < l.ara){
      return false;
    }
    if(l.learnpop.size() < r.learnpop.size()){
      return true;
    }else if(r.learnpop.size() < l.learnpop.size()){
      return false;
    }
    if(l.t0 < r.t0){
      return true;
    }else if(r.t0 < l.t0){
      return false;
    }
    if(l.t1 < r.t1){
      return true;
    }else if(r.t1 < l.t1){
      return false;
    }
    if(l.tt0 < r.tt0){
      return true;
    }else if(r.tt0 < l.tt0){
      return false;
    }
    if(l.tt1 < r.tt1){
      return true;
    }else if(r.tt1 < l.tt1){
      return false;
    }
    if(l.plustype < r.plustype){
      return true;
    }else if(r.plustype < l.plustype){
      return false;
    }
    throw std::exception(); // we had a duplicate
  }

  friend bool operator>(const typeset &l, const typeset &r) {
    return !(l < r);
  }

private:
  void emitcore(std::ostream &fp, bool pdir) const;
  void all_typings(std::vector<typing> &typings, speciesit begin, speciesit end);
  float sARA(const std::vector<typing> &typings) const;

};

// build all attack sets effected by the population iterated over through begin..end.
void build_pop_typesets(speciesit begin, speciesit end, std::vector<typeset> &tsets,
                        const std::vector<typing> &typings);

// combine typesets having the same effectiveness tables.
void combine_typesets(std::vector<typeset> &tsets);

// return count of shadow forms and shadow forms with normal type
static inline unsigned
shadow_count(unsigned* shadnormals){
  unsigned shadows = 0;
  *shadnormals = 0;
  for(auto t = species_begin() ; t != species_end() ; ++t){
    if(t->shadow){
      ++shadows;
      if(t->t1 == TYPE_NORMAL || t->t2 == TYPE_NORMAL){
        ++*shadnormals;
      }
    }
  }
  return shadows;
}

static inline int
escape_string(const char *s){
  for(const char* curs = s ; *curs ; ++curs){
    if(*curs != '%'){
      if(printf("%c", *curs) < 0){
        return -1;
      }
    }else{
      if(printf("\\%%") < 0){
        return -1;
      }
    }
  }
  return 0;
}

struct maxcandidate {
  const species* s;   // species
  std::string aname;  // attack name
  unsigned hlevel;    // halflevel
  bool gmaxpower;     // gmax/eternatus power scale? if not, dmax/crowned.
  bool hasstab;       // do we have stab for the attack?
  unsigned iva;       // attack iv 0..15
  float teffective;   // type effectiveness
  pgo_types_e atype;  // attack type
  unsigned maxlevel;  // [ 1..4 ]

  maxcandidate(const species *S, const std::string &Aname, unsigned Hlevel,
               bool Gmaxpower, bool Hasstab, unsigned Iva, float Teffective,
               pgo_types_e Atype, int Maxlevel) :
    s(S),
    aname(Aname),
    hlevel(Hlevel),
    gmaxpower(Gmaxpower),
    hasstab(Hasstab),
    iva(Iva),
    teffective(Teffective),
    atype(Atype),
    maxlevel(Maxlevel)
  { }

  float powprod(void) const {
    unsigned p = gmaxpower ? GMAX_POWER[maxlevel - 1] : DMAX_POWER[maxlevel - 1];
    float rp = hasstab ? calc_stab(p) : p;
    rp *= teffective;
    return rp * calc_eff_a(s->atk + iva, hlevel, false);
  }

  void emit(std::ostream &fp, unsigned maxp, bool unified, bool pdir) const;

  // only print a value in that column which corresponds to our typing
  // effectiveness, and do not scale it.
  void emit_p0(std::ostream &fp, unsigned maxp, bool unified, bool pdir) const;

  bool operator<(const maxcandidate& r) const {
    if(powprod() < r.powprod()){
      return true;
    }
    return false;
  }

  bool operator>(const maxcandidate& r) const {
    if(powprod() > r.powprod()){
      return true;
    }
    return false;
  }
};

bool pvp_banned_p(const species &s);
bool pve_banned_p(const species &s);
void emit_max_cand(const maxcandidate& c, unsigned maxp);
void print_species_latex(const species &s, bool overzoom, bool bg, bool mainform);
void filter_by_types(int t1, int t2, bool overzoom, bool mainform);
void add_max_candidate(std::vector<maxcandidate> &cands, const species *s,
                       const std::string &aname, bool gmaxpower, bool stab,
                       pgo_types_e atype, float teffect, bool unified);
void emit_typing_list(pgo_types_e i, pgo_types_e j);
uint64_t pgo_xp_for_level(int l);
const char* max_attack_name(pgo_types_e t);
const attack *lookup_attack(const std::string &s);
void emit_attack(const species &s, const attack *a);
void summarize_buffs(const attack *a);

// to iterate over all attacks
struct attackslist {
  // species list iterator
  std::vector<species>::const_iterator sit;
  // attack list iterator within species
  std::vector<const attack *>::const_iterator ait;
  // mega iterator within species
  std::vector<mega>::const_iterator mit;
  // freak attack iterator (frustration, return)
  std::vector<const attack *>::const_iterator fit;
  // each attack should only be returned once
  std::set<const attack *> seen;

  attackslist() {
    sit = species_begin();
    ait = sit->attacks.begin();
    mit = sit->mforms.begin();
    fit = global_attacks.begin();
  }

  const attack *next(void);

  static const std::vector<const attack *> global_attacks;
};


// can this species learn more than one charged attack?
bool multiple_charged_attacks(const species &s);

// look up any unique mechanics for the attack name
std::string unique_attack_mechanics(const std::string &name);

// list of names of battle forms (usually empty)
const std::vector<std::string> &battle_forms(const species &s);

const char *tname_capitalized(pgo_types_e t);

// can this species revert to a previous form?
bool bidirectional_evol_p(const species &s);

inline const char*
tname_capitalized(int i){
  if(i < static_cast<int>(TYPESTART) || i >= static_cast<int>(TYPECOUNT)){
    return nullptr;
  }
  return tname_capitalized(static_cast<pgo_types_e>(i));
}

pgo_weather_t type_weather_boost(pgo_types_e t);

// a full typing can be boosted by one or two different types of weather.
// w1 and w2 will both hold valid weather typings, but they might be the same.
inline void
typing_weather_boosts(pgo_types_e t1, pgo_types_e t2, pgo_weather_t &w1, pgo_weather_t &w2){
  w1 = type_weather_boost(t1);
  w2 = type_weather_boost(t2);
}

// how much candy to evolve *into* this form? returns 0 if we don't evolve
// using candy (including all megas).
unsigned evolcost(const species &s);

// emit a string fit for a latex file label
int label_string(const char *s);

// is species s usable, given the specified minimum and maximum cp? it must
// have at least one IV+level configuration within the range. specify 0 as
// a don't-care. this is a fairly expensive function.
bool usable_in_league(const species &s, int min, int max);

inline bool usable_in_gl(const species &s){
  return usable_in_league(s, 0, GLCPCAP);
}

inline bool usable_in_ul(const species &s){
  return usable_in_league(s, GLCPCAP, ULCPCAP);
}

inline bool usable_in_ml(const species &s){
  return usable_in_league(s, ULCPCAP, 0);
}

// extract all the typings from the generated population.
// typepop will be a set of them with no duplicates.
void generate_targtypes(speciesit begin, speciesit end,
                        std::vector<std::pair<pgo_types_e, pgo_types_e>> &typepop);

bool compute_coversets(const std::vector<std::pair<pgo_types_e, pgo_types_e>> &tpop, int level,
                       std::vector<std::vector<pgo_types_e>> &out);


// get the optimal stats for each member of the population, and sort them
// according to gmean. remove any member of the population that is less than
// 2/3 of the maximum. this selects "viable" participants for cups.
int generate_optstats(int cpbound, std::vector<species> &pop, std::vector<stats> &sols);

// name of family candy, e.g. elekid/electabuzz/electivire all map to
// electabuzz, eevee and all eevolutions map to eevee, etc.
std::string candy_name(const std::string &form);

// calculate the damage inflicted by p with attack buff abuff on o with defense
// buff dbuff using a, with no shield in play.
unsigned calc_damage(const stats &p, const stats &o, const attack *a,
                     int abuff, int dbuff);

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
  bool (*usable_pred)(const species &); // bool on cp measurement
  std::vector<pgo_types_e> intypes;  // if empty, interpreted as all types
  std::vector<pgo_types_e> outtypes;
  std::vector<std::string> informs;
  std::vector<std::string> outforms;
  std::vector<species::species_cat> outcats; // most will have CAT_MEGA set
};

extern const std::vector<cup> cups;

// want: types to include (in)
// exclude: types to exclude, has priority over want (in)
// outcats: excluded categories, has priority over want (CAT_MEGA is often set) (in)
// informs: forms to include, has priority over outcats+exclude (in)
// outforms: forms to exclude, has highest priority (in)
// usable_predicate: arbitrary filter, has priority over want (in)
// pop: resulting collection of forms (out)
using tarray = std::array<bool, TYPECOUNT>;
void generate_population(const tarray &want, const tarray &exclude,
                         const std::vector<const species *> &informs,
                         const std::vector<const species *> &outforms,
                         const std::vector<species::species_cat> &outcats,
                         bool (*usable_predicate)(const species &),
                         std::vector<species> &pop);

int generate_population(const cup &c, std::vector<species> &pop);

// determine the number of fast attacks *a* necessary to fire off *ca* or knock
// out the opponent starting with specified energy and hp.
unsigned fast_attacks_req_3x3(int energy, const attack *a, const attack *ca,
                              unsigned hp, unsigned fdam);

#endif
