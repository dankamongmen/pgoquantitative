#include "html.h"
#include <algorithm>
#include <unistd.h>

static unsigned
fast_attacks_req(int energy, const attack *a, const attack *ca){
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

static int
open_sim_output(const attack *fa, const attack *c1, const attack *c2,
                const attack *c3, std::ofstream &fout, std::string &fname){
  std::string faname, c1name, c2name, c3name;
  encode_name(fa->name, faname);
  encode_name(c1->name, c1name);
  fname = faname + "-" + c1name;
  if(c2){
    encode_name(c2->name, c2name);
    fname += "-" + c2name;
    if(c3){
      encode_name(c3->name, c3name);
      fname += "-" + c3name;
    }
  }
  fout.open(fname, std::ofstream::out);
  if(fout.rdstate() & std::ofstream::failbit){
    std::cerr << "error opening " << fname << std::endl;
    return -1;
  }
  return 0;
}

// FIXME add support for c3
static void
dump_sim(std::ostream &fp, const attack *fa, const std::vector<int> &mods,
         const attack *c1, const attack *c2, const attack *c3){
  fp << "digraph {" << std::endl;
  fp << "rankdir=LR" << std::endl;
  // node and edge defaults
  fp << "node [shape=box,fontname=\"sans-serif\"]" << std::endl;
  fp << "edge [fontname=\"sans-serif\"]" << std::endl;
  for(auto i : mods){
    // i is outstanding energy. 0 is starting node.
    fp << "node" << i << " [ label=<" << i << " energy>";
    if(i == 0){
      fp << ", peripheries=2";
    }
    fp << " ]" << std::endl;
    // from each node, we need one or two/three edges.
    auto fn1 = fast_attacks_req(i, fa, c1);
    int mod1 = i + fn1 * fa->energytrain + c1->energytrain;
    if(c2){
      auto fn2 = fast_attacks_req(i, fa, c2);
      int mod2 = i + fn2 * fa->energytrain + c2->energytrain;
      if(c3){
        auto fn3 = fast_attacks_req(i, fa, c3);
        int mod3 = i + fn3 * fa->energytrain + c3->energytrain;
        if(mod1 != mod2 || fn1 != fn2 || mod1 != mod3 || fn1 != fn3){
          fp << "node" << i << " -> node" << mod1 << " [ color=\"";
          fp << "green";
          fp << "\" fontcolor=\"green\" label=\"" << fn1 << "/" << c1->name << "\" ] " << std::endl;
          fp << "node" << i << " -> node" << mod2 << " [ color=\"";
          fp << "purple";
          fp << "\" fontcolor=\"purple\" label=\"" << fn2 << "/" << c2->name << "\" ] " << std::endl;
          fp << "node" << i << " -> node" << mod3 << " [ color=\"";
          fp << "crimson";
          fp << "\" fontcolor=\"crimson\" label=\"" << fn3 << "/" << c3->name << "\" ] " << std::endl;
        }else{ // we're all going to the same place, with the same number of fast moves
          fp << "node" << i << " -> node" << mod1 << " [ color=\"black\" ";
          fp << "label=\"" << fn1 << "/*\" ] " << std::endl;
        }
      }else{ // two charged moves
        if(mod1 != mod2 || fn1 != fn2){ // we're going to different places
          fp << "node" << i << " -> node" << mod1 << " [ color=\"";
          fp << "green";
          fp << "\" fontcolor=\"green\" label=\"" << fn1 << "/" << c1->name << "\" ] " << std::endl;
          fp << "node" << i << " -> node" << mod2 << " [ color=\"";
          fp << "purple";
          fp << "\" fontcolor=\"purple\" label=\"" << fn2 << "/" << c2->name << "\" ] " << std::endl;
        }else{ // we're going to the same place, with the same number of fast moves
          fp << "node" << i << " -> node" << mod1 << " [ color=\"black\" ";
          fp << "label=\"" << fn1 << "/*\" ] " << std::endl;
        }
      }
    }else{ // we only have one charged attack
      fp << "node" << i << " -> node" << mod1 << " [ color=\"black\" ";
      fp << "label=\"" << fn1 << "/*\" ] " << std::endl;
    }
  }
  fp << "}" << std::endl;
}

// all we need to know is which moduli we can reach. each modulus can be
// considered a different node, and we can build to either charged move from
// any node.
static void
sim_pacing(std::vector<int> &mods, const attack *a, const attack *c1,
           const attack *c2, const attack *c3){
  const int incoming = mods.back();
  int energy = incoming;
  auto cf = fast_attacks_req(energy, a, c1);
  energy += cf * a->energytrain;
  energy += c1->energytrain;
  if(!std::ranges::contains(mods, energy)){
    mods.push_back(energy);
    sim_pacing(mods, a, c1, c2, c3);
  }
  if(c2){
    energy = incoming;
    cf = fast_attacks_req(energy, a, c2);
    energy += cf * a->energytrain;
    energy += c2->energytrain;
    if(!std::ranges::contains(mods, energy)){
      mods.push_back(energy);
      sim_pacing(mods, a, c1, c2, c3);
    }
    if(c3){
      energy = incoming;
      cf = fast_attacks_req(energy, a, c3);
      energy += cf * a->energytrain;
      energy += c3->energytrain;
      if(!std::ranges::contains(mods, energy)){
        mods.push_back(energy);
        sim_pacing(mods, a, c1, c2, c3);
      }
    }
  }
}

static void
pacing(const attack *a, const attack *c1, const attack *c2, const attack *c3){
  std::vector<int> mods{0};
  sim_pacing(mods, a, c1, c2, c3);
  std::ofstream fout;
  std::string fname; // should probably use tmpfile
  if(open_sim_output(a, c1, c2, c3, fout, fname)){
    throw std::exception();
  }
  dump_sim(fout, a, mods, c1, c2, c3);
  fout.close();
  if(fout.rdstate() & std::ofstream::failbit){
    std::cerr << "error closing sim output" << std::endl;
    throw std::exception();
  }
  std::string fname2 = fname + ".svg";
  std::string gv = "dot -Tsvg " + fname + " > " + fname2;
  if(system(gv.c_str())){
    std::cerr << "neato failed for " << fname << std::endl;
    throw std::exception();
  }
  if(unlink(fname.c_str())){
    std::cerr << "error removing " << fname << std::endl;
    throw std::exception();
  }
}

[[noreturn]] static void
usage(const char *argv0){
  std::cerr << "usage: " << argv0 << " fast charged [charged]" << std::endl;
  exit(EXIT_FAILURE);
}

// dump dot files showing pacing for an attack duo or trio
int main(int argc, const char **argv){
  if(argc < 3 || argc > 5){
    usage(argv[0]);
  }
  const auto *fa = lookup_attack(argv[1]);
  if(!fa || !fast_attack_p(*fa)){
    std::cerr << "invalid fast attack: " << argv[1] << std::endl;
    usage(argv[0]);
  }
  const auto *ca1 = lookup_attack(argv[2]);
  if(!ca1 || !charged_attack_p(*ca1)){
    std::cerr << "invalid charged attack: " << argv[2] << std::endl;
    usage(argv[0]);
  }
  const attack *ca2 = nullptr;
  const attack *ca3 = nullptr;
  if(argv[3]){
    ca2 = lookup_attack(argv[3]);
    if(!ca2 || !charged_attack_p(*ca2)){
      std::cerr << "invalid charged attack: " << argv[3] << std::endl;
      usage(argv[0]);
    }
    if(argv[4]){
      ca3 = lookup_attack(argv[4]);
      if(!ca3 || !charged_attack_p(*ca3)){
        std::cerr << "invalid charged attack: " << argv[4] << std::endl;
        usage(argv[0]);
      }
    }
  }
  pacing(fa, ca1, ca2, ca3);
  return EXIT_SUCCESS;
}
