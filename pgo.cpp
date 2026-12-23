#include "pgotypes.h"
#include <cstdint>

// each row is an attacking Type
const int trelations[TYPECOUNT][TYPECOUNT] = {
  // bug     dragon  fairy   fire    ghost   ground  normal  psychic steel
  //   dark      elec    fight   fly     grass   ice     poison  rock    water
  {  0,  1,  0,  0, -1, -1, -1, -1, -1,  1,  0,  0,  0, -1,  1,  0, -1,  0 }, // bug
  {  0, -1,  0,  0, -1, -1,  0,  0,  1,  0,  0,  0,  0,  0,  1,  0,  0,  0 }, // dark
  {  0,  0,  1,  0, -2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, -1,  0 }, // dragon
  {  0,  0, -1, -1,  0,  0,  0,  1,  0, -1, -2,  0,  0,  0,  0,  0,  0,  1 }, // electric
  {  0,  1,  1,  0,  0,  1, -1,  0,  0,  0,  0,  0,  0, -1,  0,  0, -1,  0 }, // fairy
  { -1,  1,  0,  0, -1,  0,  0, -1, -2,  0,  0,  1,  1, -1, -1,  1,  1,  0 }, // fighting
  {  1,  0, -1,  0,  0,  0, -1,  0,  0,  1,  0,  1,  0,  0,  0, -1,  1, -1 }, // fire
  {  1,  0,  0, -1,  0,  1,  0,  0,  0,  1,  0,  0,  0,  0,  0, -1, -1,  0 }, // flying
  {  0, -1,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0, -2,  0,  1,  0,  0,  0 }, // ghost
  { -1,  0, -1,  0,  0,  0, -1, -1,  0, -1,  1,  0,  0, -1,  0,  1, -1,  1 }, // grass
  { -1,  0,  0,  1,  0,  0,  1, -2,  0, -1,  0,  0,  0,  1,  0,  1,  1,  0 }, // ground
  {  0,  0,  1,  0,  0,  0, -1,  1,  0,  1,  1, -1,  0,  0,  0,  0, -1, -1 }, // ice
  {  0,  0,  0,  0,  0,  0,  0,  0, -2,  0,  0,  0,  0,  0,  0, -1, -1,  0 }, // normal
  {  0,  0,  0,  0,  1,  0,  0,  0, -1,  1, -1,  0,  0, -1,  0, -1, -2,  0 }, // poison
  {  0, -2,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  1, -1,  0, -1,  0 }, // psychic
  {  1,  0,  0,  0,  0, -1,  1,  1,  0,  0, -1,  1,  0,  0,  0,  0, -1,  0 }, // rock
  {  0,  0,  0, -1,  1,  0, -1,  0,  0,  0,  0,  1,  0,  0,  0,  1, -1, -1 }, // steel
  {  0,  0, -1,  0,  0,  0,  1,  0,  0, -1,  1,  0,  0,  0,  0,  1,  0, -1 }  // water
};

// look up the type relation of atype upon ttype
int type_relation(pgo_types_e atype, pgo_types_e ttype){
  if(atype >= TYPECOUNT){
    throw std::invalid_argument("bad atype");
  }
  if(ttype >= TYPECOUNT){
    throw std::invalid_argument("bad ttype");
  }
  return trelations[atype][ttype];
}

static const uint64_t LEVELREQS[MAXLEVEL] = {
  // 0 2.5 3 3.5 4 5 6 7 8 9
  0, 2500, 5500, 9000, 13000, 18000, 24000, 31000, 39000, 48000,
  58000, 70000, 84000, 100000, 118000, 139000, 163500, 191500, 223000, 258000,
  // 0.096 0.109 0.122 0.135 0.158
  300000, 349000, 405000, 468000, 538000, 621000, 717000, 826000, 948000, 1083000,
  // 0.181 0.204 0.227 0.25 0.29 0.33 0.37 0.41 0.45 0.52
  1241000, 1422000, 1626000, 1853000, 2103000, 2393000, 2723000, 3093000, 3503000, 3953000,
  // 0.59 0.66 0.73 0.8 0.9 1 1.1 1.2 1.3
  4473000, 5063000, 5723000, 6453000, 7253000, 8153000, 9153000, 10253000, 11453000, 12753000,
  // 1.44 1.58 1.72 1.86 2 2.2 2.4 2.6 2.8 3M
  14193000, 15773000, 17493000, 19353000, 21353000, 23553000, 25953000, 28553000, 31353000, 34353000,
  // 3.35 3.7 4.05 4.4 4.75 5.25 5.75 6.25 6.75 7.25M
  37703000, 41403000, 45453000, 49853000, 54603000, 59853000, 65603000, 71853000, 78603000, 85853000,
  // 8M 8.75M 9.5M 10.25M 11M 12M 13M 14M 15M 16M
  93853000, 102603000, 112103000, 122353000, 133353000, 145353000, 158353000, 172353000, 187353000, 203353000,
};

// return the amount of xp needed to reach level l from the previous level.
// 1 <= l <= MAXLEVEL
uint64_t pgo_xp_for_level(int l){
  if(l <= 0 || l > MAXLEVEL){
    throw std::domain_error("invalid level");
  }
  return LEVELREQS[l - 1];
}

// dynamax Max Attack names. dynamax attack type is matched to fast attack type
// (Hidden Power always becomes normal, aka Max Strike). max attacks are 250,
// 300, 350, 450 damage (level 4 achieved via dynamax cannon adventure effect).
const char* max_attack_name(pgo_types_e t){
  static const char* MaxAttackNames[TYPECOUNT] = {
    "Max Flutterby",
    "Max Darkness",
    "Max Wyrmwind",
    "Max Lightning",
    "Max Starfall",
    "Max Knuckle",
    "Max Flare",
    "Max Airstream",
    "Max Phantasm",
    "Max Overgrowth",
    "Max Quake",
    "Max Hailstorm",
    "Max Strike",
    "Max Ooze",
    "Max Mindstorm",
    "Max Rockfall",
    "Max Steelspike",
    "Max Geyser"
  };
  if(t < TYPESTART || t >= TYPECOUNT){
    throw std::exception();
  }
  return MaxAttackNames[t];
}

const char* tname_capitalized(pgo_types_e t){
  static const char* TNames[TYPECOUNT] = {
    "Bug",
    "Dark",
    "Dragon",
    "Electric",
    "Fairy",
    "Fighting",
    "Fire",
    "Flying",
    "Ghost",
    "Grass",
    "Ground",
    "Ice",
    "Normal",
    "Poison",
    "Psychic",
    "Rock",
    "Steel",
    "Water"
  };
  if(t < TYPESTART || t >= TYPECOUNT){
    throw std::exception();
  }
  return TNames[t];
}

/*
float nextcpm(float cpm, float step){
  return sqrt(pow(cpm, 2) + step);
}

// halflevel: positive integer (usually less than 100) equal to L * 2 - 1
float cpm(int halflevel){
  float step;
  if(halflevel >= 79){ // Levels 40 and above are computed directly
    return 0.0025 * (halflevel - 79) + 0.7903;
  }else if(halflevel >= 59){ // Levels 30..39.5
    step = 0.00445946079;
  }else if(halflevel >= 39){ // Levels 20..29.5
    step = 0.008924905903;
    // FIXME errors start here
  }else if(halflevel >= 19){ // Levels 10..19.5
    step = 0.008919025675;
  }else if(halflevel > 1){ //mLevels 1.5..9.5
    step = 0.009426125469;
  }else{
    return 0.094; // Level 1 (or invalid low value)
  }
  return nextcpm(cpm(halflevel - 1), step);
}
*/

// maybe use values from https://github.com/mathiasbynens/pogocpm2level/blob/master/pogocpm2level/cpm2level.py ?
double cpm(int halflevel){
  // many of these *cannot be stored accurately* as a 32-bit value!
  // (they're all fine in a 64-bit one, though)
  static const double cpms[] = {
    0.094, 0.1351374318, 0.166398, 0.192650919, 0.215732, 0.2365726613, // 1
    0.25572, 0.2735303812, 0.29025, 0.3060573775, 0.321088,
    0.3354450362, 0.349213, 0.3624577511, 0.375236, 0.387592416, 0.399567,
    0.4111935514, 0.4225,
    0.4329264091, 0.443108, 0.4530599591, 0.462798, // 10
    0.472336093, 0.481685, 0.4908558003, 0.499858, 0.508701765, 0.517394,
    0.5259425113, 0.534354, 0.5426357375, 0.550793, 0.5588305862, 0.566755,
    0.5745691333, 0.582279, 0.5898879072, 0.5974,
    0.6048236651, 0.612157, // 20
    0.6194041216, 0.626567, 0.6336491432, 0.640653, 0.6475809666,
    0.654436, 0.6612192524, 0.667934, 0.6745818959, 0.681165, 0.6876849038,
    0.694144, 0.70054287, 0.706884, 0.7131691091, 0.719399, 0.7255756136, 0.7317,
    0.7347410093, 0.737769, 0.7407855938, 0.743789, 0.7467812109, // 30
    0.749761, 0.7527290867, 0.755686, 0.7586303683, 0.761564,
    0.7644860647, 0.767397, 0.7702972656, 0.773187, 0.7760649616,
    0.778933, 0.7817900548, 0.784637, 0.7874736075,
    0.7903, 0.792803968, // 40--40.5
    0.79530001, 0.797800015, 0.8003, 0.802799995, // 41--42.5
    0.8053, 0.8078, 0.8103, 0.8128, // 43--44.5
    0.8153, 0.8178, 0.8203, 0.8228, // 45--46.5
    0.8253, 0.8278, 0.8303, 0.8328, // 47--48.5
    0.8353, 0.8378, // 49--49.5
    0.8403, 0.8428, // 50--50.5
    0.8453, // 51
    0.8478, // 51.5
    0.8503, // 52
  };
  if(halflevel <= 0
      || static_cast<unsigned>(halflevel) > sizeof(cpms) / sizeof(*cpms)
      || static_cast<unsigned>(halflevel) > MAX_HALFLEVEL){
    throw std::invalid_argument("invalid halflevel");
  }
  return cpms[halflevel - 1];
}

