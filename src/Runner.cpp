#include "Runner.h"
#include "../lib/Data.h"
#include <algorithm>
#include <stack>

bool Runner::buildSuccess = false;

Runner::Runner() {}

int Runner::run() {
  std::stack<Vertex<int> *> s;
  int numRemoved = 0;
  int totalVertices = Data::g->getNumVertex();

  for (auto node : Data::g->getVertexSet()) {
    node->setProcessing(false);
    node->setNum(-1);
  }

  while (numRemoved < totalVertices) {
    bool again = false;
    auto vertexSet = Data::g->getVertexSet();
    for (auto node : vertexSet) {
      if (node->isProcessing())
        continue;

      int degree = 0;
      for (auto e : node->getAdj()) {
        if (!e->getDest()->isProcessing()) {
          degree++;
        }
      }

      if (degree < Data::numRegisters) {
        s.push(node);
        node->setProcessing(true);
        numRemoved++;
        again = true;
      }
    }
    if (!again) {
      return 1; // Graph cannot be colored (needs spill)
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