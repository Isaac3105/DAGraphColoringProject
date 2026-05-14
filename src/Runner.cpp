#include "Runner.h"
#include "../lib/Data.h"
#include <stack>

bool Runner::buildSuccess = false;

Runner::Runner() {}

int Runner::run() {
  std::stack<Vertex<int> *> s;
  int numRemoved = 0;
  int totalVertices = Data::g->getNumVertex();

  std::unordered_map<Vertex<int> *, int> currentDegrees;
  for (auto node : Data::g->getVertexSet()) {
    node->setProcessing(false);
    node->setNum(-1);
    currentDegrees[node] = node->getAdj().size();
  }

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
      if (Data::algorithmType != "spilling") return 1;
      
      Vertex<int>* maxNode = vertexSet[0]; 
      for (auto n : vertexSet){
        if (!n->isProcessing() && currentDegrees[n] > currentDegrees[maxNode]) maxNode = n;
      }
      
      maxNode->setProcessing(true);
      numRemoved++;
      again = true;

      for (auto e : maxNode->getAdj()) {
        auto neighbor = e->getDest();
        if (!neighbor->isProcessing()) {
          currentDegrees[neighbor]--;
        }
      }
    }
  }

  while (!s.empty()) {
    auto node = s.top();
    s.pop();

    std::vector<bool> available(Data::numRegisters, true);
    for (auto e : node->getAdj()) {
      int neighborColor = e->getDest()->getNum();
      if (neighborColor != -1 && neighborColor < Data::numRegisters) {
        available[neighborColor] = false;
      }
    }

    for (int i = 0; i < available.size(); i++) {
      if (available[i]) {
        node->setNum(i);
        break;
      }
    }
  }
  return 0;
}

int Runner::mapper() { return 1; }