const std::vector<const attack *> attackslist::global_attacks = {
  &ATK_Return,
  &ATK_Frustration,
};

const attack *attackslist::next(void){
  if(sit == species_end()){
    if(fit == global_attacks.end()){
      return nullptr;
    }
    return *(fit++);
  }
  const attack *ret;
  do{
    ret = nullptr;
    if(ait == sit->attacks.end()){
      while(mit != sit->mforms.end()){
        ret = mit->plusatk;
        ++mit;
        if(ret){
          break;
        }
      }
      if(mit == sit->mforms.end()){
        if(++sit != species_end()){
          ait = sit->attacks.begin();
          mit = sit->mforms.begin();
          if(!ret){
            ret = *(ait++);
          }
        }else{
          return *(fit++);
        }
      }
    }else{
      ret = *(ait++);
    }
  }while(ret && !seen.insert(ret).second);
  return ret;
}

const attack *lookup_attack(const std::string &s){
  attackslist alist;
  const attack *a;
  while( (a = alist.next()) ){
    if(std::ranges::equal(a->name, s, {},
        [](const auto& c){ return tolower(c); },
        [](const auto& c){ return tolower(c); })){
      return a;
    }
  }
  return nullptr;
}

const char *species::categorystr(species::species_cat c){
  switch(c){
    case CAT_NORMAL: return "";
    case CAT_MYTHICAL: return "Mythical";
    case CAT_LEGENDARY: return "Legendary";
    case CAT_FUSION: return "Fusion";
    case CAT_CROWNED: return "Crowned";
    case CAT_MEGA: return "Mega Evolution";
    case CAT_ULTRABEAST: return "Ultra Beast";
    case CAT_BABY: return "Baby";
    case CAT_PARADOX: return "Paradox";
    case CAT_FPARTNER: return "First Partner";
    default: throw std::exception();
  }
}

const char *species::evolitemstr(species::evol_item eitem){
  switch(eitem){
    case species::EVOL_NOITEM: return "";
    case species::EVOL_FREEIFTRADED: return "no cost if previously traded"; break;
    case species::EVOL_FEMALE: return "must be female"; break;
    case species::EVOL_MALE: return "must be male"; break;
    case species::EVOL_SUNSTONE: return "Sun stone"; break;
    case species::EVOL_KINGSROCK: return "King's rock"; break;
    case species::EVOL_METALCOAT: return "Metal coat"; break;
    case species::EVOL_DRAGONSCALE: return "Dragon's scale"; break;
    case species::EVOL_UPGRADE: return "Upgrade"; break;
    case species::EVOL_SINNOHSTONE: return "Sinnoh stone"; break;
    case species::EVOL_SINNOHSTONEMALE: return "Sinnoh stone, must be male"; break;
    case species::EVOL_SINNOHSTONEFEMALE: return "Sinnoh stone, must be female"; break;
    case species::EVOL_UNOVASTONE: return "Unova stone"; break;
    case species::EVOL_TARTAPPLE: return "20 Tart apples"; break;
    case species::EVOL_SWEETAPPLE: return "20 Sweet apples"; break;
    case species::EVOL_SYRUPYAPPLE: return "20 Syrupy apples"; break;
    case species::EVOL_GIMMICOINS: return "999 Gimmicoins"; break;
    case species::EVOL_ZYGARDECELL50: return "50 Zygarde cells"; break;
    case species::EVOL_ZYGARDECELL200: return "200 Zygarde cells"; break;
    case species::EVOL_BUDDYHEARTS10NIGHT: return "earn 10 Buddy hearts and evolve at night"; break;
    case species::EVOL_BUDDYHEARTS20: return "earn 20 Buddy hearts"; break;
    case species::EVOL_BUDDYHEARTS70: return "earn 70 Buddy hearts"; break;
    case species::EVOL_TREATS25: return "feed 25 treats"; break;
    case species::EVOL_RAIDDARKSTEEL15: return "defeat 15 Dark or Steel raid bosses"; break;
    case species::EVOL_RAIDMAXWATER30: return "defeat 30 Water raid bosses or Max Battles"; break;
    case species::EVOL_RAIDMAXDARK30: return "defeat 30 Dark raid bosses or Max Battles"; break;
    case species::EVOL_DEFEATPSYCHICGHOST30: return "defeat 30 Psychic or Ghost Pokémon"; break;
    case species::EVOL_DEFEATPSYCHIC30: return "defeat 30 Psychic Pokémon"; break;
    case species::EVOL_DEFEATGHOST30: return "defeat 30 Ghost Pokémon"; break;
    case species::EVOL_STARDUST2K: return "2k Stardust"; break;
    case species::EVOL_STARDUST10K: return "10k Stardust"; break;
    case species::EVOL_CAPTUREDRAGON7: return "capture 7 Dragon Pokémon"; break;
    case species::EVOL_CAPTUREDRAGON20: return "capture 20 Dragon Pokémon"; break;
    case species::EVOL_CAPTUREPOISON30: return "capture 30 Poison Pokémon"; break;
    case species::EVOL_CAPTUREPSYCHIC30: return "capture 30 Psychic Pokémon"; break;
    case species::EVOL_CAPTUREDARK32: return "capture 32 Dark Pokémon"; break;
    case species::EVOL_RAID10: return "win 10 raids"; break;
    case species::EVOL_EXCELLENT10: return "10 Excellent throws"; break;
    case species::EVOL_MAGLURE: return "active Magnetic lure"; break;
    case species::EVOL_RAINLURE: return "rain or active Rainy lure"; break;
    case species::EVOL_GLACIALLURE: return "active Glacial lure"; break;
    case species::EVOL_MOSSYLURE: return "active Mossy lure"; break;
    case species::EVOL_ROTATEDEVICE: return "rotate the device"; break;
    case species::EVOL_DAY: return "evolve during the day"; break;
    case species::EVOL_DUSK: return "evolve during dusk"; break;
    case species::EVOL_NIGHT: return "evolve at night"; break;
    case species::EVOL_FULLMOON: return "evolve during a full moon"; break;
    case species::EVOL_INCENSE: return "use (regular) incense"; break;
    case species::EVOL_CROWNSHIELD1000: return "1000 Crown Shield energy, must know Iron Head"; break;
    case species::EVOL_CROWNSWORD1000: return "1000 Crown Sword energy, must known Iron Head"; break;
    case species::EVOL_VOLT1000: return "1000 Volt Fusion energy, 30 Zekrom candy, Zekrom"; break;
    case species::EVOL_BLAZE1000: return "1000 Blaze Fusion energy, 30 Reshiram candy, Reshiram"; break;
    case species::EVOL_SOLAR1000: return "1000 Solar Fusion energy, 30 Cosmog candy, Solgaleo"; break;
    case species::EVOL_LUNAR1000: return "1000 Lunar Fusion energy, 30 Cosmog candy, Lunala"; break;
    case species::EVOL_DRAGONASCENT: return "must know Dragon Ascent"; break;
    default: throw std::exception();
  }
}

std::string unique_attack_mechanics(const std::string &name){
  if(name == ATK_Hidden_Power.name){
    return "For each Pokémon, Hidden Power assumes some type other than Normal or Fairy."
" This type cannot be changed, even with an Elite Fast TM."
" If Hidden Power is relearned, the type will be the same."
" This type does not change upon a trade."
" The type is not indicated to opponents.";
  }else if(name.contains("Multi-Attack")){
    return "Multi-Attack takes on <a href=\"../mon/Silvally.html\">Silvally</a>'s current type."
" As a result, it always benefits from STAB.";
  }else if(name == ATK_Dragon_Ascent.name){
    return "Learning Dragon Ascent requires a Meteorite, which will be consumed."
" Only <a href=\"../mon/Rayquaza.html\">Rayquaza</a> which know Dragon Ascent can evolve into <a href=\"../mon/MegaRayquaza.html\">Mega Rayquaza</a>.";
  }else if(name == ATK_Return.name){
    return "When a Pokémon is purified, it learns Return, replacing whatever charged move is in its first slot."
" Return cannot be relearned if changed using a Charged TM.";
  }else if(name == ATK_Frustration.name){
    return "Shadow Pokémon know Frustration when caught."
" Frustration cannot normally be changed with a Charged TM, though this is allowed during certain events."
" Purifying the Pokémon will replace Frustration with <a href=\"Return.html\">Return</a>."
" Once forgotten, Frustration cannot be relearned.";
  }
  return "";
}

