#include "Parser.h"
#include "Builder.h"
#include "../lib/Data.h"
#include <iostream>
#include <map>
#include <set>

int main() {
  Data::listLiveRanges = {};
  Data::listWebs = {};
  Data::listEdges = {};
  Data::dictLinha = {};
  Data::g = new Graph<int>();
  Parser p;
  Builder b;
  p.readRanges("datasets/splitting/ranges/ranges4.txt");
  b.webBuilder();
  b.edgeBuilder();
  b.graphBuilder();

  std::cout << "=== Webs iniciais ===\n";
  for (auto& w : Data::listWebs) {
    std::cout << "id=" << w.id << " var=" << w.varName << " lines=";
    for (int l : w.allLines) std::cout << l << " ";
    std::cout << " grau=" << Data::g->findVertex(w.id)->getAdj().size() << "\n";
  }

  std::cout << "\n=== Max clique por linha (webs simultaneas) ===\n";
  for (auto& pr : Data::dictLinha) {
    std::cout << "linha " << pr.first << ": ";
    for (auto& w : pr.second) std::cout << w.varName << "(id" << w.id << ") ";
    std::cout << " (" << pr.second.size() << " webs)\n";
  }

  return 0;
}
