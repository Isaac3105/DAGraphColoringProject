#include "Parser.h"
#include "Builder.h"
#include "../lib/Data.h"
#include <algorithm>
#include <iostream>
#include <map>

static void rebuildGraph() {
  Data::dictLinha.clear();
  for (web& w : Data::listWebs) {
    for (int line : w.allLines) Data::dictLinha[line].push_back(w);
  }
  Data::listEdges.clear();
  for (const auto& p : Data::dictLinha) {
    int line = p.first;
    const auto& lineWebs = p.second;
    for (size_t i = 0; i < lineWebs.size(); i++) {
      for (size_t j = i + 1; j < lineWebs.size(); j++) {
        web web1 = lineWebs[i];
        web web2 = lineWebs[j];
        if (!((web1.startLine.count(line) && web2.endLine.count(line)) ||
              (web1.endLine.count(line) && web2.startLine.count(line)))) {
          Data::listEdges[web1].insert(web2);
          Data::listEdges[web2].insert(web1);
        }
      }
    }
  }
  delete Data::g;
  Data::g = new Graph<int>();
  for (web& w : Data::listWebs) Data::g->addVertex(w.id);
  for (const auto& p : Data::listEdges) {
    for (const web& w : p.second) Data::g->addEdge(p.first.id, w.id, 0);
  }
}

static void printDist(int iter) {
  std::map<int, int> dist;
  for (const auto& w : Data::listWebs) dist[static_cast<int>(w.allLines.size())]++;
  std::cout << "iter " << iter << " total=" << Data::listWebs.size() << " dist:";
  for (const auto& p : dist) std::cout << " " << p.first << "->" << p.second;
  std::cout << "\n";
}

// Aplica um split force igual ao Runner (retorna left/right sizes, ou -1 se 1 linha)
static int applyForceSplit(web& curWeb, int& leftN, int& rightN) {
  if (curWeb.allLines.size() == 1) return 2;

  std::map<int, int> linesAdj;
  int curSum = 0;
  int maxId = 0;
  for (const web& w : Data::listWebs) maxId = std::max(maxId, w.id);
  std::vector<bool> seen(maxId + 1, false);
  int lastSeen = -1;
  for (int l : curWeb.allLines) {
    for (const web& w : Data::dictLinha[l]) {
      if (curWeb.id != w.id) {
        if (seen[w.id] && w.id == lastSeen) continue;
        else {
          curSum++;
          seen[w.id] = true;
          lastSeen = w.id;
        }
      }
    }
    for (int i = static_cast<int>(Data::dictLinha[l].size()) - 1; i >= 0; i--) {
      web w = Data::dictLinha[l][i];
      if (curWeb.id != w.id) {
        if (seen[w.id] && w.id == lastSeen) continue;
        else if (seen[w.id] && w.id != lastSeen) {
        } else {
          curSum++;
          seen[w.id] = true;
          lastSeen = w.id;
        }
      }
    }
    linesAdj[l] = curSum;
  }
  int splittingLine = -1;
  for (int l : curWeb.allLines) {
    if (linesAdj[l] * 2 <= curSum) splittingLine = l;
  }

  web wLeft, wRight;
  for (const web& w : Data::listWebs) maxId = std::max(maxId, w.id);
  wLeft = {maxId + 1, curWeb.varName, {}, {}, {}};
  wRight = {maxId + 2, curWeb.varName, {}, {}, {}};

  for (int l : curWeb.allLines) {
    if (l <= splittingLine) {
      wLeft.allLines.insert(l);
      if (curWeb.startLine.count(l)) wLeft.startLine.insert(l);
      if (curWeb.endLine.count(l)) wLeft.endLine.insert(l);
    } else {
      wRight.allLines.insert(l);
      if (curWeb.startLine.count(l)) wRight.startLine.insert(l);
      if (curWeb.endLine.count(l)) wRight.endLine.insert(l);
    }
  }
  leftN = static_cast<int>(wLeft.allLines.size());
  rightN = static_cast<int>(wRight.allLines.size());

  for (size_t i = 0; i < Data::listWebs.size(); i++) {
    if (Data::listWebs[i].id == curWeb.id) {
      Data::listWebs.erase(Data::listWebs.begin() + static_cast<long>(i));
      break;
    }
  }
  Data::listWebs.push_back(wLeft);
  Data::listWebs.push_back(wRight);
  rebuildGraph();
  return 0;
}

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

  printDist(0);

  for (int iter = 1; iter <= 25; iter++) {
    // escolhe maior grau (como sortNodes + primeiro que faz split com sucesso ~ maior grau)
    web* target = nullptr;
    int maxDeg = -1;
    for (web& w : Data::listWebs) {
      auto v = Data::g->findVertex(w.id);
      int d = v ? static_cast<int>(v->getAdj().size()) : 0;
      if (d > maxDeg) {
        maxDeg = d;
        target = &w;
      }
    }
    int leftN, rightN;
    int ret = applyForceSplit(*target, leftN, rightN);
    if (ret == 2) {
      std::cout << "  -> ret 2 (1 linha) em id" << target->id << "\n";
      break;
    }
    std::cout << "  split id" << target->id << " n=" << target->allLines.size()
              << " -> left=" << leftN << " right=" << rightN << "\n";
    printDist(iter);
  }
  return 0;
}
