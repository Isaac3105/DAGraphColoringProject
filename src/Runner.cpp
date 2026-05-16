#include "Runner.h"
#include "../lib/Data.h"
#include <stack>
#include <algorithm>

bool Runner::buildSuccess = false;

Vertex<int> *getMaxNodes(std::map<Vertex<int> *, int>& currentDegrees)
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
  web wLeft = {maxId+1, curWeb.varName, {}, {}, {}};
  web wRight = {maxId+2, curWeb.varName, {}, {}, {}};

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

Runner::Runner() {}

int Runner::run() {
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
    if (!again)
    {
      if (Data::algorithmType == "spilling")
      {
        Vertex<int>* maxNode = getMaxNodes(currentDegrees);

        maxNode->setProcessing(true);
        numRemoved++;
        again = true;

        for (auto e : maxNode->getAdj())
        {
          auto neighbor = e->getDest();
          if (!neighbor->isProcessing())
          {
            currentDegrees[neighbor]--;
          }
        }
      }
      else if(Data::algorithmType == "splitting"){
        std::vector<Vertex<int>*> vertexSetTemp = sortNodes(vertexSet, currentDegrees);
        bool doneSomething = false;
        for(Vertex<int>* v : vertexSetTemp){
          if (v->isProcessing() || v==nullptr){continue;}
          if(splitting(v, currentDegrees, totalVertices, vertexSet, again, false) == 0) {doneSomething = true; break;}
        }
        if(!doneSomething){
          Vertex<int>* maxV;
          for(Vertex<int>* v : vertexSetTemp){
            if (v->isProcessing() || v==nullptr){continue;}
            maxV = v;
          }
          int retVal = splitting(maxV, currentDegrees, totalVertices, vertexSet, again, true);
          if (retVal == 2){return 1;}
        }

      }
      else{return 1;}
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