std::string adventure_effect(const std::string &name){
  if(name == ATK_Roar_of_Time.name){
    return "Pause incense, Lucky Egg, and Star Piece timers.";
  }else if(name == ATK_Spacial_Rend.name){
    return "Extend the distance at which wild Pokémon can be encountered.";
  }else if(name == ATK_Ice_Burn.name){
    return "Slow down catch circles and enhance catch rate by 50%.";
  }else if(name == ATK_Freeze_Shock.name){
    return "Immobilize Pokemon in encounters and enhance catch rate by 25%.";
  }else if(name == ATK_Sunsteel_Strike.name){
    return "Spawn and evolve daytime Pokémon.";
  }else if(name == ATK_Moongeist_Beam.name){
    return "Spawn and evolve nighttime Pokémon.";
  }else if(name == ATK_Behemoth_Blade.name){
    return "Enhance base attack by 10% in raids and 5% in Max Battles.";
  }else if(name == ATK_Behemoth_Bash.name){
    return "Enhance base defense by 10% in raids and 5% in Max Battles.";
  }else if(name == ATK_Dynamic_Punch_Plus.name){
    return "Break two shields in Super Mega Raids.";
  }else if(name == ATK_Future_Sight_Plus.name){
    return "Indicate 3🟉+ Pokémon.";
  }else if(name == ATK_Dynamax_Cannon.name){
    return "Boost Max Move levels by one for Dynamax/G-Max Pokémon and Eternatus.";
  }else if(name.contains("Multi-Attack")){
    return "Enhance base attack by 15% when battling the Necrozma family or Ultra Beasts."
" Significantly boosts catch rates for Pokémon sharing Silvally's current type.";
  }
  return "";
}

// is the form banned from all 3x3?
bool pvp_banned_p(const species &s){
  if(s.name == "Shedinja"){
    return true;
  }
  if(s.name == "Ditto"){
    return true;
  }
  return false;
}

// is the form banned from all Nx1?
bool pve_banned_p(const species &s){
  if(!battle_forms(s).empty()){
    return true;
  }
  return false;
}

bool plus_attack_p(const attack &a){
  if(a.name.back() == '+'){
    return true;
  }
  // FIXME check prior character and ensure it's a '+'?
  if(isdigit(a.name.back())){
    return true;
  }
  return false;
}

bool multiple_charged_attacks(const species &s){
  unsigned ccount = 0;
  for(const auto &a : s.attacks){
    if(!charged_attack_p(*a)){
      continue;
    }
    if(++ccount > 1){
      break;
    }
  }
  return ccount > 1;
}

bool bidirectional_evol_p(const species &s){
  if(s.category == species::CAT_FUSION || s.category == species::CAT_CROWNED
      || s.category == species::CAT_MEGA){
    return true;
  }
  if(s.name.contains("Zygarde") || s.name.contains("Shaymin")
      || s.name.contains("Hoopa") || s.name.contains("Keldeo")){
    return true;
  }
  return false;
}

// each type is boosted by some type of weather
pgo_weather_t type_weather_boost(pgo_types_e t){
  switch(t){
    case TYPE_BUG: return WEATHER_RAIN;
    case TYPE_DARK: return WEATHER_FOG;
    case TYPE_DRAGON: return WEATHER_WINDY;
    case TYPE_ELECTRIC: return WEATHER_RAIN;
    case TYPE_FAIRY: return WEATHER_CLOUDY;
    case TYPE_FIGHTING: return WEATHER_CLOUDY;
    case TYPE_FIRE: return WEATHER_CLEAR;
    case TYPE_FLYING: return WEATHER_WINDY;
    case TYPE_GHOST: return WEATHER_FOG;
    case TYPE_GRASS: return WEATHER_CLEAR;
    case TYPE_GROUND: return WEATHER_CLEAR;
    case TYPE_ICE: return WEATHER_SNOW;
    case TYPE_NORMAL: return WEATHER_PARTLY_CLOUDY;
    case TYPE_POISON: return WEATHER_CLOUDY;
    case TYPE_PSYCHIC: return WEATHER_WINDY;
    case TYPE_ROCK: return WEATHER_PARTLY_CLOUDY;
    case TYPE_STEEL: return WEATHER_SNOW;
    case TYPE_WATER: return WEATHER_RAIN;
    case TYPECOUNT:
      break;
  }
  std::cerr << "invalid type " << t << std::endl;
  throw std::exception();
}

const char* WNames[WEATHERCOUNT] = {
  "Clear",
  "Rainy",
  "Partly Cloudy",
  "Cloudy",
  "Windy",
  "Snowy",
  "Fog",
  "Extreme"
};

// secondary names
const char* WSNames[WEATHERCOUNT] = {
  "Clear Night",
  NULL,
  "Partly Cloudy Night",
  NULL,
  NULL,
  NULL,
  NULL,
  NULL
};

const unsigned GMAX_POWER[4] = { 350, 400, 450, 550 };
const unsigned DMAX_POWER[4] = { 250, 300, 350, 450 };

bool trade_assisted_evol_p(const species &s){
  const auto *root = s.base_evolution();
  static const std::vector<std::string> fams = {
    "Abra", "Machop", "Geodude", "Alolan Geodude", "Gastly",
    "Roggenrola", "Timburr", "Karrablast", "Shelmet",
    "Phantump", "Pumpkaboo",
  };
  for(const auto &n : fams){
    if(root->name == n){
      return true;
    }
  }
  return false;
}

// cost in candy to transition to this form
unsigned evolcost(const species &s){
  if(s.ismega_p()){
    return 0;
  }
  // all fusions require 30 candy of their base type plus 30 of the fusion type
  if(s.category == species::CAT_FUSION){
    return 30;
  }
  // all crownings require 30 candy
  if(s.category == species::CAT_CROWNED){
    return 30;
  }
  int order = 0; // our position in family 0..3
  const auto *root = s.previous_evolution();
  while(root){
    ++order;
    const auto *tmp = root->previous_evolution();
    if(tmp){
      root = tmp;
    }else{
      break;
    }
  }
  if(!root){
    root = &s;
  }
  if(order <= 0 || order >= 3){
    return 0;
  }
  if(root->name == "Azurill"){ // special case: 25 for either evolution
    return 25;
  }
  bool babyfamily = root->category == species::CAT_BABY;
  // these families are all 12 and 50.
  const std::vector<std::string> evol12s = {
    "Weedle", "Caterpie", "Pidgey", "Wurmple", "Whismur", "Pidove",
  };
  for(const auto &n : evol12s){
    if(root->name == n){
      if(order == 1){
        return 12;
      }
      return 50; // order == 2
    }
  }
  // these two-stage families are all 400
  const std::vector<std::string> evol400s = {
    "Gyarados", "Wailord", "Altaria", "Volcarona", "Noivern",
    "Bewear", "Golisopod", "Melmetal", "Toxtricity", "Frosmoth",
    "Hydrapple",
  };
  for(const auto &n : evol400s){
    if(s.name == n){
      return 400;
    }
  }
  // these two-stage families are all 100
  const std::vector<std::string> evol100s = {
    "Sneasler", "Glalie", "Froslass", "Milotic",
  };
  for(const auto &n : evol100s){
    if(s.name == n){
      return 100;
    }
  }
  // if we have a trade discount, we are 200 for two-stage families, and 50:200
  // for three stage families, except for exceptions at 25:100. check the
  // exceptions first.
  const std::vector<std::string> evol25trades = {
    "Abra", "Machop", "Geodude", "Alolan Geodude", "Gastly",
  };
  for(const auto &n : evol25trades){
    if(root->name == n){
      if(order == 1){
        return 25;
      }
      return 100; // order == 2
    }
  }
  // maxorder will not account for temporary evolutions (i.e. megas)
  int maxorder = order;
  std::vector<const species *> evols;
  if(get_persistent_evolutions(s, evols)){
    ++maxorder;
    // we only need check one level, and it can only count once
    for(const auto &e : evols){
      std::vector<const species *> store; // don't invalidate evols
      if(get_persistent_evolutions(*e, store)){
        ++maxorder;
        break;
      }
    }
  }
  // now apply the general rule for trade assisted families.
  if(trade_assisted_evol_p(*root)){
    if(order == 1 && maxorder == 2){
      return 50;
    }
    return 200; // either second of two-stage or third of three-stage
  }
  // otherwise, if we are a two-stage family, the cost is 50, and if we are
  // a three-stage family, the costs are 25:100, unless we are a baby-rooted
  // family, in which case they're 25:50.
  if(order == 2){
    // exceptions to the baby family rule (going back up to 100) include roserade
    if(babyfamily && root->name != "Budew"){
      return 50;
    }
    return 100;
  }
  // otherwise, order must be 1
  if(maxorder == 1){ // two-stage family
    // tyrogue, smoochum, and wynaut are exceptions to the babyfamily rule,
    // and cost 25 rather than 50
    if(root->name == "Tyrogue" || root->name == "Smoochum" || root->name == "Wynaut"){
      return 25;
    }
    return 50;
  }
  // otherwise, three-stage family
  return 25;
}

int purification_cost(const species &s){
  switch(s.a2cost){
    case 10: return 1;
    case 50: return 3;
    case 75 : return 5;
    case 100: return 20;
    default: break;
  }
  std::cerr << "bad a2cost " << s.a2cost << " for " << s.name << std::endl;
  throw std::exception();
}

void generate_ivs_maxlevel(const species &s, int cpceil, int cpfloor, stats *svec, bool shadow){
  unsigned idx = 0;
  for(unsigned iva = 0 ; iva <= MAXIVELEM ; ++iva){
    for(unsigned ivd = 0 ; ivd <= MAXIVELEM ; ++ivd){
      for(unsigned ivs = 0 ; ivs <= MAXIVELEM ; ++ivs){
        auto &st = svec[idx++];
        if(iva >= s.category_min_iv() && ivd >= s.category_min_iv() && ivs >= s.category_min_iv()){
          const unsigned moda = s.atk + iva;
          const unsigned modd = s.def + ivd;
          const unsigned mods = s.sta + ivs;
          auto hlevel = maxlevel_cp_bounded(s, moda, modd, mods, cpceil, cpfloor, &st.cp);
          if(hlevel){
            st.init(&s, hlevel, iva, ivd, ivs, shadow);
          }
        }
      }
    }
  }
}

