#include "html.h"
#include <cstdlib>
#include <fstream>
#include <unistd.h>
#include <algorithm>
#include <sys/stat.h>

static void
write_iv_graphrefs(std::ostream &fp, const species &s, const char *leagueshort){
  std::ostringstream encss;
  if(s.name.starts_with("G-Max")){
    encode_name_uri(encss, s.name.substr(5));
  }else{
    encode_name_uri(encss, s.name);
  }
  fp << "<img class=\"monscatter\" src=\"graphs/" << encss.str() << leagueshort
    << ".webp\" alt=\"bulk vs effa plot for " << leagueshort << "\"/>";
  fp << "<img class=\"monscatter\" src=\"graphs/" << encss.str() << leagueshort
    << "Gmean.webp\" alt=\"bulk vs gmean plot for " << leagueshort << "\"/>";
}

struct tristats {
  double min, max, tot;
};

static void
update_tristats(tristats &ts, float s){
  if(!ts.min || ts.min > s){
    ts.min = s;
  }
  if(ts.max < s){
    ts.max = s;
  }
  ts.tot += s;
}

static void
write_iv_summary(std::ostream &fp, const struct stats *sets, unsigned ivcount){
  struct tristats gmean{}, amean{}, effa{}, effd{}, mhp{};
  unsigned lmin = UINT_MAX, lmax = 0;
  unsigned count = 0;
  for(unsigned i = 0 ; i < ivcount ; ++i){
    const auto &st = sets[i];
    if(st.shadow){
      continue;
    }
    if(lmax < st.hlevel){
      lmax = st.hlevel;
    }
    if(lmin > st.hlevel && st.hlevel){
      lmin = st.hlevel;
    }
    update_tristats(gmean, st.geommean);
    update_tristats(amean, st.average);
    update_tristats(effa, st.effa);
    update_tristats(effd, st.effd);
    update_tristats(mhp, st.mhp);
    ++count;
  }
  fp << std::fixed << std::setprecision(2);
  fp << "<table class=\"monleaguestats\">" << std::endl;
  fp << "<tr><th>Measure</th><th>Min</th><th>Mean</th><th>Max</th></tr>" << std::endl;
  fp << "<tr><td>Gmean</td><td>" << gmean.min << "</td><td>" << gmean.tot / count << "</td><td>" << gmean.max << "</td></tr>" << std::endl;
  fp << "<tr><td>Amean</td><td>" << amean.min << "</td><td>" << amean.tot / count << "</td><td>" << amean.max << "</td></tr>" << std::endl;
  fp << "<tr><td>Eff<sub>A</sub></td><td>" << effa.min << "</td><td>" << effa.tot / count << "</td><td>" << effa.max << "</td></tr>" << std::endl;
  fp << "<tr><td>Eff<sub>D</sub></td><td>" << effd.min << "</td><td>" << effd.tot / count << "</td><td>" << effd.max << "</td></tr>" << std::endl;
  fp << std::defaultfloat << std::setprecision(5);
  fp << "<tr><td>HP</td><td>" << mhp.min << "</td><td>" << mhp.tot / count << "</td><td>" << mhp.max << "</td></tr>" << std::endl;
  fp << "<tr><td>Level</td><td>";
  emit_halflevel_as_level(fp, lmin);
  fp << "</td><td>n/a</td><td>";
  emit_halflevel_as_level(fp, lmax);
  fp << "</td></tr>" << std::endl;
  fp << "</table>" << std::endl;
}

void write_iv_table(std::ostream &fp, const species &s, const char *div,
                    const char *league, const char *leagueshort,
                    int cpbound, int cpfloor){
  unsigned ivcount;
  // do *not* supply cpfloor to order_ivs(), or it'll leave some configurations
  // out when they're below the floor. we want to show those here, unless
  // *none* of them meet the floor. those ivs which can't play (i.e. those that
  // always exceed the bound) are *not* shown, however.
  auto sets = order_ivs(s, cpbound, 0, statscmp_sprod, &ivcount, false);
  bool found = false;
  for(unsigned idx = 0 ; idx < ivcount ; ++idx){
    if(sets[idx].cp < cpfloor){
      continue;
    }
    if(sets[idx].hlevel){
      found = true;
      break;
    }
  }
  if(!found){
    return;
  }
  auto bpmax = sets[ivcount - 1].statprod();
  unsigned idx = ivcount - 1;
  int sprank = 1;
  fp << "<div class=\"" << div << "\">";
  fp << "<h2>" << league << "</h2>" << std::endl;
  write_iv_graphrefs(fp, s, leagueshort);
  fp << "<h3>IVs ordered by geometric mean</h3>" << std::endl;
  write_iv_summary(fp, sets, ivcount);
  fp << "<details class=\"monivcontainer\"><summary>expand table</summary>" << std::endl;
  fp << "<table class=\"evenshade monivs\">" << std::endl; fp << "<tr>";
  fp << "<th>#</th><th>IVs</th><th>L</th><th>CP</th>";
  fp << "<th>Eff<sub>A</sub></th>";
  fp << "<th>Eff<sub>D</sub></th>";
  fp << "<th>HP</th>";
  fp << "<th>Gmean</th>";
  fp << "<th>%</th>";
  fp << "</tr>";
  do{
    const stats &st = sets[idx];
    if(st.hlevel == 0){
      if(idx-- == 0){
        break;
      }
      continue;
    }
    // we want all ties in a single row of the table, so count up ties first.
    double sp = st.statprod();
    unsigned tieorder = 1;
    while(idx > tieorder){
      const stats &checkst = sets[idx - tieorder];
      if(checkst.statprod() != sp){
        break;
      }
      ++tieorder;
    }
    fp << "<tr><td>" << sprank << "</td>";
    sprank += tieorder;
    fp << "<td>";
    for(unsigned i = 0 ; i < tieorder ; ++i){
      const stats &stt = sets[idx - i];
      fp << stt.ia << '-' << stt.id << '-' << stt.is << "<br/>";
    }
    fp << "</td>";
    fp << "<td>";
    for(unsigned i = 0 ; i < tieorder ; ++i){
      const stats &stt = sets[idx - i];
      emit_halflevel_as_level(fp, stt.hlevel);
      fp << "<br/>";
    }
    fp << "</td>";
    fp << "<td>";
    for(unsigned i = 0 ; i < tieorder ; ++i){
      const stats &stt = sets[idx - i];
      fp << stt.cp << "<br/>";
    }
    fp << "</td>";
    fp << "<td>";
    for(unsigned i = 0 ; i < tieorder ; ++i){
      const stats &stt = sets[idx - i];
      fp << stt.effa << "<br/>";
    }
    fp << "</td>";
    fp << "<td>";
    for(unsigned i = 0 ; i < tieorder ; ++i){
      const stats &stt = sets[idx - i];
      fp << stt.effd << "<br/>";
    }
    fp << "</td>";
    fp << "<td>";
    for(unsigned i = 0 ; i < tieorder ; ++i){
      const stats &stt = sets[idx - i];
      fp << stt.mhp << "<br/>";
    }
    fp << "</td>";
    fp << "<td>" << st.geommean << "</td>";
    fp << "<td>" << st.statprod() * 100 / bpmax << "</td>";
    fp << "</tr>" << std::endl;
    if(idx == tieorder - 1){
      break;
    }
    idx -= tieorder;
  }while(1);
  fp << "</table></details>" << std::endl;
  delete[] sets;
  //fp << "<img class=\"cmpgraph\" type=\"image/svg+xml\" width=\"100\" heigh=\"800\" src=\"graphs/cmp" << leagueshort << ".svg\"/>";
  fp << "</div>" << std::endl;
}

