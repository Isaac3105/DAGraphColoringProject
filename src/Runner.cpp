#include "Runner.h"
#include "../lib/Data.h"
#include <stack>
#include <algorithm>

bool Runner::buildSuccess = false;

Runner::Runner() {}

Vertex<int> *getMaxNode(std::map<Vertex<int> *, int>& currentDegrees)
{
  Vertex<int> *maxNode = nullptr;
  for (auto n : Data::g->getVertexSet())
  {
    if (n->isProcessing())
      continue;
    if (maxNode == nullptr || currentDegrees[n] > currentDegrees[maxNode])
      maxNode = n;
  }
  return maxNode;
}

vector<Vertex<int>*> sortNodes(vector<Vertex<int>*> vertexSet, std::map<Vertex<int> *, int>& currentDegrees)
{
  std::sort(vertexSet.begin(), vertexSet.end(), [&currentDegrees](Vertex<int>* a, Vertex<int>* b){
    return currentDegrees[a] > currentDegrees[b];
  });
  return vertexSet;
}

int splitting(Vertex<int>* maxNode, std::map<Vertex<int> *, int>& currentDegrees, int& totalVertices, vector<Vertex<int>*>& vertexSet, bool& again, bool force){

  web curWeb;
  for(web& w : Data::listWebs){
    if(w.id == maxNode->getInfo()){curWeb = w; break;}
  }

  if(curWeb.allLines.size() <= 1){return 2;}

  // build linesAdj (cumulative interference weight per line)
  std::map<int,int> linesAdj = {};
  int curSum = 0;
  int maxIdTemp = 0;
  for(web w : Data::listWebs){
    maxIdTemp = w.id;
  }
  std::vector<bool> seen (maxIdTemp+1, false);
  int lastSeen = -1;
  for(int l : curWeb.allLines){
    for(web w : Data::dictLinha[l]){
      if(curWeb.id != w.id){
        if(seen[w.id] && w.id == lastSeen) continue;
        else if(seen[w.id] && w.id != lastSeen && !force){
          return 1;
        }
        else{
          curSum++;
          seen[w.id] = true;
          lastSeen = w.id;
        }
        
      }
    }
    for(int i = Data::dictLinha[l].size()-1; i >= 0; i--){
      web w = Data::dictLinha[l][i];
      if(curWeb.id != w.id){
        if(seen[w.id] && w.id == lastSeen) continue;
        else if(seen[w.id] && w.id != lastSeen){
          //continue 
        }
        else{
          curSum++;
          seen[w.id] = true;
          lastSeen = w.id;
        }
        
      }
    }
    linesAdj[l] = curSum;
  }

  // splitting line: first line whose cumulative weight reaches half of curSum
  int splittingLine = -1;
  for(int l : curWeb.allLines){
    if(linesAdj[l]*2 <= curSum){
      splittingLine = l;
    }
  }

  //build resulting webs
  int maxId = -1;
  for(web w : Data::listWebs){
    if(w.id > maxId){maxId = w.id;}
  }
  web wLeft = {maxId + 1, "", curWeb.varName, {}, {}, {}};
  web wRight = {maxId + 2, "", curWeb.varName, {}, {}, {}};
  wLeft.name = "web" + std::to_string(wLeft.id);
  wRight.name = "web" + std::to_string(wRight.id);

  for(int l : curWeb.allLines){
    if(l <= splittingLine){
      wLeft.allLines.insert(l);
      for(int lStart : curWeb.startLine){
        if(l == lStart){wLeft.startLine.insert(l);}
      }
      for(int lEnd : curWeb.endLine){
        if(l == lEnd){wLeft.endLine.insert(l);}
      }
    }
    else{
      wRight.allLines.insert(l);
      for(int lStart : curWeb.startLine){
        if(l == lStart){wRight.startLine.insert(l);}
      }
      for(int lEnd : curWeb.endLine){
        if(l == lEnd){wRight.endLine.insert(l);}
      }
    }
  }

  Data::listSplitWebs.push_back(curWeb.name);

  //remove curWeb from listWebs
  for(int i = 0; i < Data::listWebs.size(); i++){
    if(curWeb.id == Data::listWebs[i].id){Data::listWebs.erase(Data::listWebs.begin()+i);}
  }

  //add new webs to listWebs
  Data::listWebs.push_back(wLeft);
  Data::listWebs.push_back(wRight);
  // rebuild dictLinha and listEdges (same logic as Builder::edgeBuilder)
  Data::dictLinha.clear();
  for (web& w : Data::listWebs) {
    for (int line : w.allLines) {
      Data::dictLinha[line].push_back(w);
    }
  }
  Data::listEdges.clear();
  for (std::pair<int, vector<web>> p : Data::dictLinha) {
    int line = p.first;
    vector<web> lineWebs = p.second;
    for (size_t i = 0; i < lineWebs.size(); i++) {
      for (size_t j = i + 1; j < lineWebs.size(); j++) {
        web web1 = lineWebs[i];
        web web2 = lineWebs[j];
        if (!((std::find(web1.startLine.begin(), web1.startLine.end(), line) != web1.startLine.end() && std::find(web2.endLine.begin(), web2.endLine.end(), line) != web2.endLine.end())
            || (std::find(web1.endLine.begin(), web1.endLine.end(), line) != web1.endLine.end() && std::find(web2.startLine.begin(), web2.startLine.end(), line) != web2.startLine.end()))) {
          Data::listEdges[web1].insert(web2);
          Data::listEdges[web2].insert(web1);
        }
      }
    }
  }

  // rebuild graph from listEdges, preserving processing state
  std::map<int, bool> processingById;
  for (Vertex<int>* v : Data::g->getVertexSet()) {
    processingById[v->getInfo()] = v->isProcessing();
  }
  currentDegrees.erase(maxNode);

  delete Data::g;
  Data::g = new Graph<int>();
  for (web& w : Data::listWebs) {
    Data::g->addVertex(w.id);
  }
  for (const auto& p : Data::listEdges) {
    for (const web& w : p.second) {
      Data::g->addEdge(p.first.id, w.id, 0);
    }
  }
  for (Vertex<int>* v : Data::g->getVertexSet()) {
    if (processingById.count(v->getInfo())) {
      v->setProcessing(processingById[v->getInfo()]);
    }
  }

  currentDegrees.clear();
  for (Vertex<int>* node : Data::g->getVertexSet()) {
    currentDegrees[node] = node->getAdj().size();
  }
  totalVertices = Data::g->getNumVertex();
  vertexSet = Data::g->getVertexSet();
  again = true;
  return 0;
}

