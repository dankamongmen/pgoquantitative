#include "pgotypes.h"

// produce data file of DPE vs energy
int main(void){
  printf("P,E,atype\n");
  attackslist alist;
  const attack *a;
  while( (a = alist.next()) ){
    if(a->energytrain >= 0){
      continue;
    }
    printf("%d,%d,%s\n", a->powertrain, -a->energytrain, tname_capitalized(a->type));
  }
  return EXIT_SUCCESS;
}