static void
write_iv_tables(std::ostream &fp, const species &s){
  write_iv_table(fp, s, "glivs", "great league", "GL", GLCPCAP, 0);
  write_iv_table(fp, s, "ulivs", "ultra league", "UL", ULCPCAP, GLCPCAP);
  write_iv_table(fp, s, "mlivs", "master league", "ML", 0, ULCPCAP);
}

static void
write_fattacks_3x3(std::ostream &fp, const species &s, const std::vector<const attack*> &atks){
  fp << "<table class=\"evenshade fastattacks\">" << std::endl;
  fp << "<tr><th>Attack</th><th>Turns</th><th>Power</th><th>Energy+</th><th>PPT</th><th>EPT</th></tr>" << std::endl;
  std::vector<const attack *> fattacks;
  for(const auto *a : atks){
    if(!fast_attack_p(*a)){
      continue;
    }
    fattacks.push_back(a);
  }
  std::sort(fattacks.begin(), fattacks.end(), [=](const attack *lhs, const attack *rhs){
        auto l = calc_eff_power(s, lhs) / lhs->turns;
        auto r = calc_eff_power(s, rhs) / rhs->turns;
        auto le = lhs->energytrain / lhs->turns;
        auto re = rhs->energytrain / rhs->turns;
        if(l > r){ return true; }
        else if(r > l){ return false; }
        if(le > re){ return true; }
        else if(re > le){ return false; }
        else if(lhs->turns < rhs->turns){ return true; }
        else if(rhs->turns < lhs->turns){ return false; }
        else if(lhs->name < rhs->name){ return true; }
        else if(rhs->name < lhs->name){ return false; }
        return false;
      });
  for(const auto *a : fattacks){
    auto cpow = calc_eff_power(s, a);
    fp << "<tr>";
    fp << "<td>";
    html_type(fp, a->type, true);
    fp << "&nbsp;";
    std::string prefix, suffix;
    emit_html_attack_fancy(fp, s, a, prefix, suffix, true, true);
    fp << "</td>";
    fp << "<td>";
    fp << prefix << a->turns << suffix;
    fp << "</td>";
    fp << "<td>" << prefix << cpow << suffix << "</td>";
    if(charged_attack_p(*a)){
      fp << "<td>" << prefix << -a->energytrain << suffix << "</td>";
    }else{
      fp << "<td>" << prefix << a->energytrain << suffix << "</td>";
    }
    fp << "<td>" << prefix << (cpow / a->turns) << suffix << "</td>";
    fp << "<td>" << prefix << (static_cast<float>(a->energytrain) / a->turns) << suffix << "</td>";
    fp << "</tr>" << std::endl;
  }
  fp << "</table>" << std::endl;
}

static void
write_cattacks_3x3(std::ostream &fp, const species &s, const std::vector<const attack*> &atks){
  fp << "<table class=\"evenshade chargedattacks\">" << std::endl;
  fp << "<tr><th>Attack</th><th>Buffs</th><th>Power</th><th>Energy-</th><th>PPE</th></tr>" << std::endl;
  std::vector<const attack *> cattacks;
  for(const auto *a : atks){
    if(!charged_attack_p(*a)){
      continue;
    }
    cattacks.push_back(a);
  }
  std::sort(cattacks.begin(), cattacks.end(), [=](const attack *lhs, const attack *rhs){
        auto l = calc_eff_power(s, lhs) / -lhs->energytrain;
        auto r = calc_eff_power(s, rhs) / -rhs->energytrain;
        if(l > r){ return true; }
        else if(r > l){ return false; }
        else if(lhs->energytrain < rhs->energytrain){ return true; }
        else if(rhs->energytrain < lhs->energytrain){ return false; }
        else if(lhs->name < rhs->name){ return true; }
        else if(rhs->name < lhs->name){ return false; }
        return false;
      });
  for(const auto *a : cattacks){
    auto cpow = calc_eff_power(s, a);
    fp << "<tr>";
    fp << "<td>";
    html_type(fp, a->type, true);
    fp << "&nbsp;";
    std::string prefix, suffix;
    emit_html_attack_fancy(fp, s, a, prefix, suffix, true, true);
    fp << "</td><td>";
    summarize_buffs_html(fp, *a, prefix, suffix);
    fp << "</td><td>" << prefix << cpow << suffix << "</td>";
    fp << "<td>" << prefix << -a->energytrain << suffix << "</td>";
    fp << "<td>" << prefix << (cpow / -a->energytrain) << suffix << "</td>";
    fp << "</tr>" << std::endl;
  }
  fp << "</table>" << std::endl;
}