stats *order_ivs(const species &s, int cpceil, int cpfloor,
                 int(*cmpfxn)(const void*, const void*),
                 unsigned *vcount, bool doshadows){
  *vcount = IVLEVVEC;
  if(doshadows && s.shadow){
    *vcount *= 2;
  }
  stats *svec = new stats[*vcount];
  generate_ivs_maxlevel(s, cpceil, cpfloor, svec, false);
  if(doshadows && s.shadow){
    generate_ivs_maxlevel(s, cpceil, cpfloor, svec + IVLEVVEC, true);
  }
  qsort(svec, *vcount, sizeof(*svec), cmpfxn);
  return svec;
}

// lives outside lookup_gmax_attack() so it can be unit tested.
static gmaxattack GMaxAttacks[] = {
  { "Venusaur", "G-Max Vine Lash", TYPE_GRASS, true, },
  { "Charizard", "G-Max Wildfire", TYPE_FIRE, true, },
  { "Blastoise", "G-Max Cannonade", TYPE_WATER, true, },
  { "Butterfree", "G-Max Befuddle", TYPE_BUG, true, },
  { "Pikachu", "G-Max Volt Crash", TYPE_ELECTRIC, true, },
  { "Meowth", "G-Max Gold Rush", TYPE_NORMAL, true, },
  { "Machamp", "G-Max Chi Strike", TYPE_FIGHTING, true, },
  { "Gengar", "G-Max Terror", TYPE_GHOST, true, },
  { "Kingler", "G-Max Foam Burst", TYPE_WATER, true, },
  { "Lapras", "G-Max Resonance", TYPE_ICE, true, },
  { "Snorlax", "G-Max Replenish", TYPE_NORMAL, true, },
  { "Garbodor", "G-Max Malodor", TYPE_POISON, true, },
  { "Rillaboom", "G-Max Drum Solo", TYPE_GRASS, true, },
  { "Cinderace", "G-Max Fireball", TYPE_FIRE, true, },
  { "Inteleon", "G-Max Hydrosnipe", TYPE_WATER, true, },
  { "Toxtricity", "G-Max Stun Shock", TYPE_ELECTRIC, true, },
  { "Duraludon", "G-Max Depletion", TYPE_DRAGON, true, },
  { "Grimmsnarl", "G-Max Snooze", TYPE_DARK, true, },
  //{ "Sandaconda", "G-Max Sandblast", TYPE_GROUND, false, },
  //{ "Appletun", "G-Max Sweetness", TYPE_GRASS, false, },
  //{ "Flapple", "G-Max Tartness", TYPE_GRASS, false, },
  //{ "Coalossal", "G-Max Volcality", TYPE_ROCK, false, },
  //{ "Drednaw", "G-Max Stonesurge", TYPE_WATER, false, },
  //{ "Orbeetle", "G-Max Gravitas", TYPE_PSYCHIC, false, },
  //{ "Corviknight", "G-Max Wind Rage", TYPE_FLYING, false, },
  //{ "Melmetal", "G-Max Meltdown", TYPE_STEEL, false, },
  //{ "Centiskorch", "G-Max Centiferno", TYPE_FIRE, false, },
  //{ "Hatterene", "G-Max Smite", TYPE_FAIRY, false, },
  //{ "Alcremie", "G-Max Finale", TYPE_FAIRY, false, },
  //{ "Copperajah", "G-Max Steelsurge", TYPE_STEEL, false, },
  //{ "Urshifu Single Strike", "G-Max One Blow", TYPE_DARK, false, },
  //{ "Urshifu Rapid Strike", "G-Max Rapid Flow", TYPE_WATER, false, },
  { "", "", TYPECOUNT, false, },
};

// each gmax attack is associated with a single species, which can use only
// that attack. unit tests verify that the species are valid.
gmaxattack *lookup_gmax_attack(const species &s){
  for(auto gatk = GMaxAttacks ; gatk->sname.length() ; ++gatk){
    if(s.name == gatk->sname){
      return gatk;
    }
  }
  return nullptr;
}

gmaxattack *gmaxattacks_begin(){
  return &GMaxAttacks[0];
}

gmaxattack *gmaxattacks_end(){
  return &GMaxAttacks[sizeof(GMaxAttacks) / sizeof(*GMaxAttacks) - 1];
}

// these numbers are dubious. five-star max battles for sure vary on MHP.
// oh well!
unsigned max_battle_mhp(const species &s){
  switch(s.dmax){
    case 1: return 1700;
    case 2: return 5000;
    case 3: return 10000;
    case 4: /* ? */
    case 5: return MAXBATTLE_TIER5_MHP;
    case 6: return 75000;
    default:
            break;
  }
  if(s.name.contains("Crowned") || s.name == "Eternatus"){
    return 60000;
  }
  throw std::invalid_argument("bad tier");
}

float calc_dra(pgo_types_e t1, pgo_types_e t2){
  std::vector<pgo_types_e> tras[6];   // attack types with typing relation [ -3 .. 2 ]
  for(pgo_types_e at = TYPESTART ; at < TYPECOUNT ; ++at){
    int tr = typing_relation(at, t1, t2);
    tras[tr + 3].push_back(at);
  }
  float dra = 0;
  for(int i = -3 ; i < 3 ; ++i){
    dra += tras[i + 3].size() * type_effectiveness_mult(i);
  }
  dra /= static_cast<int>(TYPECOUNT);
  return dra;
}

const std::vector<std::string> &battle_forms(const species &s){
  static constexpr std::vector<std::string> empty_forms{};
  static const std::vector<std::string> cramorant_forms{ "Cramorant Gulping", "Cramorant Gorging" };
  static const std::vector<std::string> aegislash_forms{ "Aegislash Sword" };
  static const std::vector<std::string> morpeko_forms{ "Morpeko Hangry" };
  static const std::vector<std::string> mimikyu_forms{ "Mimikyu Busted" };
  static const std::vector<std::string> minior_forms{
    "Minior Core Green",
    "Minior Core Yellow",
    "Minior Core Orange",
    "Minior Core Red",
    "Minior Core Blue",
    "Minior Core Indigo",
    "Minior Core Violet",
  };

  if(s.name == "Cramorant"){
    return cramorant_forms;
  }else if(s.name == "Aegislash"){
    return aegislash_forms;
  }else if(s.name == "Morpeko"){
    return morpeko_forms;
  }else if(s.name == "Minior"){
    return minior_forms;
  }else if(s.name == "Mimikyu"){
    return mimikyu_forms;
  }
  return empty_forms;
}

unsigned species::category_min_level(void) const {
  switch(category){
    case CAT_MYTHICAL:
      if(name == "Meltan" || name == "Melmetal"){
        return 1;
      }
      // otherwise, fall through
    case CAT_LEGENDARY:
    case CAT_FUSION:
    case CAT_CROWNED:
    case CAT_ULTRABEAST:
      // if the shadow form is available, it could have been obtained from
      // Giovanni at level 8
      if(shadow){
        return 15;
      }
      return 29; // level 15
    case CAT_MEGA:{
      auto s = lookup_species(from);
      return s->category_min_level();
    }
    default:
      return 1;
  }
}

// basically there's a minimum of 10 on mythicals (except those you can raid)
// and those few legendaries you cannot trade--anything caught from Special
// Research only.
unsigned species::category_min_iv(void) const {
  switch(category){
    case CAT_MYTHICAL:
      if(name.contains("Meltan") || name.contains("Melmetal")){
        return 0;
      }
      if(name.contains("Genesect")){
        return 0;
      }
      if(name.contains("Deoxys")){
        return 0;
      }
      return 10;
    case CAT_LEGENDARY:
      if(name.contains("Eternatus")){
        return 10;
      }
      if(name.contains("Zygarde")){
        return 10;
      }
      return 0;
    default:
      return 0;
  }
}

unsigned maxlevel_cp_bounded(const species &s, unsigned atk, unsigned def, unsigned sta,
                             int cpceil, int cpfloor, int *cp){
  unsigned lastgood = 0;
  *cp = 0;
  for(unsigned hl = s.category_min_level() ; hl <= MAX_HALFLEVEL_BASIC ; ++hl){
    int tmpc = calccp(atk, def, sta, hl);
    if((tmpc <= cpceil || cpceil <= 0) && (tmpc >= cpfloor)){
      lastgood = hl;
      *cp = tmpc;
    }else if(tmpc > cpceil && cpceil > 0){
      break;
    }
  }
  return lastgood;
}

bool usable_in_league(const species &s, int min, int max){
  for(auto iva = s.category_min_iv() ; iva <= MAXIVELEM ; ++iva){
    for(auto ivd = s.category_min_iv() ; ivd <= MAXIVELEM ; ++ivd){
      for(auto ivs = s.category_min_iv() ; ivs <= MAXIVELEM ; ++ivs){
        int cp;
        auto hl = maxlevel_cp_bounded(s, s.atk + iva, s.def + ivd, s.sta + ivs, max, min, &cp);
        if(hl){
          return true;
        }
      }
    }
  }
  return false;
}

void get_family(const species &s, std::vector<const species*> &vec,
                std::forward_list<species> &store){
  vec.push_back(&s);
  for(auto t = species_begin() ; t != species_end() ; ++t){
    if(t->from == s.name){
      get_family(*t, vec, store);
    }
  }
  for(const auto &m : s.mforms){
    store.emplace_front(&s, m);
    get_family(store.front(), vec, store);
  }
}

void push_back_once(std::vector<const species *> &vec, const species *pb){
  for(const auto v : vec){
    if(v->name == pb->name){
      return;
    }
  }
  if(pb->base_evolution()->name != pb->name){
    return;
  }
  vec.push_back(pb);
}

