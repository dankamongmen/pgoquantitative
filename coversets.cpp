#include "html.h"
#include <getopt.h>
#include <memory>
#include <algorithm>

// coverset detection algorithm:
//
// generate all typings in the population
// start with no arrays
// for each member M of the typing population
//  for each array A
//   can A already hit M at the required level? if so, loop
//   for each type T that can hit M at required level
//     extend copy of A with T, check that it's not already in list
//      if it is, delete it
//      if it is not, add it to list
//   delete A from list
// sort by size, delete all that are not minimal


// tocc -- array indicating membership of attack types in this coverset
static void
emit_coverset(const std::vector<pgo_types_e> &tocc, int setidx, bool html){
  if(html){
    std::cout << "<tr><td>" << setidx << "</td><td>";
    for(auto p : tocc){
      html_type(std::cout, p, false);
      std::cout << ' ';
    }
    std::cout << "</td></tr>" << std::endl;
  }else{
    printf(" cover: %d ", setidx);
    for(auto p : tocc){
      printf("%s ", tnames[p]);
    }
    printf("\n");
  }
}

static void
emit_coversets(std::vector<std::vector<pgo_types_e>> &setvec, const std::string &title, unsigned pop, bool html){
  if(html){
    std::cout << "<h2>" << title << " (" << pop << " participants)</h2>" << std::endl;
    std::cout << "<table class=\"coverset\">" << std::endl;
    std::cout << "<tr><th></th><th></th></tr>" << std::endl;
  }else{
    std::cout << "population: " << pop << std::endl;
  }
  int setidx = 1;
  for(const auto &clean : setvec){
    emit_coverset(clean, setidx, html);
    ++setidx;
  }
  if(html){
    std::cout << "</table>" << std::endl;
  }
}

static void
print_participant_attacks(const species &s, bool fast){
  bool one = false;
  bool atypes[TYPECOUNT] = {};
  for(const auto a : s.attacks){
    if(fast_attack_p(*a) != fast){
      continue;
    }
    if(a->type != TYPECOUNT){
      if(atypes[a->type]){
        continue;
      }
    }
    if(one){
      std::cout << ", ";
    }
    if(a->type == TYPECOUNT){
      std::cout << "HiddenPower";
    }else{
      std::cout << tname_capitalized(a->type);
      atypes[a->type] = true;
    }
    one = true;
  }
}

static void
print_participant(const species &s){
  std::cout << " " << s.name << " (" << tname_capitalized(s.t1);
  if(s.t2 != TYPECOUNT){
    std::cout << ", " << tname_capitalized(s.t2);
  }
  std::cout << ") → ";
  print_participant_attacks(s, true);
  std::cout << " : ";
  print_participant_attacks(s, false);
  std::cout << std::endl;
}

// print coverset of all specified typings. t is a
// TYPECOUNT sized vector with 1 for the typings we care about, 0 otherwise.
static int
print_coversets_duals(const std::string &title, const std::vector<species> &pop,
                      const std::vector<std::pair<pgo_types_e, pgo_types_e>> &tpop,
                      int level, bool html){
  std::vector<std::vector<pgo_types_e>> out;
  if(!compute_coversets(tpop, level, out)){
    std::cerr << "couldn't find coverset" << std::endl;
    return -1;
  }
  std::cerr << out.size() << " dual coversets of size " << out[0].size() << std::endl;
  if(!html){
    for(const auto &s : pop){
      print_participant(s);
    }
  }
  emit_coversets(out, title, pop.size(), html);
  return 0;
}

[[noreturn]] static void
usage(const char *argv0){
  std::cerr << "usage: " << argv0 << " [ options... ] " << std::endl;
  std::cerr << " poptype[,poptype...]: require one of these types" << std::endl;
  std::cerr << " -x poptype[,poptype...]: exclude these types" << std::endl;
  std::cerr << " -X form: exclude this form, may be supplied multiple times" << std::endl;
  std::cerr << " -n name: name of coverset (for html)" << std::endl;
  std::cerr << " -l type effectiveness filter (default 0)" << std::endl;
  std::cerr << " -h: generate html" << std::endl;
  std::cerr << " -m: allow mega evolutions" << std::endl;
  exit(EXIT_FAILURE);
}

static int
lex_type(const char* tstr, tarray &tlist){
  pgo_types_e t = lookup_type(tstr);
  if(t == TYPECOUNT){
    std::cerr << "couldn't look up type for " << tstr << std::endl;
    return -1;
  }
  if(tlist[t]){
    std::cerr << "already provided type " << tstr << std::endl;
    return -1;
  }
  tlist[t] = 1;
  return 0;
}