// don't elide matching mon type for html (as we do latex)
static void emit_row(std::ofstream &fp, const timetofirst &t){
  fp << "<tr>";
  fp << "<td>";
  fp << (t.turns - 1) / t.fa->turns << "x ";
  attack_with_icon(fp, *t.s, t.fa, true, true);
  fp << " + ";
  html_type(fp, t.ca->type, true);
  fp << "&nbsp;";
  std::string prefix, suffix;
  emit_html_attack_fancy(fp, *t.s, t.ca, prefix, suffix, true, true);
  fp << ' ';
  summarize_buffs_html(fp, *t.ca, prefix, suffix);
  fp << "</td>";
  fp << "<td>" << t.turns << "</td>";
  fp << "<td>" << t.dam << "</td>";
  fp << "<td>";
  if(t.excesse){
    fp << t.excesse;
  }
  fp << "</td>";
  fp << "<td>" << t.dpt << "</td>";
  fp << "<td>" << (t.powercharged * 100 / t.dam) << "</td>";
  fp << "</tr>" << std::endl;
}

static void
write_mon_ttf_3x3(std::ofstream &fp, const species &s){
  std::vector<timetofirst> ttfs;
  calctimetos3x3(ttfs, s, true);
  std::sort(ttfs.begin(), ttfs.end());
  fp << "<table class=\"evenshade asequences\">" << std::endl;
  fp << "<tr><th>Attack sequence</th><th>Turns</th><th>Power</th><th><i>e</i></th><th>PPT</th><th>%c</th></tr>" << std::endl;
  for(const auto &t : ttfs){
    emit_row(fp, t);
  }
  fp << "</table>" << std::endl;
}

static void
add_tset_if_new(std::vector<typeset> &tsets, pgo_types_e t0, pgo_types_e t1, pgo_types_e plust,
                const species &s){
  if(t0 == plust || t1 == plust){
    return;
  }
  for(const auto &t : tsets){
    if((t.t0 == t0 && t.t1 == t1) || (t.t1 == t0 && t.t0 == t1)){
      if(t.plustype == plust){
        return;
      }
    }
  }
  tsets.emplace_back(t0, t1, plust, s.t1, s.t2, species_begin(), species_end(), std::vector<typing>());
}


static void
calcarass3x3(std::vector<typeset> &tsets, const species &s){
  pgo_types_e plusatk = TYPECOUNT;
  for(const auto a : s.attacks){
    if(plus_attack_p(*a)){
      plusatk = a->type;
      break;
    }
  }
  std::vector<const attack *> atks{s.attacks};
  if(s.shadow){
    atks.emplace_back(&ATK_Return);
  }
  for(const auto c1 : atks){
    if(!charged_attack_p(*c1)){
      continue;
    }
    // c1 is a charged attack
    for(const auto c2 : s.attacks){
      if(!charged_attack_p(*c2)){
        continue;
      }
      // c2 is a charged attack
      if(c1->type == c2->type){
        continue;
      }
      add_tset_if_new(tsets, c1->type, c2->type, plusatk, s);
    }
    add_tset_if_new(tsets, c1->type, c1->type, plusatk, s);
  }
}

void link_pacing_chart(std::ostream &fp, const attack &f, const attack &c1, const attack *c2){
  fp << "<figure class=\"pacingchart\"><img class=\"pacingchart\" src=\"graphs/";
  std::string fs;
  encode_name(f.name, fs);
  fp << fs << "-";
  std::string c1s;
  encode_name(c1.name, c1s);
  if(c2){
    std::string c2s;
    encode_name(c2->name, c2s);
    if(c1s < c2s){
      fp << c1s << "-" << c2s;
    }else{
      fp << c2s << "-" << c1s;
    }
  }else{
    fp << c1s;
  }
  fp << ".svg\" alt=\"pacing chart\"/><figcaption>";
  fp << f.name << ", " << c1.name;
  if(c2){
    fp << ", " << c2->name;
  }
  fp << "</figcaption></figure>";
}

void write_pacing_charts(std::ostream &fp, const species &s){
  fp << "<div id=\"pacing\">";
  fp << "<h2>pacing (3x3 stats)</h2>" << std::endl;
  for(const auto *fa : s.attacks){
    if(!fast_attack_p(*fa)){
      continue;
    }
    bool soleatk = true;
    const attack *onlyc1;
    for(const auto *c1 : s.attacks){
      if(!charged_attack_p(*c1)){
        continue;
      }
      if(plus_attack_p(*c1)){
        if(isdigit(c1->name.back())){
          continue;
        }
      }
      onlyc1 = c1;
      for(auto c2 = s.attacks.rbegin() ; *c2 != c1 ; ++c2){
        if(!charged_attack_p(**c2)){
          continue;
        }
        if(plus_attack_p(**c2)){
          if(isdigit((*c2)->name.back())){
            continue;
          }
        }
        link_pacing_chart(fp, *fa, *c1, *c2);
        soleatk = false;
      }
    }
    if(soleatk){
      link_pacing_chart(fp, *fa, *onlyc1, nullptr);
    }
  }
  fp << "</div>" << std::endl;
}

// show, for each set of charged attack types, the [s]ARA and possible type effectiveness
void write_mon_apairs(std::ostream &fp, const species &s){
  fp << "<div id=\"asets\">";
  fp << "<h2>charged attack set effectiveness</h2>" << std::endl;
  std::vector<typeset> tsets;
  calcarass3x3(tsets, s);
  std::sort(tsets.begin(), tsets.end(), [=](const typeset &lhs, const typeset &rhs){
      auto lsara = lhs.sara;
      auto rsara = rhs.sara;
      if(lsara > rsara){
        return true;
      }else if(rsara > lsara){
        return false;
      }else if(lhs.ara > rhs.ara){
        return true;
      }else if(rhs.ara > lhs.ara){
        return false;
      }
      return false;
    });
  fp << "<table class=\"evenshade apairs\">" << std::endl;
  fp << "<tr><th>Set</th>";
  for(int i = -3 ; i < 3 ; ++i){
    fp << "<th>E<sub>" << i << "</sub></th>";
  }
  fp << "<th>ARA</th><th>sARA</th></tr>" << std::endl;
  for(const auto &t : tsets){
    t.emit(fp, true);
  }
  fp << "</table></div>" << std::endl;
}

