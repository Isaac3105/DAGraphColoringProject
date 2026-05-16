// Linha temporal do bloco splitting (ranges4 + 2 registos) — espelha Runner.cpp
#include "Parser.h"
#include "Builder.h"
#include "../lib/Data.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <sstream>

static web findWeb(int id) {
  for (auto& w : Data::listWebs)
    if (w.id == id) return w;
  return {};
}

static int peekSplit(int webId, bool force, int& outLeft, int& outRight, int& splitLine) {
  web curWeb = findWeb(webId);
  int n = static_cast<int>(curWeb.allLines.size());
  if (n <= 1) return 2;

  std::map<int, int> linesAdj;
  int curSum = 0;
  int maxIdTemp = 0;
  for (web w : Data::listWebs) maxIdTemp = std::max(maxIdTemp, w.id);
  std::vector<bool> seen(maxIdTemp + 1, false);
  int lastSeen = -1;
  for (int l : curWeb.allLines) {
    for (web w : Data::dictLinha[l]) {
      if (curWeb.id != w.id) {
        if (seen[w.id] && w.id == lastSeen) continue;
        else if (seen[w.id] && w.id != lastSeen && !force) return 1;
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
  splitLine = -1;
  for (int l : curWeb.allLines) {
    if (linesAdj[l] * 2 <= curSum) splitLine = l;
  }
  outLeft = 0;
  outRight = 0;
  for (int l : curWeb.allLines) {
    if (l <= splitLine)
      outLeft++;
    else
      outRight++;
  }
  return 0;
}

static int applySplit(int webId, bool force) {
  Vertex<int>* node = Data::g->findVertex(webId);
  if (!node) return -1;
  web curWeb = findWeb(webId);
  if (curWeb.allLines.size() <= 1) return 2;

  std::map<int, int> linesAdj;
  int curSum = 0;
  int maxIdTemp = 0;
  for (web w : Data::listWebs) maxIdTemp = std::max(maxIdTemp, w.id);
  std::vector<bool> seen(maxIdTemp + 1, false);
  int lastSeen = -1;
  for (int l : curWeb.allLines) {
    for (web w : Data::dictLinha[l]) {
      if (curWeb.id != w.id) {
        if (seen[w.id] && w.id == lastSeen) continue;
        else if (seen[w.id] && w.id != lastSeen && !force) return 1;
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

  int maxId = -1;
  for (web w : Data::listWebs) maxId = std::max(maxId, w.id);
  web wLeft = {maxId + 1, curWeb.varName, {}, {}, {}};
  web wRight = {maxId + 2, curWeb.varName, {}, {}, {}};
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
  for (size_t i = 0; i < Data::listWebs.size(); i++) {
    if (Data::listWebs[i].id == curWeb.id) {
      Data::listWebs.erase(Data::listWebs.begin() + static_cast<long>(i));
      break;
    }
  }
  Data::listWebs.push_back(wLeft);
  Data::listWebs.push_back(wRight);

  Data::dictLinha.clear();
  for (web& w : Data::listWebs) {
    for (int line : w.allLines) Data::dictLinha[line].push_back(w);
  }
  Data::listEdges.clear();
  for (const auto& p : Data::dictLinha) {
    int line = p.first;
    const auto& lw = p.second;
    for (size_t i = 0; i < lw.size(); i++) {
      for (size_t j = i + 1; j < lw.size(); j++) {
        web web1 = lw[i];
        web web2 = lw[j];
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
  return 0;
}

static std::map<Vertex<int>*, int> degrees() {
  std::map<Vertex<int>*, int> d;
  for (auto v : Data::g->getVertexSet()) d[v] = static_cast<int>(v->getAdj().size());
  return d;
}

static void printWebs() {
  std::map<int, int> h;
  for (auto& w : Data::listWebs) h[static_cast<int>(w.allLines.size())]++;
  std::cout << "    [" << Data::listWebs.size() << " webs] hist:";
  for (auto& p : h) std::cout << " " << p.first << "L×" << p.second;
  std::cout << "\n";
  auto d = degrees();
  for (auto& w : Data::listWebs) {
    auto v = Data::g->findVertex(w.id);
    int gr = v ? d[v] : -1;
    std::cout << "      " << w.varName << "#" << w.id << " " << w.allLines.size() << "L grau="
              << gr << "\n";
  }
}

static const char* retStr(int r) {
  switch (r) {
  case 0: return "0 ✓ split aplicavel";
  case 1: return "1 ✗ padrao interferencia";
  case 2: return "2 ✗ <=1 linha (run deveria return 1)";
  default: return "?";
  }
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
  Data::numRegisters = 2;

  std::cout << "╔══════════════════════════════════════════════════════════╗\n";
  std::cout << "║  LINHA TEMPORAL: ranges4.txt + 2 registos + splitting   ║\n";
  std::cout << "╚══════════════════════════════════════════════════════════╝\n\n";

  std::cout << "T=0  BUILD\n";
  printWebs();

  for (int round = 1; round <= 20; round++) {
  auto d = degrees();
  bool simplifyOk = false;
  for (auto& pr : d) {
    if (!pr.first->isProcessing() && pr.second < Data::numRegisters) simplifyOk = true;
  }
  if (simplifyOk) {
    std::cout << "\nT=" << round << " simplify conseguiu remover (inesperado)\n";
    break;
  }

  std::cout << "\n────────────────────────────────────────────────────────────\n";
  std::cout << "T=" << round << "  count1=" << round << "  SIMPLIFY PRESO → SPLITTING\n";
  printWebs();

  std::vector<Vertex<int>*> sorted;
  for (auto v : Data::g->getVertexSet()) sorted.push_back(v);
  std::sort(sorted.begin(), sorted.end(),
            [&](Vertex<int>* a, Vertex<int>* b) { return d[a] > d[b]; });

  std::cout << "\n  FASE A — for (counter2=1.." << sorted.size() << "), force=false:\n";
  bool doneSomething = false;
  int c2 = 0;
  for (Vertex<int>* v : sorted) {
    c2++;
    web w = findWeb(v->getInfo());
    int L, R, sl;
    int ret = peekSplit(w.id, false, L, R, sl);
    std::cout << "    c2=" << c2 << "  " << w.varName << "#" << w.id << " " << w.allLines.size()
              << "L grau=" << d[v] << "  → " << retStr(ret);
    if (ret == 0) std::cout << "  (preview: left=" << L << "L right=" << R << "L splitLine=" << sl << ")";
    std::cout << "\n";
    if (ret == 0) {
      doneSomething = true;
      std::cout << "         ↳ BREAK (mas no teu codigo so break se apply ret==0; peek diz que daria 0)\n";
      break;
    }
  }

  std::cout << "    doneSomething=" << (doneSomething ? "true" : "false") << "\n";

  if (!doneSomething) {
    Vertex<int>* top = sorted[0];
    web w0 = findWeb(top->getInfo());
    int L, R, sl;
    int peekForce = peekSplit(w0.id, true, L, R, sl);
    std::cout << "\n  FASE B — force split em vertexSetTemp[0] = maior grau:\n";
    std::cout << "    alvo: " << w0.varName << "#" << w0.id << " " << w0.allLines.size()
              << "L grau=" << d[top] << "\n";
    std::cout << "    peek force → " << retStr(peekForce);
    if (peekForce == 0)
      std::cout << "  (left=" << L << "L right=" << R << "L splitLine=" << sl << ")";
    std::cout << "\n";

    if (peekForce == 2) {
      std::cout << "    ★ run() faria return 1 (ERRO) — FIM\n";
      break;
    }
    int applied = applySplit(w0.id, true);
    std::cout << "    apply force → " << retStr(applied) << "  (grafo alterado)\n";
    if (applied == 0) {
      web wl = Data::listWebs[Data::listWebs.size() - 2];
      web wr = Data::listWebs.back();
      std::cout << "    filhos: " << wl.varName << "#" << wl.id << " " << wl.allLines.size()
                << "L + " << wr.varName << "#" << wr.id << " " << wr.allLines.size() << "L\n";
    }
  } else {
    std::cout << "\n  FASE B — skipped (doneSomething=true; no teu run faria break antes)\n";
    // aplicar o split normal no primeiro que daria 0
    for (Vertex<int>* v : sorted) {
      int L, R, sl;
      if (peekSplit(v->getInfo(), false, L, R, sl) == 0) {
        web w = findWeb(v->getInfo());
        applySplit(w.id, false);
        std::cout << "    (simulado apply normal em " << w.varName << "#" << w.id << ")\n";
        break;
      }
    }
  }

  std::cout << "\n  ESTADO APOS esta volta:\n";
  printWebs();
  }

  std::cout << "\n══════════════════════════════════════════════════════════\n";
  std::cout << "PADRAO ESTAVEL (T>=4): FASE A tenta 6 webs → todas ret 1 ou 2.\n";
  std::cout << "FASE B force no maior grau (2-5L) → sempre ret 0, nunca 2.\n";
  std::cout << "Webs 0L/1L existem mas NAO sao vertexSetTemp[0].\n";
  std::cout << "run() nunca chega a if(retVal==2) return 1.\n";
  return 0;
}