// get siblings of any member of our family
void get_siblings(const species &s, std::vector<const species *> &sibs){
  for(auto c = species_begin() ; c != species_end() ; ++c){
    if(c->base_evolution() == s.base_evolution()){
      continue; // on our evolutionary line, ignore (including us)
    }
    if(candy_name(c->name) == candy_name(s.name)){
      const auto *base = c->base_evolution();
      push_back_once(sibs, base);
    }
  }
}

// returns true if s ought be in the population according to the
// rules of generate_population()
bool check_pop_for_form(const tarray &want, const tarray &exclude,
                        const std::vector<const species *> &informs,
                        const std::vector<const species *> &outforms,
                        bool (*usable_predicate)(const species &),
                        const species &s){
  if(pvp_banned_p(s)){
    return false;
  }
  // first check outforms
  for(const auto out : outforms){
    if(s.name == out->name){
      return false;
    }
  }
  // check informs
  for(const auto in : informs){
    if(s.name == in->name){
      return true;
    }
  }
  if(usable_predicate && !usable_predicate(s)){
    return false;
  }
  // check exclude against both of s's types
  if(exclude[s.t1] || (s.t2 != TYPECOUNT && exclude[s.t2])){
    return false;
  }
  // check want against both of s's types
  if(want[s.t1] || (s.t2 != TYPECOUNT && want[s.t2])){
    return true;
  }
  return false;
}

void generate_population(const tarray &want, const tarray &exclude,
                         const std::vector<const species *> &informs,
                         const std::vector<const species *> &outforms,
                         const std::vector<species::species_cat> &outcats,
                         bool (*usable_predicate)(const species &),
                         std::vector<species> &pop){
  auto mfind = std::find(outcats.begin(), outcats.end(), species::CAT_MEGA);
  bool megas = mfind == outcats.end();
  for(auto s = species_begin() ; s != species_end() ; ++s){
    if(std::find(outcats.begin(), outcats.end(), s->category) == outcats.end()){
      if(check_pop_for_form(want, exclude, informs, outforms, usable_predicate, *s)){
        pop.emplace_back(*s);
      }
    }
    if(megas){
      for(const auto &m : s->mforms){
        species smeg{&*s, m};
        if(check_pop_for_form(want, exclude, informs, outforms, usable_predicate, smeg)){
          pop.emplace_back(smeg);
        }
      }
    }
  }
}

void generate_targtypes(speciesit begin, speciesit end, std::vector<std::pair<pgo_types_e, pgo_types_e>> &typepop){
  for(auto s = begin ; s != end ; ++s){
    bool found = false;
    for(const auto &p : typepop){
      if((s->t1 == p.first && s->t2 == p.second) || (s->t1 == p.second && s->t2 == p.first)){
        found = true;
        break;
      }
    }
    if(!found){
      typepop.emplace_back(s->t1, s->t2);
    }
  }
}

void stats::emit_config(std::ostream &fp) const {
  fp << ia << '-' << id << '-' << is << 'x';
  emit_halflevel_as_level(fp, hlevel);
}

// split t up into distinct typing populations
void split_tset(std::vector<typeset> &tsets, const typeset &t,
                speciesit begin, speciesit end,
                const std::vector<typing> &typings){
  std::set<std::pair<pgo_types_e, pgo_types_e>> pops;
  for(const auto *s : t.learnpop){
    std::pair<pgo_types_e, pgo_types_e> p0{s->t1, s->t2};
    std::pair<pgo_types_e, pgo_types_e> p1{s->t2, s->t1};
    if(pops.find(p0) == pops.end() && pops.find(p1) == pops.end()){
      pops.emplace(s->t1, s->t2);
      tsets.emplace_back(t.t0, t.t1, t.plustype, s->t1, s->t2, begin, end, typings);
    }
  }
  for(const auto m : t.learnpopm){
    std::pair<pgo_types_e, pgo_types_e> p0{m->t1, m->t2};
    std::pair<pgo_types_e, pgo_types_e> p1{m->t2, m->t1};
    if(pops.find(p0) == pops.end() && pops.find(p1) == pops.end()){
      pops.emplace(m->t1, m->t2);
      tsets.emplace_back(t.t0, t.t1, t.plustype, m->t1, m->t2, begin, end, typings);
    }
  }
}

void build_pop_typesets(speciesit begin, speciesit end, std::vector<typeset> &tsets,
                        const std::vector<typing> &typings){
  // first, build the 171 functionally distinct typings of 1 or 2 types...
  for(pgo_types_e t0 = TYPESTART ; t0 < TYPECOUNT ; ++t0){
    for(pgo_types_e t1 = t0 ; t1 < TYPECOUNT ; ++t1){
      typeset t{t0, t1, TYPECOUNT, TYPECOUNT, TYPECOUNT, begin, end, typings};
      split_tset(tsets, t, begin, end, typings);
      if(t1 != t0){
        for(pgo_types_e plust = TYPESTART ; plust < TYPECOUNT ; ++plust){
          if(plust != t0 && plust != t1){
            typeset mt{t0, t1, plust, TYPECOUNT, TYPECOUNT, begin, end, typings};
            split_tset(tsets, mt, begin, end, typings);
          }
        }
      }
    }
  }
}

float calc_mara(pgo_types_e t0, pgo_types_e t1, pgo_types_e plustype,
                int totals[TEFFECTRANGE], const std::vector<typing> &typings){
  memset(totals, 0, sizeof(*totals) * TEFFECTRANGE);
  for(const auto &t : typings){
    auto e0 = typing_relation(t0, static_cast<pgo_types_e>(t.t1), static_cast<pgo_types_e>(t.t2));
    auto e = e0;
    if(t1 != TYPECOUNT){
      auto e1 = typing_relation(t1, static_cast<pgo_types_e>(t.t1), static_cast<pgo_types_e>(t.t2));
      if(e1 > e){
        e = e1;
      }
    }
    if(plustype != TYPECOUNT){
      int e2 = typing_relation(plustype, static_cast<pgo_types_e>(t.t1), static_cast<pgo_types_e>(t.t2));
      if(e2 > e){
        e = e2;
      }
    }
    ++totals[e + 3];
  }
  float mara = 0;
  for(unsigned i = 0 ; i < TEFFECTRANGE ; ++i){
    mara += type_effectiveness_mult(static_cast<int>(i) - 3) * totals[i];
  }
  mara /= typings.size();
  return mara;
}

void typeset::all_typings(std::vector<typing> &typings, speciesit begin, speciesit end){
  for(pgo_types_e i0 = TYPESTART ; i0 < TYPECOUNT ; ++i0){
    for(pgo_types_e i1 = i0 ; i1 < TYPECOUNT ; ++i1){
      typings.emplace_back(i0, i1, begin, end);
    }
  }
}

float typeset::sARA(const std::vector<typing> &typings) const {
  // to calculate sARA, we keep 2 * TEFFECTRANGE buckets, with the odd buckets
  // tracking a typing effectiveness plus STAB.
  int stots[TEFFECTRANGE * 2]{};
  for(const auto &t : typings){
    pgo_types_e i0 = t.t1;
    pgo_types_e i1 = t.t2;
    auto e0 = 2 * (3 + typing_relation(t0, static_cast<pgo_types_e>(i0), static_cast<pgo_types_e>(i1)));
    if(has_stab_rawest_p(tt0, tt1, t0)){
      ++e0;
    }
    auto e = e0;
    if(t1 != TYPECOUNT){
      auto e1 = 2 * (3 + typing_relation(t1, static_cast<pgo_types_e>(i0), static_cast<pgo_types_e>(i1)));
      if(has_stab_rawest_p(tt0, tt1, t1)){
        ++e1;
      }
      if(e1 > e0){
        e = e1;
      }
    }
    if(plustype != TYPECOUNT){
      auto e2 = 2 * (3 + typing_relation(plustype, static_cast<pgo_types_e>(i0), static_cast<pgo_types_e>(i1)));
      if(has_stab_rawest_p(tt0, tt1, plustype)){
        ++e2;
      }
      if(e2 > e){
        e = e2;
      }
    }
    ++stots[e];
  }
  float wsara = 0;
  for(unsigned i = 0 ; i < TEFFECTRANGE ; ++i){
    wsara += type_effectiveness_mult(static_cast<int>(i) - 3) * stots[i * 2];
    wsara += calc_stab(type_effectiveness_mult(static_cast<int>(i) - 3) * stots[i * 2 + 1]);
  }
  wsara /= typings.size();
  return wsara;
}

void combine_typesets(std::vector<typeset> &tsets){
  bool removed;
  do{
    removed = false;
    auto t = tsets.begin();
    while(tsets.size() > 1 && t != tsets.end()){
      auto tnext = t + 1;
      if(tnext != tsets.end() && *t == *tnext){
        for(const auto s : tnext->learnpop){
          if(std::find(t->learnpop.begin(), t->learnpop.end(), s) == t->learnpop.end()){
            t->learnpop.push_back(s);
          }
        }
        for(const auto &m : tnext->learnpopm){
          if(std::find(t->learnpopm.begin(), t->learnpopm.end(), m) == t->learnpopm.end()){
            t->learnpopm.push_back(m);
          }
        }
        tsets.erase(tnext);
        removed = true;
        break;
      }
      ++t;
    }
  }while(removed);
}