static void emit_row_nx1(std::ostream &fp, const timetofirst &t){
  fp << "<tr>";
  fp << "<td>";
  fp << (t.turns - 1) / t.fa->animdur << "x ";
  attack_with_icon(fp, *t.s, t.fa, true, true);
  fp << " + ";
  html_type(fp, t.ca->type, true);
  fp << "&nbsp;";
  std::string prefix, suffix;
  emit_html_attack_fancy(fp, *t.s, t.ca, prefix, suffix, true, true);
  fp << "</td>";
  fp << "<td>" << t.turns << "</td>";
  fp << "<td>" << t.dam << "</td>";
  fp << "<td>";
  if(t.excesse){
    fp << t.excesse;
  }
  fp << "</td>";
  fp << "<td>" << t.dpt << "</td>";
  fp << "<td>" << (t.powercharged * 100 / t.dam) << "</td>";
  fp << "</tr>" << std::endl;
}

static void
write_mon_ttf_Nx1(std::ofstream &fp, const species &s){
  std::vector<timetofirst> ttfs;
  calctimetosNx1(ttfs, s, true);
  if(ttfs.size() == 0){
    return; // don't print empty table
  }
  std::sort(ttfs.begin(), ttfs.end());
  fp << "<table class=\"evenshade asequences\">" << std::endl;
  fp << "<tr><th>Attack sequence</th><th>Turns</th><th>Power</th><th><i>e</i></th><th>PPT</th><th>%c</th></tr>" << std::endl;
  for(const auto &t : ttfs){
    emit_row_nx1(fp, t);
  }
  fp << "</table>" << std::endl;
}

static void
write_mon_attacks_3x3(std::ofstream &fp, const species &s, const std::vector<const attack *> &atks){
  fp << "<div id=\"atks3x3\">";
  fp << "<h2>attacks (3x3 stats)</h2>" << std::endl;
  write_fattacks_3x3(fp, s, atks);
  write_cattacks_3x3(fp, s, atks);
  write_mon_ttf_3x3(fp, s);
  fp << "</div>" << std::endl;
}

// atks duplicates s.attacks, but we can rearrange (sort) it
static void
write_mon_attacks_nx1(std::ofstream &fp, const species &s, const std::vector<const attack *> &atks){
  fp << "<div id=\"atksNx1\">";
  fp << "<h2>attacks (Nx1 stats)</h2>" << std::endl;
  fp << "<table class=\"evenshade fastattacks\">" << std::endl;
  fp << "<tr><th>Attack</th><th>Turns</th><th>Power</th><th>Energy+</th><th>PPT</th><th>EPT</th></tr>" << std::endl;
  std::vector<const attack *> fattacks;
  for(const auto *a : atks){
    if(!fast_attack_p(*a)){
      continue;
    }
    fattacks.push_back(a);
  }
  std::sort(fattacks.begin(), fattacks.end(), [s](const attack *lhs, const attack *rhs){
        auto aratio = calc_eff_power_nx1(s, lhs) / lhs->animdur;
        auto bratio = calc_eff_power_nx1(s, rhs) / rhs->animdur;
        if(aratio > bratio){ return true; }
        else if(bratio > aratio){ return false; }
        auto ae = static_cast<float>(lhs->energyraid) / lhs->animdur;
        auto be = static_cast<float>(rhs->energyraid) / rhs->animdur;
        if(ae > be){ return true; }
        else if(be > ae){ return false; }
        return lhs->name < rhs->name;
      });
  for(const auto *a : fattacks){
    auto cpow = calc_eff_power_nx1(s, a);
    fp << "<tr>";
    fp << "<td>";
    html_type(fp, a->type, true);
    fp << "&nbsp;";
    std::string prefix, suffix;
    emit_html_attack_fancy(fp, s, a, prefix, suffix, true, true);
    fp << "</td>";
    fp << "<td>";
    if(a->animdur){
      fp << prefix << a->animdur << suffix;
    }
    fp << "</td>";
    fp << "<td>" << prefix << cpow << suffix << "</td>";
    fp << "<td>" << prefix << a->energyraid << suffix << "</td>";
    fp << "<td>" << prefix << (cpow / a->animdur) << suffix << "</td>";
    fp << "<td>" << prefix << (static_cast<float>(a->energyraid) / a->animdur) << suffix << "</td>";
    fp << "</tr>" << std::endl;
  }
  fp << "</table>" << std::endl;
  fp << "<table class=\"evenshade chargedattacks\">" << std::endl;
  fp << "<tr><th>Attack</th><th>Turns</th><th>Power</th><th>Energy-</th><th>PPT</th><th>PPE</th></tr>" << std::endl;
  std::vector<const attack *> cattacks;
  for(const auto a : atks){
    if(!charged_attack_p(*a)){
      continue;
    }
    cattacks.push_back(a);
  }
  std::sort(cattacks.begin(), cattacks.end(), [s](const attack *lhs, const attack *rhs){
        auto aratio = calc_eff_power_nx1(s, lhs) / lhs->animdur;
        auto bratio = calc_eff_power_nx1(s, rhs) / rhs->animdur;
        if(aratio > bratio){ return true; }
        else if(bratio > aratio){ return false; }
        auto ae = static_cast<float>(lhs->energyraid) / lhs->animdur;
        auto be = static_cast<float>(rhs->energyraid) / rhs->animdur;
        if(ae > be){ return true; }
        else if(be > ae){ return false; }
        return lhs->name < rhs->name;
      });
  for(const auto *a : cattacks){
    auto cpow = calc_eff_power_nx1(s, a);
    fp << "<tr>";
    fp << "<td>";
    html_type(fp, a->type, true);
    fp << "&nbsp;";
    std::string prefix, suffix;
    emit_html_attack_fancy(fp, s, a, prefix, suffix, true, true);
    fp << "</td>";
    fp << "<td>";
    if(a->animdur){
      fp << prefix << a->animdur << suffix;
    }
    fp << "</td>";
    fp << "<td>" << prefix << cpow << suffix << "</td>";
    fp << "<td>" << prefix << a->energyraid << suffix << "</td>";
    fp << "<td>" << prefix << (cpow / a->animdur) << suffix << "</td>";
    fp << "<td>" << prefix << (cpow / a->energyraid) << suffix << "</td>";
    fp << "</tr>" << std::endl;
  }
  fp << "</table>" << std::endl;
  write_mon_ttf_Nx1(fp, s);
  fp << "</div>" << std::endl;
}

