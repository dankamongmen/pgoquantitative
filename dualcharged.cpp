#include "pgotypes.h"

[[noreturn]] static void
usage(const char *a0){
  fprintf(stderr, "usage: %s\n", a0);
  exit(EXIT_FAILURE);
}

// build the 155 diadic typings
static inline void
build_tsets(std::vector<typeset> &tsets){
  for(pgo_types_e t0 = TYPESTART ; t0 < TYPECOUNT ; ++t0){
    pgo_types_e lbound, ubound;
    lbound = t0;
    ++lbound;
    ubound = TYPECOUNT;
    for(pgo_types_e t1 = lbound ; t1 < ubound ; ++t1){
      tsets.emplace_back(t0, t1, TYPECOUNT, TYPECOUNT, TYPECOUNT,
                         species_begin(), species_end(), std::vector<typing>());
    }
  }
}

// this misnamed program generates either a longtable of all pairs of types
// and their ARAs ('d'), or a regular table of all types and their ARAs ('m')
int main(int argc, char **argv){
  if(argc != 1){
    usage(argv[0]);
  }
  std::vector<typeset> tsets;
  build_tsets(tsets);
  std::sort(tsets.begin(), tsets.end(), std::greater<typeset>());
  printf("\\begingroup\\footnotesize");
  printf("\\begin{longtable}{crrrrrrrr}\\footnotesize");
  printf("& -3 & -2 & -1 & 0 & 1 & 2 & \\ARA{} & Pop\\\\\\Midrule\\endhead\n");
  bool grey = true;
  for(const auto &ts : tsets){
    if( (grey = !grey) ){
      printf("\\rowcolor{Gray!25}");
    }
    print_types(ts.t0, ts.t1);
    putc(' ', stdout);
    for(unsigned i = 0 ; i < sizeof(ts.totals) / sizeof(*ts.totals) ; ++i){
      if(ts.totals[i]){
        printf("& %d ", ts.totals[i]);
      }else{
        printf("& ");
      }
    }
    printf("& %.3f & %lu\\\\\n", ts.ara, ts.learnpop.size());
  }
  printf("\\caption{Type efficiency summaries for charged attack sets\\label{table:dualcharged}}");
  printf("\\end{longtable}\\endgroup\n");
}
