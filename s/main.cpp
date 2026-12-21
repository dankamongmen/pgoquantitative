#include <cinttypes>
#include <sys/resource.h>
#include "simul.h"
#include "cache.h"

static void
usage(const char *argv0){
  std::cerr << "usage: " << argv0 << " pokémonN iv@level fast charged/charged ..." << std::endl;
  std::cerr << " both teams must have the same number of pokémon (not more than 3)" << std::endl;
  std::cerr << " iv@level can be specified as:" << std::endl;
  std::cerr << "  optN for optimal stat product subject to cp bound N" << std::endl;
  std::cerr << "  A-D-S@HL for attack-defense-stamina at halflevel HL" << std::endl;
  std::cerr << "  A-D-S@{gl|ul} for attack-defense-stamina at max level for format" << std::endl;
  std::cerr << "  max for 15-15-15@99" << std::endl;
  exit(EXIT_FAILURE);
}

static int
ucode_type(pgo_types_e t){
  const char *u;
  switch(t){
    case TYPE_BUG: u = "Bu"; break;
    case TYPE_DARK: u = "Da"; break;
    case TYPE_DRAGON: u = "Dr"; break;
    case TYPE_ELECTRIC: u = "El"; break;
    case TYPE_FAIRY: u = "Fa"; break;
    case TYPE_FIGHTING: u = "Fg"; break;
    case TYPE_FIRE: u = "Fr"; break;
    case TYPE_FLYING: u = "Fl"; break;
    case TYPE_GHOST: u = "Gh"; break;
    case TYPE_GRASS: u = "Gs"; break;
    case TYPE_GROUND: u = "Go"; break;
    case TYPE_ICE: u = "Ic"; break;
    case TYPE_NORMAL: u = "No"; break;
    case TYPE_POISON: u = "Po"; break;
    case TYPE_PSYCHIC: u = "Ps"; break;
    case TYPE_ROCK: u = "Ro"; break;
    case TYPE_STEEL: u = "St"; break;
    case TYPE_WATER: u = "Wa"; break;
    case TYPECOUNT: u = "**"; break; // Hidden Power
    default: throw std::invalid_argument("invalid ptype"); return -1;
  }
  return printf("%s", u);
}

static void
print_pmon(const pmon *p){
  if(p->s.s->t2 != p->s.s->t1 && p->s.s->t2 != TYPECOUNT){
    ucode_type(p->s.s->t1);
    ucode_type(p->s.s->t2);
  }else{
    printf(" ");
    ucode_type(p->s.s->t1);
    printf(" ");
  }
  unsigned hl;
  unsigned l = halflevel_to_level(p->s.hlevel, &hl);
  printf(" %s %s%u%s effa: %g effd: %g mhp: %u cp %u\n",
        p->s.s->name.c_str(),
        p->s.shadow ? "(shadow) " : "",
        l, hl ? ".5" : "",
        p->s.effa, p->s.effd, p->s.mhp, p->s.cp);
  printf(" ");
  ucode_type(p->fa->type);
  printf(" %s%20s %3u %3d %u\n", has_stab_p(*p->s.s, p->fa) ? "(*)" : "   ",
          p->fa->name.c_str(), p->fa->powertrain, p->fa->energytrain, p->fa->turns);
  printf(" ");
  ucode_type(p->ca1->type);
  printf(" %s%20s %3u %3d\n", has_stab_p(*p->s.s, p->ca1) ? "(*)" : "   ",
          p->ca1->name.c_str(), p->ca1->powertrain, -p->ca1->energytrain);
  if(p->ca2){
    printf(" ");
    ucode_type(p->ca2->type);
    printf(" %s%20s %3u %3d\n", has_stab_p(*p->s.s, p->ca2) ? "(*)" : "   ",
          p->ca2->name.c_str(), p->ca2->powertrain, -p->ca2->energytrain);
  }
}

void print_team(pmonstate pms, int player){
  printf("TEAM %d\n", player + 1);
  for(unsigned i = 0 ; i < TEAMSIZE ; ++i){
    if(pms[player][i].s.s){
      print_pmon(&pms[player][i]);
    }
  }
}

// FIXME ought be able to constify pm
int simulcore(bool nomemo, results &r, pmonstate pm){
  // disable coredumps at this point, since we allocate a huge amount of memory
  // if not memoizing, leave them alone
  struct rlimit rlim{0, 0};
  if(!nomemo){
    setrlimit(RLIMIT_CORE, &rlim);
  }
  if(init_cache(nomemo)){
    return -1;
  }
  r.wins[0] = r.wins[1] = r.ties = r.timeouts = 0;
  simulstate s{pm};
  int dom = tophalf(&s, pm, r);
  stop_cache(true);
  return dom;
}

int main(int argc, char** argv){
  std::cout.imbue(std::locale("")); // for grouping
  const char* argv0 = *argv;
  --argc;
  ++argv;
  bool nomemo = false;
  if(argc > 1 && !strcmp(argv[0], "--nomemo")){
    nomemo = true;
    --argc;
    ++argv;
  }
  pmonstate pmons{};
  for(unsigned i = 0 ; i < TEAMSIZE ; ++i){
    if(!argc && i){
      break;
    }
    if(lex_pmon(&pmons[0][i], &argc, &argv)){
      usage(argv0);
    }
    if(lex_pmon(&pmons[1][i], &argc, &argv)){
      usage(argv0);
    }
  }
  printf("pokémon exhaustive simulator state is %zuB\n", sizeof(simulstate));
  print_team(pmons, 0);
  print_team(pmons, 1);
  if(argc){
    std::cerr << "unexpected argument: " << *argv << std::endl;
    usage(argv0);
  }
  results r;
  int dom = simulcore(nomemo, r, pmons);
  auto total = r.wins[0] + r.wins[1] + r.ties;
  std::cout << "p0: " << r.wins[0] << " p1: " << r.wins[1] << " ties: " << r.ties << " tos: " << r.timeouts << std::endl;
  std::cout << " total: " << total << " p0 " << r.wins[0] * 100.0 / total
    << "% p1 " << r.wins[1] * 100.0 / total << "% t " << r.ties * 100.0 / total << "%" << std::endl;
  if(dom > 0){
    printf("p1 dominates\n");
  }else if(dom < 0){
    printf("p0 dominates\n");
  }else{
    printf("no dominator\n");
  }
  return EXIT_SUCCESS;
}