static int
write_atk_effectiveness(std::ostream &fp, const species &s){
  fp << "<div id=\"atkeffectiveness\">" << std::endl;
  fp << "<h2>attack effectiveness</h2>" << std::endl;
  fp << "<table id=\"atkeffect\">" << std::endl;
  fp << "<tr>";
  for(int i = -3 ; i < 3 ; ++i){
    fp << "<th class=\"" << reversecss[i + 3] << "\">" << i << "</th>";
  }
  fp << "</tr>" << std::endl;
  fp << "<tr>";
  html_emit_effectiveness(fp, s.t1, s.t2);
  fp << "</tr>" << std::endl;
  fp << "<caption>dra: " << calc_dra(s.t1, s.t2) << "</caption>";
  fp << "</table>" << std::endl;
  fp << "</div>" << std::endl;
  return 0;
}

static int
write_stats(std::ostream &fp, const species &s){
  fp << "<div id=\"basics\">";
  fp << "Dex#: " << std::format("{:04d} ", s.idx) << "<br/>";
  fp << "Attack: " << s.atk << "<br/>";
  fp << "Defense: " << s.def << "<br/>";
  fp << "Stamina: " << s.sta << "<br/>";
  fp << "Max CP: " << s.maxcp() << "<br/>";
  fp << "Boosted: ";
  html_weather(fp, s.t1, s.t2, true);
  fp << "<br/>";
  fp << "Attack<sup>2</sup> / Bulk: " << (pow(s.atk, 2) / (s.def * s.sta)) << "<br/>";
  fp << "Catch reward: " << s.stardust_reward() << " SD<br/>";
  fp << "Second attack cost: ";
  if(multiple_charged_attacks(s)){
    fp << s.a2cost << " kSD<br/>";
    /*if(s.shadow){
      fp << " (" << s.a2cost * 6 / 5 << " kSD for Shadow)";
    }*/
  }else if(s.shadow){
    fp << s.a2cost * 6 / 5 << " kSD (Shadow only)<br/>";
  }else{
    fp << "n/a<br/>";
  }
  const auto *rstr = species::regionstr(s.monregion);
  if(!rstr){
    rstr = "Worldwide";
  }
  fp << "Location: " << rstr << "<br/>";
  if(s.shadow){
    fp << "Purification cost: " << purification_cost(s) << " kSD<br/>";
  }else{
    fp << "Shadow <i>not</i> available<br/>";
  }
  if(s.shiny){
    fp << "Shiny available<br/>";
  }else{
    fp << "Shiny <i>not</i> available<br/>";
  }
  if(s.dmax && s.dmax != GMAX_TIER){
    fp << "Dynamax available<br/>";
  }else{
    fp << "Dynamax <i>not</i> available<br/>";
  }
  if(s.tradable_p()){
    fp << "Tradable<br/>";
  }else{
    fp << "Cannot be traded<br/>";
  }
  const auto *cstr = s.categorystr();
  if(strcmp(cstr, "")){
    fp << cstr << "<br/>";
  }
  if(pvp_banned_p(s)){
    fp << "Not permitted in 3x3<br/>";
  }
  if(pve_banned_p(s)){
    fp << "Not permitted in Nx1<br/>";
  }
  fp << "</div>" << std::endl;
  return 0;
}

// get the geometry of the evolution from idx out. this is done recursively.
// if the idx has no evolutions in fam, the geometry is 1x1, the base case.
// otherwise, call on our immediate evolutions. our height is then the
// sum of evol_geom() called on each of our immediate evolutions (plus
// one if the number of immediate evolutions is even), and our length is
// the max of the lenghts, plus one.
static unsigned
evol_geom(const std::vector<const species*> fam, int idx, unsigned &length,
          unsigned x, unsigned y, unsigned &forkcolumn, unsigned &forkidx){
  // do we have any immediate evolutions? if not, we're terminal.
  const species &s = *fam[idx];
  length = 1;
  unsigned maxsublen = 0;
  int totsubheight = 0;
  int immediates = 0;
  // find our immediate evolutions, and recurse
  for(unsigned idx2 = idx + 1 ; idx2 < fam.size() ; ++idx2){
    if(fam[idx2]->from == s.name){
      if(immediates && !forkidx){
        forkidx = idx + 1;
        forkcolumn = x + 1;
      }
      ++immediates;
      unsigned sublen;
      auto subheight = evol_geom(fam, idx2, sublen, x + 1, y, forkcolumn, forkidx);
      if(sublen > maxsublen){
        maxsublen = sublen;
      }
      y += subheight;
      totsubheight += subheight;
    }
  }
  length = maxsublen + 1;
  if(totsubheight == 0 || (immediates % 2 == 0)){
    ++totsubheight;
  }
  return totsubheight;
}

// return the number of rows to represent this family's complete evolution
static unsigned
family_geom(const std::vector<const species*> fam, unsigned &length,
            unsigned &forkcolumn, unsigned &forkidx){
  forkcolumn = forkidx = 0;
  auto r = evol_geom(fam, 0, length, 0, 0, forkcolumn, forkidx);
  return r;
}