// sort the coversets so that the most common types are to the left and ideally
// in a single column. in particular, any type that shows up in all the coversets
// must be in the same column in all of them.
// out is a set of size equal to tarrays, but vectors of types having size equal
// to the coverset size (i.e. number of occupied elements in the tarrays), sorted.
// at the conclusion, out is populated, and tarrays is reset to all 0s.
void organize_coversets(std::vector<tarray> &tarrays, std::vector<std::vector<pgo_types_e>> &out){
  int counts[TYPECOUNT]{};
  int maxcount = 0; // count of whichever type shows up the most, <= tarrays.size
  pgo_types_e bigtype = TYPECOUNT; // type corresponding to maxcount
  unsigned setsize = 0;
  for(const auto &t : tarrays){
    for(pgo_types_e p = TYPESTART ; p < TYPECOUNT ; ++p){
      if(t[p]){
        ++setsize;
        if(++counts[p] > maxcount){
          maxcount = counts[p];
          bigtype = p;
        }
      }
    }
  }
  if(!setsize){
    std::cerr << "coversets were empty" << std::endl;
    throw std::exception();
  }
  if(setsize % tarrays.size()){
    std::cerr << "coversets varied in size" << std::endl;
    throw std::exception();
  }
  setsize /= tarrays.size();
  out.resize(tarrays.size());
  // bubble each column. first will be bigtype.
  while(bigtype != TYPECOUNT){
//std::cerr << tname_capitalized(bigtype) << " count: " << counts[bigtype] << std::endl;
    for(unsigned i = 0 ; i < tarrays.size() ; ++i){
      if(tarrays[i][bigtype]){
        out[i].push_back(bigtype);
      }
    }
    counts[bigtype] = 0;
    maxcount = 0;
    bigtype = TYPECOUNT;
    for(pgo_types_e p = TYPESTART ; p < TYPECOUNT ; ++p){
      if(counts[p] > maxcount){
        maxcount = counts[p];
        bigtype = p;
      }
    }
  }
}

// level is the filter of effectiveness -- we must be greater
// tocc: TYPECOUNT-sized vector of ints -- our attacking types
//  print tocc iff it covers tvec
// tvec is a v-sized vector of 2-vectors of ints (2v total elements) -- our target typings
//  if the first int is TYPECOUNT, it's not populated (we don't care)
//  we must cover each valid typing at level + 1
int check_coverset(const tarray &tocc, const std::vector<std::pair<pgo_types_e, pgo_types_e>> &tvec,
                   int level, std::vector<tarray> &setvec){
  for(unsigned i = 0 ; i < tvec.size() ; ++i){
    if(tvec[i].first != TYPECOUNT){ // it's populated; ensure we cover
      int covered = 0;
      for(pgo_types_e j = TYPESTART ; j < TYPECOUNT ; ++j){
        if(tocc[j]){ // we have this attacking type; check the typing relation
          int tr = typing_relation(j, tvec[i].first, tvec[i].second);
          if(tr > level){
            covered = 1;
            break;
          }
        }
      }
      if(!covered){
        return 0;
      }
    }
  }
  // we found a coverset, yay
  setvec.emplace_back(tocc);
  return 1;
}

// we are placing n 1s among the last m slots of tocc
int place_n_in_m(int n, int m, const tarray &tocc, const std::vector<std::pair<pgo_types_e, pgo_types_e>> &tvec,
                 int level, std::vector<tarray> &setvec){
  tarray tcopy(tocc);
  // base case m == 1
  if(m == 1){
    if(n){
      tcopy[TYPECOUNT - m] = 1;
    }
    return check_coverset(tcopy, tvec, level, setvec);
  }
  int ret = 0;
  // test with our bit off unless we must place this bit
  if(n < m){
    ret += place_n_in_m(n, m - 1, tcopy, tvec, level, setvec);
  }
  // test with our bit on if we have a bit to place
  if(n){
    tcopy[TYPECOUNT - m] = 1;
    ret += place_n_in_m(n - 1, m - 1, tcopy, tvec, level, setvec);
  }
  return ret;
}

bool compute_coversets(const std::vector<std::pair<pgo_types_e, pgo_types_e>> &tpop, int level,
                       std::vector<std::vector<pgo_types_e>> &out){
  for(int j = 1 ; j <= TYPECOUNT ; ++j){
    // generate the sets of size j or less which cover the specified vector
    tarray tocc{};
    std::vector<tarray> setvec;
    if(place_n_in_m(j, TYPECOUNT, tocc, tpop, level, setvec)){
      organize_coversets(setvec, out);
      return true;
    }
    //std::cerr << "no dual coversets of size " << j << std::endl;
  }
  return false;
}

// optimize on comparable fitness function subject to floor
int update_optset(stats** osets, const species &s, unsigned ia, unsigned id,
                  unsigned is, unsigned hl, double* minfit,
                  bool isshadow, double(*fitfxn)(const stats *)){
  stats **prev = osets;
  stats *cur;
  auto m = calc_fitfxn(fitfxn, s, ia, id, is, hl, isshadow);
  unsigned moda = s.atk + ia;
  unsigned modd = s.def + id;
  auto effa = calc_eff_a(moda, hl, isshadow);
  auto effd = calc_eff_d(modd, hl, isshadow);
  unsigned mods = s.sta + is;
  unsigned mhp = calc_mhp(mods, hl);
  if(m < *minfit || *minfit <= 0){
    *minfit = m;
  }
  while( (cur = *prev) ){
    if(hl < cur->hlevel){
      break; // we're a lower level than any on the list; insert
    }
    if(hl == cur->hlevel){ // need compare
      if(effa == cur->effa && effd == cur->effd && mhp == cur->mhp){
        // we're equal to something on the list; insert here
        break;
      }else if(effa <= cur->effa && effd <= cur->effd && mhp <= cur->mhp){
        // we're strictly less than something on the list; exit
        return 0;
      }else if(effa >= cur->effa && effd >= cur->effd && mhp >= cur->mhp){
        // we're strictly better than something on the list; remove it and continue
        *prev = cur->next;
        delete cur;
      }else{
        // we're not comparable; continue
        prev = &cur->next;
      }
    }else{
      prev = &cur->next;
    }
  }
  cur = new stats(&s, hl, ia, id, is, isshadow);
  cur->next = *prev;
  *prev = cur;
  return 0;
}

stats *find_optimal_set(const species &s, int cpceil, int cpfloor, bool isshadow, double(*fitfxn)(const stats *)){
  stats* optsets = nullptr;
  double minfit = -1;
  for(auto iva = s.category_min_iv() ; iva <= MAXIVELEM ; ++iva){
    for(auto ivd = s.category_min_iv() ; ivd <= MAXIVELEM ; ++ivd){
      for(auto ivs = s.category_min_iv() ; ivs <= MAXIVELEM ; ++ivs){
        int cp;
        unsigned hl = maxlevel_cp_bounded(s, s.atk + iva, s.def + ivd, s.sta + ivs, cpceil, cpfloor, &cp);
        if(hl == 0){
          continue;
        }
        if(update_optset(&optsets, s, iva, ivd, ivs, hl, &minfit, isshadow, fitfxn) < 0){
          return nullptr;
        }
      }
    }
  }
  stats* collectopt = nullptr;
  stats** qopt = &collectopt;
  double maxm = -1;
  // extract the truly optimal sets (small) from the frontier (large)
  while(optsets){
    stats *cur;
    cur = optsets;
    optsets = cur->next;
    auto m = fitfxn(cur);
    if(m > maxm){ // new optimal
      stats* c;
      // clean out existing true optimals
      while( (c = collectopt) ){
        collectopt = c->next;
        delete c;
      }
      collectopt = cur;
      qopt = &cur->next;
      cur->next = nullptr;
      maxm = m;
    }else if(m == maxm){
      *qopt = cur;
      qopt = &cur->next;
      cur->next = nullptr;
    }else{
      delete cur;
    }
  }
  for(stats *ss = collectopt ; ss ; ss = ss->next){
    ss->apercent = (fitfxn(ss) / minfit - 1.0) * 100;
  }
  return collectopt;
}

int generate_optstats(int cpbound, std::vector<species> &pop, std::vector<stats> &sols){
  std::vector<std::string> tocut;
  for(const auto &p : pop){
    auto s = find_optimal_set(p, cpbound, 0, false, calc_pok_sprod);
    if(!s){
      tocut.push_back(p.name);
      continue;
    }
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
    return generate_optstats(cpbound, pop, sols); // find a fixed point
  }
  return 0;
}

bool species::ismega_p() const {
#define MEGASTR "Mega "
  if(!name.compare(0, strlen(MEGASTR), MEGASTR)){
    return true;
  }
#undef MEGASTR
#define PRIMALSTR "Primal "
  if(!name.compare(0, strlen(PRIMALSTR), PRIMALSTR)){
    return true;
  }
#undef PRIMALSTR
  return false;
}

