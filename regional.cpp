#include "html.h"

// we don't include functionally equivalent forms in the main list, but we want
// to include them here.
struct regional {
  const char *form;
  const char *base;
  species::mon_region region;
};

const std::vector<regional> regionals{
  { "West Sea Shellos", "Shellos", species::REGION_WESTHEMI, },
  { "East Sea Shellos", "Shellos", species::REGION_EASTHEMI, },
  { "West Sea Gastrodon", "Gastrodon", species::REGION_WESTHEMI, },
  { "East Sea Gastrodon", "Gastrodon", species::REGION_EASTHEMI, },
  { "Red-striped Basculin", "Basculin", species::REGION_EASTHEMI, },
  { "Blue-striped Basculin", "Basculin", species::REGION_WESTHEMI, },
  { "Blue Flower Flabébé", "Flabébé", species::REGION_EAPAC, },
  { "Red Flower Flabébé", "Flabébé", species::REGION_EMEAINDIA, },
  { "Yellow Flower Flabébé", "Flabébé", species::REGION_AMERICAS, },
  { "Blue Flower Floette", "Floette", species::REGION_EAPAC, },
  { "Red Flower Floette", "Floette", species::REGION_EMEAINDIA, },
  { "Yellow Flower Floette", "Floette", species::REGION_AMERICAS, },
  { "Blue Flower Florges", "Florges", species::REGION_EAPAC, },
  { "Red Flower Florges", "Florges", species::REGION_EMEAINDIA, },
  { "Yellow Flower Florges", "Florges", species::REGION_AMERICAS, },
  { "Oricorio Baile Style", "Oricorio", species::REGION_EMEAINDIA, },
  { "Oricorio Pom-Pom Style", "Oricorio", species::REGION_AMERICAS, },
  { "Oricorio Pa'u Style", "Oricorio", species::REGION_ISLANDS, },
  { "Oricorio Sensu Style", "Oricorio", species::REGION_EAPAC, },
  { "Blue Plumage Squawkabilly", "Squawkabilly", species::REGION_WESTHEMI, },
  { "Green Plumage Squawkabilly", "Squawkabilly", species::REGION_EASTHEMI, },
  { "Curly Form Tatsugiri", "Tatsugiri", species::REGION_EMEAINDIA, },
  { "Droopy Form Tatsugiri", "Tatsugiri", species::REGION_AMERICAS, },
  { "Stretchy Form Tatsugiri", "Tatsugiri", species::REGION_EAPAC, },
  { "Minior Core Red", "Minior", species::REGION_NORTHHEMI, },
  { "Minior Core Blue", "Minior", species::REGION_SOUTHHEMI, },
};

// print a table of region-specific pokémon
int main(void){
  std::cout << "<table class=\"evenshade\" id=\"regional\">" << std::endl;
  std::cout << "<tr><th>Form</th><th>Region</th></tr>" << std::endl;
  for(auto s = species_begin() ; s != species_end() ; ++s){
    const auto regions = species::regionstr(s->monregion);
    if(regions){
      std::cout << "<tr><td>";
      link_to_name(std::cout, s->name, true, false);
      std::cout << "</td><td>" << regions << "</td></tr>" << std::endl;
    }
  }
  for(const auto &r : regionals){
    std::cout << "<tr><td>";
    link_to_alias(std::cout, r.base, r.form, true, false);
    std::cout << "</td><td>" << species::regionstr(r.region) << "</td></tr>" << std::endl;
  }
  std::cout << "</table>" << std::endl;
  return EXIT_SUCCESS;
}