static void
emit_evol_cost(std::ostream &fp, const species &s){
  auto cost = evolcost(s);
  const auto *needs = species::evolitemstr(s.evolitem);
  if(cost){
    fp << "<br/><i>" << cost << " Candy";
    if(strlen(needs)){
      fp << ", " << needs;
    }
    if(s.evolkm){
      fp << ", walk " << s.evolkm << " km";
    }
    fp << "</i>";
  }else if(strlen(needs)){ // needed for mega rayquaza
    fp << "<br/><i>" << needs;
    if(s.evolkm){
      fp << ", walk " << s.evolkm << " km";
    }
    fp << "</i>";
  }else if(s.evolkm){
    fp << "<br/><i>walk " << s.evolkm << " km</i>";
  }
}

// there are only four table geometries (currently):
//  a) eevee has eight evolutions (9 rows, 2 columns)
//  b) one path splits into two (3 rows, n columns) -- charizard, mewtwo
//  c) one path splits into three (3 rows, n columns) -- tyrogue, applin
//  d) single path (1 row, n columns)
// the family always starts in the middle row (1, 2, or 5) in the
// first column. this is all very fragile, and will have to change
// to accommodate any new table conformations.
// forkcolumn (0-indexed) is the column following forkbase, 0 if there is no fork
static void
emit_evol(std::ostream &fp, const std::string &us, const species &s){
  if(us == s.name){
    fp << "<b>" << s.name << "</b>";
  }else{
    link_to_name(fp, s.name);
  }
  emit_evol_cost(fp, s);
}

struct evolpoint {
  const species *s;
  int col;
  int y;

  friend bool operator<(const evolpoint &lhs, const evolpoint &rhs){
    if(lhs.col < rhs.col){
      return true;
    }else if(rhs.col < lhs.col){
      return false;
    }else if(lhs.y < rhs.y){
      return true;
    }
    return false;
  }
};

// emit a cell or two (a single form) of the evol grid
// forkidx is how far we are along among members following a fork
// famidx is how far along we are among members up to a fork
void emit_evol_cell(std::ostream &fp, const std::string &us,
                    const std::vector<const species*> fam,
                    unsigned rows, unsigned forkcolumn,
                    unsigned &forkidx, unsigned &famidx,
                    unsigned y, unsigned x,
                    const std::string *&prev){
  const auto midrow = rows / 2;
  std::string arrow;
  fp << "<td>"; // we must have a td for each cell
  if(y != midrow){ // rows off the main path, implies a fork
    if(x == forkcolumn){
      if(y < midrow){
        if(bidirectional_evol_p(*fam[forkidx])){
          arrow = "⤢ ";
        }else{
          arrow = "↗ ";
        }
      }else{
        if(bidirectional_evol_p(*fam[forkidx])){
          arrow = "⤡ ";
        }else{
          arrow = "↘ ";
        }
      }
      fp << arrow << "</td><td>";
      emit_evol(fp, us, *fam[forkidx]);
      prev = &fam[forkidx++]->name;
    }else if(x > forkcolumn){
      if(forkidx < fam.size()){
        if(fam[forkidx]->from == *prev){
          if(bidirectional_evol_p(*fam[forkidx])){
            arrow = "↔ ";
          }else{
            arrow = "→ ";
          }
          fp << arrow << "</td><td>";
          emit_evol(fp, us, *fam[forkidx]);
          prev = &fam[forkidx++]->name;
        }
      }
    }else if(x > 0){
      fp << "</td><td>";
    }
  }else{ // main path
    // on the central row, we only want the forms up to a fork, and a single
    // evolution line iff there are an odd number of total immediate
    // evolutions of the fork point.
    if(!forkidx || famidx < forkcolumn){
      if(x > 0){
        if(bidirectional_evol_p(*fam[famidx])){
          arrow = "↔ ";
        }else{
          arrow = "→ ";
        }
        fp << arrow << "</td><td>";
      }
      emit_evol(fp, us, *fam[famidx]);
      prev = &fam[famidx++]->name;
    }else{
      // find the number of immediate successors of prev remaining
      int successors = 0;
      for(unsigned sidx = forkcolumn ; sidx < fam.size() ; ++sidx){
        if(fam[sidx]->from == fam[famidx - 1]->name){
          ++successors;
        }
      }
      if(successors % 2){
        if(fam[forkidx]->from == *prev){
          if(bidirectional_evol_p(*fam[forkidx])){
            arrow = "↔ ";
          }else{
            arrow = "→ ";
          }
          fp << arrow << "</td><td>";
          emit_evol(fp, us, *fam[forkidx]);
          prev = &fam[forkidx++]->name;
        }
      }
    }
  }
  fp << "</td>";
}

static void
emit_evol_table(std::ostream &fp, const std::string &us,
                const std::vector<const species*> fam,
                unsigned rows, unsigned length,
                unsigned forkcolumn, unsigned forkidx){
  unsigned famidx = 0;
  const std::string *prev = nullptr;
  for(unsigned y = 0 ; y < rows ; ++y){
    fp << "<tr>";
    // length isn't the actual number of cells, but rather the logical length.
    // we use cells arbitrarily to force proper alignment.
    for(unsigned x = 0 ; x < length ; ++x){
      emit_evol_cell(fp, us, fam, rows, forkcolumn, forkidx, famidx, y, x, prev);
    }
    fp << "</tr>" << std::endl;
  }
}

static void
write_evol(std::ostream &fp, const species &s){
  fp << "<div id=\"transitions\">";
  const auto famname = candy_name(s.name);
  fp << "<h2>" << famname << " family</h2>" << std::endl;
  const auto *base = s.base_evolution();
  std::forward_list<species> store;
  std::vector<const species*> fam;
  get_family(*base, fam, store);
  unsigned length;
  unsigned forkcolumn, forkidx;
  auto rows = family_geom(fam, length, forkcolumn, forkidx);
  fp << "<table id=\"evoltable\">" << std::endl;
  emit_evol_table(fp, s.name, fam, rows, length, forkcolumn, forkidx);
  std::vector<const species *> sibs;
  get_siblings(s, sibs);
  for(const auto sib : sibs){
    fam.clear();
    get_family(*sib, fam, store);
    rows = family_geom(fam, length, forkcolumn, forkidx);
    emit_evol_table(fp, s.name, fam, rows, length, forkcolumn, forkidx);
  }
  fp << "</table>" << std::endl;
  fp << "</div>" << std::endl;
}