const char *species::regionstr(species::mon_region monregion){
  switch(monregion){
    case REGION_ALL: return nullptr;
    case REGION_EUROPE: return "Europe";
    case REGION_EASTASIA: return "East Asia";
    case REGION_AUSTRALIA: return "Australia";
    case REGION_NORTHAM: return "Eastern Asia";
    case REGION_SOUTHEASTHEMI: return "Eastern hemisphere south of \\textasciitilde\\ang{26}N";
    case REGION_SOUTHHEMI: return "Southern hemisphere";
    case REGION_NORTHHEMI: return "Northern hemisphere";
    case REGION_EASTHEMI: return "Eastern hemisphere";
    case REGION_EASTHEMI26: return "Eastern hemisphere south of 26°";
    case REGION_WESTHEMI: return "Western hemisphere";
    case REGION_TROPICS: return "Tropic of Cancer—Tropic of Capricorn";
    case REGION_EAA: return "Europe, Asia, Australia";
    case REGION_AA: return "Americas, Africa";
    case REGION_SOUTHASIA: return "South Asia";
    case REGION_TROPIUS: return "Africa, the Levant, Malta, southern Spain";
    case REGION_UTC13: return "UTC+13";
    case REGION_NORTHARCTIC: return "North Arctic";
    case REGION_EAPAC: return "East Asia, the Pacific";
    case REGION_EMEAINDIA: return "EMEA, India";
    case REGION_AMERICAS: return "Americas";
    case REGION_AMLAND: return "Americas excluding Caribbean islands";
    case REGION_ISLANDS: return "African, Asian, Pacific, Caribbean islands";
    case REGION_EGYPTGREECE: return "Egypt, Greece";
    case REGION_IBERIAN: return "Iberian peninsula";
    case REGION_FRANCE: return "France";
    case REGION_MEXICO: return "Mexico";
    case REGION_UK: return "United Kingdom";
    case REGION_SEUSA: return "Southeastern United States";
    case REGION_NY: return "New York";
    case REGION_HAWAII: return "Hawaii";
    default: throw std::exception();
  }
}

const species *species::base_evolution() const {
  const auto *root = previous_evolution();
  while(root){
    const auto *tmp = root->previous_evolution();
    if(!tmp){
      return root;
    }
    root = tmp;
  }
  return this;
}

// just find the family root, and then compare that against list of irregular
// forms (CAT_BABY is not generally the candy's namesake, but sometimes is,
// e.g. togepi)
std::string candy_name(const std::string &name){
  if(name.starts_with("G-Max ")){
    return candy_name(name.substr(6));
  }
  const std::vector<std::pair<std::string, std::string>> notbases = {
    { "Pichu", "Pikachu", },
    { "Cleffa", "Clefairy", },
    { "Igglybuff", "Jigglypuff", },
    { "Smoochum", "Jynx", },
    { "Elekid", "Electabuzz", },
    { "Magby", "Magmar", },
    { "Azurill", "Marill", },
    { "Whynaut", "Wobbuffet", },
    { "Budew", "Rosalia", },
    { "Bonsly", "Sudowoodo", },
    { "Mime Jr.", "Mr. Mime", },
    { "Happiny", "Chansey", },
    { "Munchlax", "Snorlax", },
    { "Riolu", "Lucario", },
    { "Mantyke", "Mantine", },
    { "Kleavor", "Scyther", }, // kleavor is technically part of the scyther family
  };
  species smeg;
  const auto *form = lookup_species(name);
  if(!form){
    if(!lookup_mega(name, &smeg)){
      std::cerr << "error looking up " << name << std::endl;
      throw std::exception();
    }
    form = &smeg;
  }
  const auto *s = form->base_evolution();
  const auto nb = std::find_if(notbases.begin(), notbases.end(), [s](const std::pair<std::string, std::string> &p){
        return p.first == s->name;
      });
  if(nb != notbases.end()){
    return nb->second;
  }
  // FIXME can we not do all this algorithmically, eliminating hand listings?
  const std::vector<std::string> prefixes = { // cut something off the front
    "Alolan ", "Hisuian ", "Galarian ",
    "Paldean Combat ", "Paldean Blaze ", "Paldean Aqua ", "Paldean ",
  };
  for(const auto &p : prefixes){
    if(s->name.starts_with(p)){
      // need to recurse to handle e.g. alolan marowak which has a base form
      // of alolan marowak, and gets cut to marowak here--we want cubone
      return candy_name(s->name.substr(p.length()));
    }
  }
  const std::vector<std::string> common_prefixes = { // cut something off the end
    "Genesect ", "Thundurus ", "Tornadus ", "Enamorus ", "Landorus ",
    "Indeedee ", "Zygarde ", "Pumpkaboo ", "Hoopa ", "Oricorio ",
    "Rockruff ", "Wormadam ", "Giratina ", "Dialga ", "Palkia ",
    "Deoxys ", "Burmy ", "Pikachu ",
  };
  for(const auto &p : common_prefixes){
    if(s->name.starts_with(p)){
      return s->name.substr(0, p.length() - 1);
    }
  }
  const std::vector<std::string> common_suffixes = { // cut something off the front, but match the end
    " Pikachu", " Rotom",
  };
  for(const auto &cs : common_suffixes){
    if(s->name.ends_with(cs)){
      return s->name.substr(s->name.length() - (cs.length() - 1));
    }
  }
  return s->name;
}

void lex_pmon_helper(const species *s){
  std::cerr << "attacks available for " << s->name << ":" << std::endl;
  for(const auto *a : s->attacks){
    if(fast_attack_p(*a)){
      std::cout << "f " << a->name << " (" << tnames[a->type] << ")" << std::endl;
    }else{
      std::cout << "c " << a->name << " (" << tnames[a->type] << ")" << std::endl;
    }
  }
}

// lex out iv and level in the form iva-ivd-ivs@l or optCP
int lex_ivlevel(const char* ivl, stats* s, const species &sp, bool shadow){
  int r;
  int cp;
  // allow leading whitespace
  while(isspace(*ivl)){
    ++ivl;
  }
  if((r = sscanf(ivl, "opt%u", &cp)) == 1){
    stats *st = find_optimal_set(sp, cp, 0, shadow, calc_pok_gmean);
    if(!st){
      fprintf(stderr, "couldn't find optimal config for cp %u\n", cp);
      return -1;
    }
    s->ia = st->ia;
    s->id = st->id;
    s->is = st->is;
    s->hlevel = st->hlevel;
  }else if(strcmp(ivl, "max") == 0){
    s->ia = s->id = s->is = MAXIVELEM;
    s->hlevel = MAX_HALFLEVEL_BASIC;
  }else if((r = sscanf(ivl, " %u-%u-%u@", &s->ia, &s->id, &s->is)) == 3){
    ivl = strchr(ivl, '@');
    if(!ivl || !isalnum(*++ivl)){
      fprintf(stderr, "error lexing L from %s\n", ivl);
      return -1;
    }
    if(strcmp(ivl, "gl") == 0){
      s->hlevel = maxlevel_cp_bounded(sp, sp.atk + s->ia, sp.def + s->id, sp.sta + s->is, GLCPCAP, 0, &cp);
    }else if(strcmp(ivl, "ul") == 0){
      s->hlevel = maxlevel_cp_bounded(sp, sp.atk + s->ia, sp.def + s->id, sp.sta + s->is, ULCPCAP, GLCPCAP, &cp);
    }else{
      char *endptr;
      s->hlevel = strtoul(ivl, &endptr, 10);
      while(*endptr){
        if(!isspace(*endptr)){
          fprintf(stderr, "invalid characters after level %s\n", endptr);
          return -1;
        }
        ++endptr;
      }
      if(s->hlevel == 0){
        fprintf(stderr, "%s is not usable with these ivs\n", sp.name.c_str());
        return -1;
      }
    }
  }else{
    fprintf(stderr, "error lexing A-D-S from %s (got %d)\n", ivl, r);
    return -1;
  }
  if(s->ia > MAXIVELEM || s->id > MAXIVELEM || s->is > MAXIVELEM){
    fprintf(stderr, "invalid iv %u-%u-%u\n", s->ia, s->id, s->is);
    return -1;
  }
  if(s->hlevel < 1 || s->hlevel > MAX_HALFLEVEL){
    fprintf(stderr, "invalid hlevel %u\n", s->hlevel);
    return -1;
  }
  return 0;
}

const attack *lex_species_charged_attacks(const species *s, const char *spec, const attack **ca2){
  *ca2 = nullptr;
  const char *sep = strchr(spec, '/');
  if(sep){
    char *fspec = strndup(spec, sep - spec);
    const attack *ca1 = species_charged_attack(s, fspec);
    *ca2 = species_charged_attack(s, sep + 1);
    free(fspec);
    if(*ca2 == nullptr){
      return nullptr;
    }
    return ca1;
  }
  const attack *ca1 = species_charged_attack(s, spec);
  return ca1;
}

// fill in a stats structure given only species, IVs, and level
void fill_stats(stats* s, const species &sp, bool shadow){
  // these are actually a_raw and d_raw, used only for CMP (so can we kill effd?)
  s->s = &sp;
  s->effa = calc_eff_a(sp.atk + s->ia, s->hlevel, false);
  s->effd = calc_eff_d(sp.def + s->id, s->hlevel, false);
  s->mhp = calc_mhp(sp.sta + s->is, s->hlevel);
  s->geommean = calc_gmean(s->effa, s->effd, s->mhp);
  s->average = calc_amean(s->effa, s->effd, s->mhp);
  s->cp = calccp(sp.atk + s->ia, sp.def + s->id, sp.sta + s->is, s->hlevel);
  s->shadow = shadow;
  s->next = nullptr;
}

