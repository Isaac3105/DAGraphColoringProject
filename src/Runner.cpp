#include "Runner.h"
#include "../lib/Data.h"
#include <stack>

bool Runner::buildSuccess = false;

Vertex<int> *getMaxNode(std::map<Vertex<int> *, int>& currentDegrees)
{
  auto vertexSet = Data::g->getVertexSet();
  Vertex<int> *maxNode = vertexSet[0];
  for (auto n : vertexSet)
  {
    if (!n->isProcessing() && currentDegrees[n] > currentDegrees[maxNode])
      maxNode = n;
  }
  return maxNode;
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
        Vertex<int>* maxNode = getMaxNode(currentDegrees);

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
        Vertex<int>* maxNode = getMaxNode(currentDegrees);

        // get curWeb tracking curVertex
        web curWeb;
        for(web& w : Data::listWebs){
          if(w.id == maxNode->getInfo()){curWeb = w; break;}
        }

        // build linesAdj
        std::map<int,int> linesAdj = {};
        int curSum = 0;
        std::vector<bool> seen (Data::listWebs.size(),false);
        for(int l : curWeb.allLines){
          int maxId = 0;
          for(web w : Data::dictLinha[l]){
            maxId = w.id;
          }
          for(web w : Data::dictLinha[l]){
            if(curWeb.id != w.id && !seen[w.id]){curSum++; seen[w.id] = true;}
          }
          linesAdj[l] = curSum;
        }

        // get splitting line
        int splittingLine = -1;

        for(std::pair<int,int> p : linesAdj){
          if(p.second*2 <= curSum){splittingLine = p.first;}
        }

        if(splittingLine == -1){return false;}

        //build resulting webs
        int maxId = 0;
        for(web w : Data::listWebs){
          maxId = w.id;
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

        return -2;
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