static void
write_counters(std::ostream &fp, const species &s){
  fp << "<div id=\"counterssec\">";
  fp << "<h2>counters</h2>" << std::endl;
  fp << "<div id=\"countersgrid\">";
  fp << "<div>";
  fp << "<h3>best Max attackers</h3>" << std::endl;
  max_counters(fp, s, true);
  fp << "</div><div>";
  if(has_max_attack(s)){
    fp << "<h3>best Max tanks</h3>" << std::endl;
    max_tank_counters(fp, s, true);
    fp << "</div><div>";
  }
  fp << "<h3>best raid counters</h3>" << std::endl;
  raid_counters(fp, s, true);
  // FIXME do we want counters for each league?
  fp << "</div></div></div>" << std::endl;
}

static void
write_unique_mechanics(std::ostream &fp, const species &s){
  auto mech = unique_mechanics(s.name);
  if(mech.empty()){
    return;
  }
  fp << "<div id=\"mechanics\">";
  fp << "<h2>unique mechanics</h2>" << std::endl;
  fp << "<p>" << mech << "</p>";
  const auto bforms = battle_forms(s);
  if(bforms.size()){
    fp << "<ul class=\"gridimg\">";
    for(const auto &b : bforms){
      std::string encname;
      encode_name(b, encname); // do *not* use URI encoding
      fp << "<li><figure>";
      fp << "<img class=\"sprite\" src=\"../images/mon/" << encname << ".png\" width=\"50%\" alt=\"" << b << "\"/>";
      fp << "<figcaption>" << b << "</figcaption>";
      fp << "</figure></li>";
    }
    fp << "</ul>";
  }
  fp << "</div>" << std::endl;
}

// <style> section (css) to be inserted into the header
std::string styling(void){
  return "<style>"
"div#countersgrid { max-width: 95%; display: grid; grid-template-columns: repeat(auto-fit, minmax(35em, 1fr)); gap: 1px; }"
"table.counters tr>:nth-child(1) { text-align: center; }"
"table.counters tr>:nth-child(2) { text-align: left; }"
"table.counters tr>:nth-child(3) { text-align: left; padding: 0 0 0 1em; }"
"table.counters tr>:nth-child(n+4) { text-align: right; padding: 0 0 0 1em; }"
"table.fastattacks, table.chargedattacks, table.asequences, table.apairs { margin: 1em 0 0 0; background-color: white; }"
"table.fastattacks tr>:nth-child(1) { text-align: left; }"
"table.chargedattacks tr>:nth-child(1) { text-align: left; }"
"table.asequences tr>:nth-child(1) { text-align: left; }"
"table.asequences tr>:nth-child(n+2) { text-align: right; padding: 0 0 0 1em; }"
"table.apairs tr>:nth-child(1) { text-align: center; }"
"table.apairs tr>:nth-child(n+2) { text-align: right; padding: 0 0 0 1em; }"
"table.fastattacks tr>:nth-child(n+2) { text-align: right; padding: 0 0 0 1em; }"
"table.chargedattacks tr>:nth-child(n+2) { text-align: right; padding: 0 0 0 1em; }"
"table.monleaguestats { margin: 0 0 1em 0; }"
".monleaguestats tr>:nth-child(n+2) { text-align: right; padding: 0 0 0 1em; }"
"div#atks { display: grid; grid-template-columns: repeat(auto-fit, minmax(20em, 1fr)) ; row-gap: 0px; overflow: hidden; }"
/* overflow: hidden is necessary to eliminate blank space between these divs */
"div#atks3x3 { max-width: fit-content; display: grid; background-color: rgba(255, 255, 208, 0.25); overflow: hidden; }"
"div#atksNx1 { max-width: fit-content; display: grid; background-color: rgba(208, 255, 255, 0.25); overflow: hidden; }"
"div#asets { background-color: rgba(255, 208, 255, 0.25); overflow: hidden; }"
"div.glivs { background-color: rgba(208, 255, 208, 0.25); overflow: hidden; }"
"div.ulivs { background-color: rgba(208, 208, 255, 0.25); overflow: hidden; }"
"div.mlivs { background-color: rgba(255, 208, 208, 0.25); overflow: hidden; }"
"figure.pacingchart { margin: 2em 0 0 0; }"
"img.pacingchart { max-width: 100%; height: auto; margin: 0 auto 0 auto; display: block; }"
"</style>";
}

static int
write_mon_page(const species &s){
  std::cerr << "Writing #" << s.idx << " " << s.name << "..." << std::endl;
  std::string encname;
  encode_name(s.name, encname); // do *not* use URI encoding
  std::ofstream fp(encname + ".html");
  if(!fp.is_open()){
    std::cerr << "error opening " << encname << ".html for writing" << std::endl;
    return -1;
  }
  fp << std::setprecision(3);
  std::string script;
  if(!pvp_banned_p(s)){
    // FIXME strip leading GMax!
    std::ostringstream encfamss;
    encode_name_uri(encfamss, s.base_evolution()->name);
    const auto encfam = encfamss.str();
    script = ivsearchscript(&encfam);
  }
  script += styling();
  write_header(fp, s.name + " in Pokémon GO", script, 1, s.name);
  fp << "<div id=\"monheader\">";
  std::ostringstream encuri;
  encode_name_uri(encuri, encname);
  fp << "<img class=\"sprite\" src=\"../images/mon/" << encuri.str() << ".png\" width=\"512\" alt=\"" << s.name << "\"/>" << std::endl;
  fp << "<h1 id=\"monname\">" << s.name << "<br/>";
  html_types(fp, s.t1, s.t2, true);
  fp << "</h1></div>" << std::endl;
  write_stats(fp, s);
  write_evol(fp, s);
  write_unique_mechanics(fp, s);
  write_atk_effectiveness(fp, s);
  std::vector<const attack *> atks(s.attacks);
  if(s.shadow){
    atks.emplace_back(&ATK_Return);
  }
  fp << "<div id=\"atks\">";
  if(!pvp_banned_p(s)){
    write_mon_attacks_3x3(fp, s, atks);
  }
  if(!pve_banned_p(s)){
    write_mon_attacks_nx1(fp, s, atks);
  }
  fp << "</div>";
  write_mon_apairs(fp, s);
  if(!pvp_banned_p(s)){
    write_iv_tables(fp, s);
  }
  if(!pve_banned_p(s)){
    write_counters(fp, s);
  }
  if(!pvp_banned_p(s)){
    write_pacing_charts(fp, s);
  }
  write_footer_and_close(fp, true);
  for(const auto &m : s.mforms){
    species smeg{&s, m};
    std::forward_list<attack> store;
    smeg.expand_plus_atk(store);
    if(write_mon_page(smeg)){
      return -1;
    }
  }
  // we *do* write a page for each gmax form, even though they're battle-only
  const auto *g = lookup_gmax_attack(s);
  if(g){
    write_mon_page({&s, *g});
  }
  return 0;
}