int lex_pmon(pmon* p, int *argc, char ***argv){
  // even though we know we need 4, so long as we have at least one argument,
  // extract it as the form name so we can provide help for it (attack list)
  if(*argc == 0){
    std::cerr << "expected a player definition" << std::endl;
    return -1;
  }
  const char *spstr = **argv;
  while(isspace(*spstr)){
    ++spstr;
  }
  bool shadow = false;
#define SHADOWSTR "shadow "
  if(!strncasecmp(spstr, SHADOWSTR, strlen(SHADOWSTR))){
    shadow = true;
    spstr += strlen(SHADOWSTR);
  }
  const species *sp;
  if((sp = lookup_species(spstr)) == nullptr){
    std::cerr << "no such species: " << spstr << std::endl;
    return -1;
  }
  if(shadow){
    if(!sp->shadow){ // still allow it, but warn
      std::cerr << "warning: " << spstr << " does not have a shadow form" << std::endl;
    }
  }
  if(*argc < 2){
    std::cerr << "expected 4 arguments, " << *argc << " left" << std::endl;
    lex_pmon_helper(sp);
    return -1;
  }
  if(lex_ivlevel((*argv)[1], &p->s, *sp, shadow)){
    std::cerr << "invalid IV@level in " << (*argv)[1] << std::endl;
    lex_pmon_helper(sp);
    return -1;
  }
  p->fa = species_fast_attack(sp, (*argv)[2]);
  p->ca1 = lex_species_charged_attacks(sp, (*argv)[3], &p->ca2);
  if(!p->fa || !p->ca1){
    std::cerr << "invalid attacks for " << sp->name << ": '" << (*argv)[2] << "' '" << (*argv)[3] << "'" << std::endl;
    lex_pmon_helper(sp);
    return -1;
  }
  fill_stats(&p->s, *sp, shadow);
  (*argv) += 4;
  *argc -= 4;
  return 0;
}

unsigned calc_damage(const stats &p, const stats &o, const attack *a,
                     int abuff, int dbuff){
  float d = p.effa * mapbuff(abuff);
  d *= a->powertrain;
  d *= 13; // first half of the 0.65 multiplier
  d *= p.shadow ? 6 : 1; // first half of shadow multipliers
  d *= o.shadow ? 6 : 1;
  if(has_stab_p(*p.s, a)){
    d = calc_stab(d);
  }
  d *= o.s->type_effectiveness(a);
  d /= o.effd * mapbuff(dbuff);
  d /= p.shadow ? 5 : 1; // second half of shadow multipliers
  d /= o.shadow ? 5 : 1;
  d /= 20; // second half of the 0.65 multiplier
  // aegislash fast moves do no damage while in shield form
  // (this doesn't discriminate between shield and sword FIXME)
  if(fast_attack_p(*a) && p.s->name == "Aegislash"){
    d = 0;
  }
  return static_cast<unsigned>(floor(d)) + 1;
}

void stats::dfs_time_to_ko(const stats &copp, const attack *f, const attack *c1, const attack *c2,
                           int abuff, int energy, unsigned turns, unsigned &minturns) const {
  auto opp = copp;
  while(opp.mhp){
    if(turns > minturns){
      return;
    }
    bool didcharge{};
    if(energy >= -c1->energytrain){
      auto oc = opp;
      auto c1dam = calc_damage(*this, oc, c1, abuff, 0);
      if(oc.mhp <= c1dam){
        if(turns + 1 < minturns){
          minturns = turns + 1;
        }
        return;
      }
      oc.mhp -= c1dam;
      if(c1->chance_user_attack){ // FIXME handle fractions correctly
        abuff += c1->user_attack;
      }
      dfs_time_to_ko(oc, f, c1, c2, abuff, energy + c1->energytrain, turns + 1, minturns);
      didcharge = true;
    }
    if(c2 && energy >= -c2->energytrain){
      auto oc = opp;
      unsigned c2dam = calc_damage(*this, oc, c2, abuff, 0);
      if(oc.mhp <= c2dam){
        if(turns + 1 < minturns){
          minturns = turns + 1;
        }
        return;
      }
      oc.mhp -= c2dam;
      if(c2->chance_user_attack){ // FIXME handle fractions correctly
        abuff += c2->user_attack;
      }
      dfs_time_to_ko(oc, f, c1, c2, abuff, energy + c2->energytrain, turns + 1, minturns);
      didcharge = true;
    }
    if(didcharge){
      return;
    }
    auto fdam = calc_damage(*this, opp, f, abuff, 0);
    if(opp.mhp < fdam){
      opp.mhp = 0;
      if(turns + f->turns < minturns){
        minturns = turns + f->turns;
      }
      return;
    }else{
      opp.mhp -= fdam;
    }
    turns += f->turns;
    energy += f->energytrain;
  }
}

unsigned stats::time_to_ko(const stats &opp, const attack *f, const attack *c1, const attack *c2) const {
  const std::vector<std::string> elide{ "Chansey", "Blissey", "Aegislash", }; // FIXME get rid of this
  for(const auto &e : elide){
    if(opp.s->name == e || s->name == e){
      return UINT_MAX;
    }
  }
  unsigned turns{UINT_MAX};
  dfs_time_to_ko(opp, f, c1, c2, 0, 0, 0, turns);
  return turns;
}

float species::type_effectiveness(const attack *a) const {
  return ::type_effectiveness(a->type, t1, t2);
}

const std::vector<cup> cups{
  { "ogl", "Open Great League", GLCPCAP, usable_in_gl,
    {}, {}, {}, {}, { species::CAT_MEGA, }, },
  { "oul", "Open Ultra League", ULCPCAP, usable_in_ul,
    {}, {}, {}, {}, { species::CAT_MEGA, }, },
  { "oml", "Open Master League", 0, usable_in_ml,
    {}, {}, { }, {}, { species::CAT_MEGA, }, },
  { "megagl", "Mega Great League", GLCPCAP, usable_in_gl,
    {}, {}, {}, {}, {}, },
  { "megaul", "Mega Ultra League", ULCPCAP, usable_in_ul,
    {}, {}, {}, {}, {}, },
  { "megaml", "Mega Master League", 0, usable_in_ml,
    {}, {}, { }, {}, {}, },
  { "premierml", "Master League Premier", 0, usable_in_ml, {}, {}, { }, {},
    { species::CAT_LEGENDARY, species::CAT_MYTHICAL, species::CAT_ULTRABEAST, species::CAT_CROWNED, species::CAT_FUSION, }, },
  { "electric", "Electric Cup", 1500, usable_in_gl,
    { TYPE_ELECTRIC, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "fighting", "Fighting Cup", 1500, usable_in_gl,
    { TYPE_FIGHTING, }, { TYPE_FLYING, TYPE_GHOST, TYPE_PSYCHIC, }, {}, {}, { species::CAT_MEGA, }, },
  { "flying", "Flying Cup", 1500, usable_in_gl,
    { TYPE_FLYING, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "psychic", "Psychic Cup", 1500, usable_in_gl,
    { TYPE_PSYCHIC, }, {}, {}, { "Mew", }, { species::CAT_MEGA, }, },
  { "color", "Color Cup", 1500, usable_in_gl,
    { TYPE_ELECTRIC, TYPE_FIRE, TYPE_GRASS, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "megacolor", "Mega Color Cup", 1500, usable_in_gl,
    { TYPE_ELECTRIC, TYPE_FIRE, TYPE_GRASS, TYPE_WATER, }, {}, {}, {}, {}, },
  { "fantasy", "Fantasy Cup", 1500, usable_in_gl,
    { TYPE_DRAGON, TYPE_FAIRY, TYPE_STEEL, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "fossil", "Fossil Cup", 1500, usable_in_gl,
    { TYPE_ROCK, TYPE_STEEL, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "halloween", "Halloween Cup", 1500, usable_in_gl,
    { TYPE_BUG, TYPE_DARK, TYPE_FAIRY, TYPE_GHOST, TYPE_POISON, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "megaween", "Mega Halloween Cup", 1500, usable_in_gl,
    { TYPE_BUG, TYPE_DARK, TYPE_FAIRY, TYPE_GHOST, TYPE_POISON, }, {}, {}, {}, {}, },
  { "holiday", "Holiday Cup", 1500, usable_in_gl,
    { TYPE_ELECTRIC, TYPE_FLYING, TYPE_GHOST, TYPE_GRASS, TYPE_ICE, TYPE_NORMAL, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "jungle", "Jungle Cup", 1500, usable_in_gl,
    { TYPE_BUG, TYPE_DARK, TYPE_ELECTRIC, TYPE_FLYING, TYPE_GRASS, TYPE_GROUND, TYPE_NORMAL, TYPE_POISON, },
    {}, {}, {}, { species::CAT_MEGA, }, },
  { "mountain", "Mountain Cup", 1500, usable_in_gl,
    { TYPE_GROUND, TYPE_ICE, TYPE_ROCK, TYPE_STEEL, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "scroll", "Scroll Cup", 1500, usable_in_gl,
    { TYPE_DARK, TYPE_FIGHTING, TYPE_WATER, }, {}, {}, { "Primarina", }, { species::CAT_MEGA, }, },
  { "spring", "Spring Cup", 1500, usable_in_gl,
    { TYPE_FAIRY, TYPE_GRASS, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "summer", "Summer Cup", 1500, usable_in_gl,
    { TYPE_BUG, TYPE_ELECTRIC, TYPE_FIRE, TYPE_GRASS, TYPE_NORMAL, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "sunshine", "Sunshine Cup", 1500, usable_in_gl,
    { TYPE_FIRE, TYPE_GRASS, TYPE_GROUND, TYPE_NORMAL, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "weather", "Weather Cup", 1500, usable_in_gl,
    { TYPE_FIRE, TYPE_ICE, TYPE_ROCK, TYPE_WATER, }, {}, {}, {}, { species::CAT_MEGA, }, },
  { "willpower", "Willpower Cup", 1500, usable_in_gl,
    { TYPE_DARK, TYPE_FIGHTING, TYPE_PSYCHIC, }, {}, {}, {}, { species::CAT_MEGA, }, },
};

unsigned fast_attacks_req_3x3(int energy, const attack *a, const attack *ca){
  int req = -ca->energytrain - energy;
  if(req < 0){
    req = 0;
  }
  int n = req / a->energytrain;
  if(n * a->energytrain < req){
    ++n;
  }
  assert(n * a->energytrain >= req);
  return n;
}