static int runBasicFree(Graph<int>* g) {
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

    for (int i = 0; i < available.size(); i++) {
      if (available[i]) {
        node->setNum(i);
        if (i > maxColor) maxColor = i;
        break;
      }
    }
  }
  return maxColor + 1;
}

static int runDSaturFree(Graph<int>* g) {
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
      int satDegree = neighborColors.size();

      if (bestNode == nullptr || satDegree > maxSatDegree || (satDegree == maxSatDegree && degree > maxDegree)) {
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

    for (int i = 0; i < available.size(); i++) {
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

static int runBasic() {
  std::stack<Vertex<int> *> s;
  int numRemoved = 0;
  int totalVertices = Data::g->getNumVertex();

  std::map<Vertex<int> *, int> currentDegrees;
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

    for (int i = 0; i < available.size(); i++) {
      if (available[i]) {
        node->setNum(i);
        break;
      }
    }
  }
  return 0;
}

static int runSpilling() {
  
  std::stack<Vertex<int> *> s;
  int numRemoved = 0;
  int totalVertices = Data::g->getNumVertex();

  std::map<Vertex<int> *, int> currentDegrees;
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

      Vertex<int> *maxNode = getMaxNode(currentDegrees);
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

    for (int i = 0; i < available.size(); i++) {
      if (available[i]) {
        node->setNum(i);
        break;
      }
    }
  }
  return 0;
}

static int runSplitting() {
  std::stack<Vertex<int> *> s;
  int numRemoved = 0;
  int totalVertices = Data::g->getNumVertex();

  std::map<Vertex<int> *, int> currentDegrees;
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
      std::vector<Vertex<int> *> vertexSetTemp =
          sortNodes(vertexSet, currentDegrees);
      bool doneSomething = false;
      for (Vertex<int> *v : vertexSetTemp) {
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
        Vertex<int> *maxV = nullptr;
        for (Vertex<int> *v : vertexSetTemp) {
          if (v->isProcessing() || v == nullptr) {
            continue;
          }
          maxV = v;
        }
        if (maxV == nullptr) {
          return 1;
        }
        int retVal = splitting(maxV, currentDegrees, totalVertices, vertexSet,
                               again, true);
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

    for (int i = 0; i < available.size(); i++) {
      if (available[i]) {
        node->setNum(i);
        break;
      }
    }
  }
  return 0;
}

int Runner::run() {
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
    // defaults to basic algorithm
    return runBasic();
  }
}

int Runner::mapper() { return 1; }