static int
write_summary(std::ostream &fp, const species &s){
  fp << "<tr>";
  fp << "<td>" << std::format("{:04d}", s.idx) << "</td><td>";
  // we do *not* use species_with_icons() or html_types() because we do not
  // want a space between the icons. instead, let them bunch atop one another.
  html_type(fp, s.t1, true);
  if(s.t2 != TYPECOUNT){
    fp << "<br/>";
    html_type(fp, s.t2, true);
  }
  fp << "</td><td>";
  fp << "<a href=\"";
  encode_name_uri(fp, s.name);
  fp << ".html\">" << s.name << "</a>";
  fp << "</td>";
  fp << "<td>";
  if(s.shiny){
    fp << "✓";
  }
  fp << "</td>";
  fp << "<td>";
  if(s.shadow){
    fp << "✓";
  }
  fp << "</td>";
  fp << "<td>";
  if(s.dmax && s.dmax < GMAX_TIER){
    fp << "✓";
  }
  fp << "</td>";
  fp << "<td><a href=\"";
  encode_name_uri(fp, s.name);
  fp << ".html\"><img loading=\"lazy\" src=\"../images/mon/";
  encode_name_uri(fp, s.name);
  fp << ".png\" height=\"64\" width=\"64\" alt=\"" << s.name << "\"/></a></td>";
  fp << "</tr>" << std::endl;
  for(const auto &m : s.mforms){
    write_summary(fp, {&s, m});
  }
  // gmax is a battle-only form. don't list them.
  return 0;
}

static int
write_family_ivpages(const species &base){
  std::string encname;
  encode_name(base.name, encname); // not a URI -- filesystem path
  std::string dir = encname + "-family/";
  if(mkdir(dir.c_str(), 0755) < 0 && errno != EEXIST){
    std::cerr << "mkdir failed for " << dir << std::endl;
    return -1;
  }
  return write_family_iv_pages(base, dir);
}

// assume we're in the target directory
static int
write_index(bool dofamilyivs){
  std::ofstream fp("index.html");
  if(!fp.is_open()){
    std::cerr << "error opening index.html for writing" << std::endl;
    return -1;
  }
  const std::string style =
    "<style>"
    "#allforms {text-align: center; }"
    "#allforms tr>:nth-child(1) { text-align: left; font-size: large; }"
    "#allforms tr>:nth-child(3) { text-align: left; font-size: large; }"
    "#allforms tr>:nth-child(7) { font-size: large; }" // so all header text is the same size
    "</style>";
  write_header(fp, "Pokémon GO forms", style, 1, "");
  fp << "<p class=\"intro\">The following forms are available in Pokémon GO. ";
  fp << "Functionally equivalent forms are not distinguished. ";
  fp << "Battle-only forms are not listed.</p>" << std::endl;
  fp << "<table id=\"allforms\">" << std::endl;
  fp << "<tr><th>Dex#</th><th/><th>Form</th><th>";
  fp << "<img src=\"../images/shiny.png\" class=\"icon\" alt=\"Shiny\"/>";
  fp << "</th><th>";
  fp << "<img src=\"../images/shadow.png\" class=\"icon\" alt=\"Shadow\"/>";
  fp << "</th><th>";
  fp << "<img src=\"../images/dynamax.png\" class=\"icon\" alt=\"Dynamax\"/>";
  fp << "</th><th>Sprite</th></tr>" << std::endl;
  for(auto s = species_begin() ; s != species_end() ; ++s){
    if(write_summary(fp, *s)){
      return -1;
    }
    if(write_mon_page(*s)){
      return -1;
    }
    if(dofamilyivs){
      if(s->from.empty()){
        if(!pvp_banned_p(*s)){
          if(write_family_ivpages(*s)){
            return -1;
          }
        }
      }
    }
  }
  fp << "</table>" << std::endl;
  write_footer_and_close(fp, true);
  return 0;
}

static void
usage(const char *argv0, int ret){
  std::cerr << "usage: " << argv0 << " targetdir [-f]" << std::endl;
  std::cerr << " -f: rebuild family IV pages" << std::endl;
  exit(ret);
}

// generate a directory full of species pages, overwriting any that exist.
// an index.html is also generated.
int main(int argc, const char **argv){
  bool dofamilyivs = false;
  if(argc < 2 || argc > 4){
    usage(argv[0], EXIT_FAILURE);
  }
  if(argc == 3){
    if(strcmp(argv[2], "-f") && strcmp(argv[1], "-f")){
      usage(argv[0], EXIT_FAILURE);
    }
    dofamilyivs = true;
  }
  if(chdir(argv[1])){
    std::cerr << "error changing directory to " << argv[1] << ": " << strerror(errno) << std::endl;
    usage(argv[0], EXIT_FAILURE);
  }
  if(write_index(dofamilyivs)){
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
