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
  std::vector<pgo_types_e> intypes;
  std::vector<pgo_types_e> outtypes;
  std::vector<std::string> informs;
  std::vector<std::string> outforms;
  std::vector<species::species_cat> outcats;
};

const std::vector<cup> cups{
  { "ogl", "Open Great League",
    GLCPCAP, {}, {}, {}, {}, { species::CAT_MEGA, }, },
  { "oul", "Open Ultra League",
    ULCPCAP, {}, {}, {}, {}, { species::CAT_MEGA, }, },
  { "oml", "Open Master League",
    0, {}, {}, {}, {}, { species::CAT_MEGA, }, },
  { "megagl", "Mega Great League",
    GLCPCAP, {}, {}, {}, {}, {}, },
  { "megaul", "Mega Ultra League",
    ULCPCAP, {}, {}, {}, {}, {}, },
  { "megaml", "Mega Master League",
    0, {}, {}, {}, {}, {}, },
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
  exit(EXIT_FAILURE);
}

int write_format(const cup &c){
  // FIXME
  return 0;
}

// for a given cup, list participants, cover sets, and determine the meta
int main(int argc, const char **argv){
  if(argc != 2){
    usage(argv[0]);
  }
  for(const auto &c : cups){
    if(strcasecmp(argv[1], c.name) == 0){
      return write_format(c);
    }
  }
  std::cerr << "unknown format: " << argv[1] << std::endl;
  usage(argv[0]);
}
