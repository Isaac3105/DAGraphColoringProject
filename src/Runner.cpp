/**
 * @file Runner.cpp
 * @brief Implementação dos algoritmos de coloração, spilling e splitting para alocação de registos.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#include "Runner.h"
#include "../lib/Data.h"
#include <stack>
#include <algorithm>

namespace {

bool websInterfereAtLine(const web& a, const web& b, int line)
{
  const bool aStarts = a.startLine.count(line) > 0;
  const bool aEnds = a.endLine.count(line) > 0;
  const bool bStarts = b.startLine.count(line) > 0;
  const bool bEnds = b.endLine.count(line) > 0;
  if (aStarts && bEnds) return false;
  if (aEnds && bStarts) return false;
  return true;
}

void setListEdgeBetween(const web& a, const web& b, bool interfere)
{
  web aKey{a.id, "", "", {}, {}, {}};
  web bKey{b.id, "", "", {}, {}, {}};
  if (interfere) {
    Data::listEdges[aKey].insert(b);
    Data::listEdges[bKey].insert(a);
  } else {
    if (Data::listEdges.count(aKey)) Data::listEdges[aKey].erase(b);
    if (Data::listEdges.count(bKey)) Data::listEdges[bKey].erase(a);
  }
}

void syncGraphEdge(int idA, int idB, bool addEdge)
{
  if (addEdge) {
    Data::g->addEdge(idA, idB, 0);
    Data::g->addEdge(idB, idA, 0);
  } else {
    Data::g->removeEdge(idA, idB);
    Data::g->removeEdge(idB, idA);
  }
}

void removeWebFromListEdges(const web& w)
{
  web wKey{w.id, "", "", {}, {}, {}};
  auto it = Data::listEdges.find(wKey);
  if (it == Data::listEdges.end()) return;
  for (const web& neighbor : it->second) {
    web nKey{neighbor.id, "", "", {}, {}, {}};
    auto nit = Data::listEdges.find(nKey);
    if (nit != Data::listEdges.end()) nit->second.erase(w);
  }
  Data::listEdges.erase(it);
}

void updateEdgesForWebOnLines(const web& w, const std::set<int>& lines)
{
  std::set<int> neighborIds;
  for (int line : lines) {
    for (const web& other : Data::dictLinha[line]) {
      if (other.id != w.id) neighborIds.insert(other.id);
    }
  }

  web wKey{w.id, "", "", {}, {}, {}};
  for (int otherId : neighborIds) {
    const web* otherWeb = nullptr;
    for (const web& candidate : Data::listWebs) {
      if (candidate.id == otherId) {
        otherWeb = &candidate;
        break;
      }
    }
    if (otherWeb == nullptr) continue;

    bool interfere = false;
    for (int line : lines) {
      if (w.allLines.count(line) == 0 || otherWeb->allLines.count(line) == 0) continue;
      if (websInterfereAtLine(w, *otherWeb, line)) {
        interfere = true;
        break;
      }
    }

    const bool hadEdge = Data::listEdges.count(wKey) && Data::listEdges[wKey].count(*otherWeb);
    if (interfere == hadEdge) continue;
    setListEdgeBetween(w, *otherWeb, interfere);
    syncGraphEdge(w.id, otherId, interfere);
  }
}

void removeWebFromDictLinha(const web& w, const std::set<int>& lines)
{
  for (int line : lines) {
    auto& lineWebs = Data::dictLinha[line];
    lineWebs.erase(
        std::remove_if(lineWebs.begin(), lineWebs.end(),
                       [&](const web& entry) { return entry.id == w.id; }),
        lineWebs.end());
  }
}

} // namespace

bool Runner::buildSuccess = false;

Runner::Runner() {}

Vertex<int>* Runner::getMaxNode(std::map<Vertex<int>*, int>& currentDegrees)
{
  Vertex<int>* maxNode = nullptr;
  for (auto n : Data::g->getVertexSet())
  {
    if (n->isProcessing())
      continue;
    if (maxNode == nullptr || currentDegrees[n] > currentDegrees[maxNode])
      maxNode = n;
  }
  return maxNode;
}

std::vector<Vertex<int>*> Runner::sortNodes(std::vector<Vertex<int>*> vertexSet,
                                             std::map<Vertex<int>*, int>& currentDegrees)
{
  std::sort(vertexSet.begin(), vertexSet.end(), [&currentDegrees](Vertex<int>* a, Vertex<int>* b){
    return currentDegrees[a] > currentDegrees[b];
  });
  return vertexSet;
}

int Runner::splitting(Vertex<int>* maxNode, std::map<Vertex<int>*, int>& currentDegrees,
                      int& totalVertices, std::vector<Vertex<int>*>& vertexSet, bool& again, bool force)
{
  web curWeb;
  for (web& w : Data::listWebs) {
    if (w.id == maxNode->getInfo()) { curWeb = w; break; }
  }

  if (curWeb.allLines.size() <= 1) { return 2; }

  std::map<int, int> linesAdj = {};
  int curSum = 0;
  int maxIdTemp = 0;
  for (web w : Data::listWebs) {
    maxIdTemp = w.id;
  }
  std::vector<bool> seen(maxIdTemp + 1, false);
  int lastSeen = -1;
  for (int l : curWeb.allLines) {
    for (web w : Data::dictLinha[l]) {
      if (curWeb.id != w.id) {
        if (seen[w.id] && w.id == lastSeen) continue;
        else if (seen[w.id] && w.id != lastSeen && !force) {
          return 1;
        } else {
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
          // continue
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
    if (linesAdj[l] * 2 <= curSum) {
      splittingLine = l;
    }
  }

  int maxId = -1;
  for (web w : Data::listWebs) {
    if (w.id > maxId) { maxId = w.id; }
  }
  web wLeft = {maxId + 1, "", curWeb.varName, {}, {}, {}};
  web wRight = {maxId + 2, "", curWeb.varName, {}, {}, {}};
  wLeft.name = "web" + std::to_string(wLeft.id);
  wRight.name = "web" + std::to_string(wRight.id);

  for (int l : curWeb.allLines) {
    web& target = (l <= splittingLine) ? wLeft : wRight;
    target.allLines.insert(l);
    if (curWeb.startLine.count(l)) target.startLine.insert(l);
    if (curWeb.endLine.count(l)) target.endLine.insert(l);
  }

  Data::listSplitWebs.push_back(curWeb.name);

  const std::set<int> affectedLines = curWeb.allLines;

  for (int i = 0; i < static_cast<int>(Data::listWebs.size()); i++) {
    if (curWeb.id == Data::listWebs[i].id) {
      Data::listWebs.erase(Data::listWebs.begin() + i);
      break;
    }
  }

  Data::listWebs.push_back(wLeft);
  Data::listWebs.push_back(wRight);
  web& wLeftRef = Data::listWebs[Data::listWebs.size() - 2];
  web& wRightRef = Data::listWebs.back();

  removeWebFromDictLinha(curWeb, affectedLines);
  for (int line : affectedLines) {
    web& onLine = (line <= splittingLine) ? wLeftRef : wRightRef;
    Data::dictLinha[line].push_back(onLine);
  }

  std::map<int, bool> processingById;
  for (Vertex<int>* v : Data::g->getVertexSet()) {
    processingById[v->getInfo()] = v->isProcessing();
  }
  currentDegrees.erase(maxNode);

  removeWebFromListEdges(curWeb);
  Data::g->removeVertex(curWeb.id);
  Data::g->addVertex(wLeftRef.id);
  Data::g->addVertex(wRightRef.id);

  updateEdgesForWebOnLines(wLeftRef, affectedLines);
  updateEdgesForWebOnLines(wRightRef, affectedLines);

  for (Vertex<int>* v : Data::g->getVertexSet()) {
    if (processingById.count(v->getInfo())) {
      v->setProcessing(processingById[v->getInfo()]);
    }
  }

  currentDegrees.clear();
  for (Vertex<int>* node : Data::g->getVertexSet()) {
    currentDegrees[node] = static_cast<int>(node->getAdj().size());
  }
  totalVertices = Data::g->getNumVertex();
  vertexSet = Data::g->getVertexSet();
  again = true;
  return 0;
}

int Runner::runBasicFree(Graph<int>* g)
{
  std::stack<Vertex<int>*> s;
  int numRemoved = 0;
  int totalVertices = g->getNumVertex();

  std::map<Vertex<int>*, int> currentDegrees;
  for (auto node : g->getVertexSet()) {
    node->setProcessing(false);
    node->setNum(-1);
    currentDegrees[node] = node->getAdj().size();
  }

  while (numRemoved < totalVertices) {
    Vertex<int>* minNode = nullptr;
    for (auto node : g->getVertexSet()) {
      if (node->isProcessing()) continue;
      if (minNode == nullptr || currentDegrees[node] < currentDegrees[minNode]) {
        minNode = node;
      }
    }

    if (minNode == nullptr) break;

    s.push(minNode);
    minNode->setProcessing(true);
    numRemoved++;

    for (auto e : minNode->getAdj()) {
      auto neighbor = e->getDest();
      if (!neighbor->isProcessing()) {
        currentDegrees[neighbor]--;
      }
    }
  }

  int maxColor = -1;
  while (!s.empty()) {
    auto node = s.top();
    s.pop();

    std::vector<bool> available(totalVertices, true);
    for (auto e : node->getAdj()) {
      int neighborColor = e->getDest()->getNum();
      if (neighborColor != -1) {
        available[neighborColor] = false;
      }
    }

    for (int i = 0; i < static_cast<int>(available.size()); i++) {
      if (available[i]) {
        node->setNum(i);
        if (i > maxColor) maxColor = i;
        break;
      }
    }
  }
  return maxColor + 1;
}

int Runner::runDSaturFree(Graph<int>* g)
{
  int totalVertices = g->getNumVertex();
  for (auto node : g->getVertexSet()) {
    node->setNum(-1);
    node->setProcessing(false);
  }

  int numColored = 0;
  int maxColor = -1;

  while (numColored < totalVertices) {
    Vertex<int>* bestNode = nullptr;
    int maxSatDegree = -1;
    int maxDegree = -1;

    for (auto node : g->getVertexSet()) {
      if (node->getNum() != -1) continue;

      std::set<int> neighborColors;
      int degree = 0;
      for (auto e : node->getAdj()) {
        auto neighbor = e->getDest();
        if (neighbor->getNum() != -1) {
          neighborColors.insert(neighbor->getNum());
        } else {
          degree++;
        }
      }
      int satDegree = static_cast<int>(neighborColors.size());

      if (bestNode == nullptr || satDegree > maxSatDegree
          || (satDegree == maxSatDegree && degree > maxDegree)) {
        bestNode = node;
        maxSatDegree = satDegree;
        maxDegree = degree;
      }
    }

    if (bestNode == nullptr) break;

    std::vector<bool> available(totalVertices, true);
    for (auto e : bestNode->getAdj()) {
      int neighborColor = e->getDest()->getNum();
      if (neighborColor >= 0) {
        available[neighborColor] = false;
      }
    }

    for (int i = 0; i < static_cast<int>(available.size()); i++) {
      if (available[i]) {
        bestNode->setNum(i);
        if (i > maxColor) maxColor = i;
        break;
      }
    }
    numColored++;
  }

  return maxColor + 1;
}

int Runner::runBasic()
{
  std::stack<Vertex<int>*> s;
  int numRemoved = 0;
  int totalVertices = Data::g->getNumVertex();

  std::map<Vertex<int>*, int> currentDegrees;
  for (auto node : Data::g->getVertexSet()) {
    node->setProcessing(false);
    node->setNum(-1);
    currentDegrees[node] = node->getAdj().size();
  }

  while (numRemoved < totalVertices) {
    bool again = false;
    for (auto node : Data::g->getVertexSet()) {
      if (node->isProcessing()) continue;

      if (currentDegrees[node] < Data::numRegisters) {
        s.push(node);
        node->setProcessing(true);
        numRemoved++;
        again = true;

        for (auto e : node->getAdj()) {
          auto neighbor = e->getDest();
          if (!neighbor->isProcessing()) {
            currentDegrees[neighbor]--;
          }
        }
      }
    }
    if (!again) return 1;
  }

  while (!s.empty()) {
    auto node = s.top();
    s.pop();

    std::vector<bool> available(Data::numRegisters, true);
    for (auto e : node->getAdj()) {
      int neighborColor = e->getDest()->getNum();
      if (neighborColor >= 0 && neighborColor < Data::numRegisters) {
        available[neighborColor] = false;
      }
    }

    for (int i = 0; i < static_cast<int>(available.size()); i++) {
      if (available[i]) {
        node->setNum(i);
        break;
      }
    }
  }
  return 0;
}

int Runner::runSpilling()
{
  std::stack<Vertex<int>*> s;
  int numRemoved = 0;
  int totalVertices = Data::g->getNumVertex();

  std::map<Vertex<int>*, int> currentDegrees;
  for (auto node : Data::g->getVertexSet()) {
    node->setProcessing(false);
    node->setNum(-1);
    currentDegrees[node] = node->getAdj().size();
  }

  int currentSpills = 0;

  while (numRemoved < totalVertices) {
    bool again = false;
    for (auto node : Data::g->getVertexSet()) {
      if (node->isProcessing())
        continue;

      if (currentDegrees[node] < Data::numRegisters) {
        s.push(node);
        node->setProcessing(true);
        numRemoved++;
        again = true;

        for (auto e : node->getAdj()) {
          auto neighbor = e->getDest();
          if (!neighbor->isProcessing()) {
            currentDegrees[neighbor]--;
          }
        }
      }
    }
    if (!again) {
      if (Data::algorithmLimit != -1 && currentSpills == Data::algorithmLimit)
        return 1;

      Vertex<int>* maxNode = getMaxNode(currentDegrees);
      if (maxNode == nullptr)
        return 1;

      maxNode->setProcessing(true);
      maxNode->setNum(-2);
      numRemoved++;

      for (auto e : maxNode->getAdj()) {
        auto neighbor = e->getDest();
        if (!neighbor->isProcessing()) {
          currentDegrees[neighbor]--;
        }
      }
      again = true;
      currentSpills++;
    }
  }

  while (!s.empty()) {
    auto node = s.top();
    s.pop();

    std::vector<bool> available(Data::numRegisters, true);
    for (auto e : node->getAdj()) {
      int neighborColor = e->getDest()->getNum();
      if (neighborColor >= 0 && neighborColor < Data::numRegisters) {
        available[neighborColor] = false;
      }
    }

    for (int i = 0; i < static_cast<int>(available.size()); i++) {
      if (available[i]) {
        node->setNum(i);
        break;
      }
    }
  }
  return 0;
}

int Runner::runSplitting()
{
  std::stack<Vertex<int>*> s;
  int numRemoved = 0;
  int totalVertices = Data::g->getNumVertex();

  std::map<Vertex<int>*, int> currentDegrees;
  for (auto node : Data::g->getVertexSet()) {
    node->setProcessing(false);
    node->setNum(-1);
    currentDegrees[node] = node->getAdj().size();
  }

  int currentSplits = 0;

  while (numRemoved < totalVertices) {
    bool again = false;
    auto vertexSet = Data::g->getVertexSet();
    for (auto node : vertexSet) {
      if (node->isProcessing())
        continue;

      if (currentDegrees[node] < Data::numRegisters) {
        s.push(node);
        node->setProcessing(true);
        numRemoved++;
        again = true;

        for (auto e : node->getAdj()) {
          auto neighbor = e->getDest();
          if (!neighbor->isProcessing()) {
            currentDegrees[neighbor]--;
          }
        }
      }
    }
    if (!again) {
      if (Data::algorithmLimit != -1 && currentSplits == Data::algorithmLimit)
        return 1;
      std::vector<Vertex<int>*> vertexSetTemp = sortNodes(vertexSet, currentDegrees);
      bool doneSomething = false;
      for (Vertex<int>* v : vertexSetTemp) {
        if (v->isProcessing() || v == nullptr) {
          continue;
        }
        if (splitting(v, currentDegrees, totalVertices, vertexSet, again, false) == 0) {
          currentSplits++;
          doneSomething = true;
          break;
        }
      }
      if (!doneSomething) {
        Vertex<int>* maxV = nullptr;
        for (Vertex<int>* v : vertexSetTemp) {
          if (v->isProcessing() || v == nullptr) {
            continue;
          }
          maxV = v;
        }
        if (maxV == nullptr) {
          return 1;
        }
        int retVal = splitting(maxV, currentDegrees, totalVertices, vertexSet, again, true);
        if (retVal != 0) {
          return 1;
        }
        currentSplits++;
      }
    }
  }

  while (!s.empty()) {
    auto node = s.top();
    s.pop();

    std::vector<bool> available(Data::numRegisters, true);
    for (auto e : node->getAdj()) {
      int neighborColor = e->getDest()->getNum();
      if (neighborColor >= 0 && neighborColor < Data::numRegisters) {
        available[neighborColor] = false;
      }
    }

    for (int i = 0; i < static_cast<int>(available.size()); i++) {
      if (available[i]) {
        node->setNum(i);
        break;
      }
    }
  }
  return 0;
}

int Runner::run()
{
  Data::listSplitWebs.clear();
  Data::nextWebIndex = Data::listWebs.size();
  if (Data::algorithmType == "free") {
    Graph<int> copiedGraph = copyGraphByValue(*Data::g);

    int basicColors = runBasicFree(Data::g);
    int dsaturColors = runDSaturFree(&copiedGraph);

    if (dsaturColors < basicColors) {
      for (Vertex<int>* vCopy : copiedGraph.getVertexSet()) {
        Vertex<int>* vOrig = Data::g->findVertex(vCopy->getInfo());
        if (vOrig != nullptr) {
          vOrig->setNum(vCopy->getNum());
        }
      }
    }

    int bestColors = std::min(basicColors, dsaturColors);
    if (Data::numRegisters > 0 && bestColors > Data::numRegisters) {
      return 1;
    }

    return 0;
  } else if (Data::algorithmType == "spilling") {
    return runSpilling();
  } else if (Data::algorithmType == "splitting") {
    return runSplitting();
  } else {
    return runBasic();
  }
}

int Runner::mapper() { return 1; }