// lex a comma-delimited listed of types. it is an error to be empty, or to
// repeat a type, or to specify an invalid type. case is ignored.
static int
lex_typelist(const char* arg, tarray &tlist){
  for(unsigned z = 0 ; z < TYPECOUNT ; ++z){
    tlist[z] = 0;
  }
  const char* start = arg;
  unsigned tcount = 0;
  char curtype[20]; // enough to hold all type names (and then some)
  unsigned curl = 0; // length in curtype
  while(*arg){
    if(isalpha(*arg)){
      if(curl >= sizeof(curtype) / sizeof(*curtype)){
        std::cerr << "invalid type: " << start << std::endl;
        return -1;
      }
      curtype[curl++] = tolower(*arg);
    }else if(*arg == ','){
      curtype[curl] = '\0';
      if(lex_type(curtype, tlist)){
        return -1;
      }
      ++tcount;
      curl = 0;
    }else{
      std::cerr << "invalid type: " << start << std::endl;
      return -1;
    }
    ++arg;
  }
  if(curl){
    curtype[curl] = '\0';
    if(lex_type(curtype, tlist)){
      return -1;
    }
  }else if(tcount == 0){
    std::cerr << "empty typelist: " << start << std::endl;
    return -1;
  }
  return 0;
}

int main(int argc, char* const* argv){
  tarray kern, outkern{};
  const char *title = nullptr;
  const char *argv0 = argv[0];
  bool exclude = false;
  bool usemegas = false;
  bool html = false;
  int level = 0;
  int go;
  std::vector<const species *> excludelist;
  while((go = getopt(argc, argv, ":hl:n:X:x:t:m")) > 0){
    switch(go){
      case 'X':{ // exclude this form
        const auto s = lookup_species(optarg);
        if(!s){
          std::cerr << "couldn't find form: " << optarg << std::endl;
          usage(argv0); break;
        }
        if(std::ranges::contains(excludelist, s)){
          std::cerr << "specified form twice: " << optarg << std::endl;
          usage(argv0); break;
        }
        excludelist.push_back(s);
        break;
      }case 'x': // exclude anything containing these types
        if(exclude){
          std::cerr << "can't provide -x twice" << std::endl;
          usage(argv0); break;
        }
        if(lex_typelist(optarg, outkern)){
          usage(argv0); break;
        }
        exclude = true;
        break;
      case 'l': // level filter
        if(level){
          std::cerr << "can't provide -l twice" << std::endl;
          usage(argv0); break;
        }
        level = atoi(optarg);
        if(level == 0){
          std::cerr << "invalid level: " << optarg << std::endl;
          usage(argv0); break;
        }
        break;
      case 'n':
        if(title){
          std::cerr << "can't provide -n twice" << std::endl;
          usage(argv0); break;
        }
        title = optarg;
        break;
      case 'm':
        if(usemegas){
          std::cerr << "can't provide -m twice" << std::endl;
          usage(argv0); break;
        }
        usemegas = true;
        break;
      case 'h':
        html = true;
        break;
      case ':':
        std::cerr << "option requires argument: " << std::endl;
        usage(argv0); break;
      case '?':
        std::cerr << "unknown argument: " << std::endl;
        usage(argv0); break;
    }
  }
  // if an argument remains, it ought be a typelist specifying required typings
  if(*(argv + optind)){
    if(*(argv + optind + 1)){
      std::cerr << "too many arguments" << std::endl;
      usage(argv0);
    }
    if(lex_typelist(*(argv + optind), kern)){
      usage(argv0);
    }
  }else{
    for(pgo_types_e t = TYPESTART ; t < TYPECOUNT ; ++t){
      kern[t] = true;
    }
  }
  if(!title){
    title = "Custom";
  }
  std::vector<species> pop;
  std::vector<std::pair<pgo_types_e, pgo_types_e>> typepop;
  std::vector<species::species_cat> outcats{};
  if(!usemegas){
    outcats.push_back(species::CAT_MEGA);
  }
  generate_population(kern, outkern, {}, excludelist, outcats, nullptr, pop);
  std::vector<stats> sols;
  if(generate_optstats(GLCPCAP, pop, sols)){
    return EXIT_FAILURE;
  }
  generate_targtypes(pop.begin(), pop.end(), typepop);
  print_coversets_duals(title, pop, typepop, level, html);
  return EXIT_SUCCESS;
}
