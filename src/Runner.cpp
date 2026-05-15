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
        for(int l : curWeb.allLines){
          curSum += Data::dictLinha[l].size() - 1;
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

        //delete previous web from dictLinha
        for(int i : curWeb.allLines){
          for(int j = 0; j < Data::dictLinha[i].size(); j++){
            if(Data::dictLinha[i][j].id == curWeb.id){Data::dictLinha[i].erase(Data::dictLinha[i].begin()+j); break;}
          }
        }

        //update dictLinhas with new webs
        for(int i : wLeft.allLines){
          Data::dictLinha[i].push_back(wLeft);
        }
        for(int i : wRight.allLines){
          Data::dictLinha[i].push_back(wRight);
        }

        // remove curWeb from listEdges
        for(std::pair<web, std::set<web>> pack : Data::listEdges){
          pack.second.erase(curWeb);
        }
        Data::listEdges.erase(curWeb);

        //update listEdges with new webs
        Data::listEdges[wLeft] = {};
        for (int l : wLeft.allLines)
        {
          vector<web> lineWebs = Data::dictLinha[l];
          web web1 = wLeft;
          for (int i = 0; i < lineWebs.size(); i++)
          {
            web web2 = lineWebs[i];
            if (!((std::find(web1.startLine.begin(), web1.startLine.end(), l) != web1.startLine.end() && std::find(web2.endLine.begin(), web2.endLine.end(), l) != web2.endLine.end()) || (std::find(web1.endLine.begin(), web1.endLine.end(), l) != web1.endLine.end() && std::find(web2.startLine.begin(), web2.startLine.end(), l) != web2.startLine.end())))
            {
              Data::listEdges[web1].insert(web2);
              Data::listEdges[web2].insert(web1);
            }
          }
        }
        Data::listEdges[wRight] = {};
        for (int l : wRight.allLines)
        {
          vector<web> lineWebs = Data::dictLinha[l];
          web web1 = wRight;
          for (int i = 0; i < lineWebs.size(); i++)
          {
            web web2 = lineWebs[i];
            if (!((std::find(web1.startLine.begin(), web1.startLine.end(), l) != web1.startLine.end() && std::find(web2.endLine.begin(), web2.endLine.end(), l) != web2.endLine.end()) || (std::find(web1.endLine.begin(), web1.endLine.end(), l) != web1.endLine.end() && std::find(web2.startLine.begin(), web2.startLine.end(), l) != web2.startLine.end())))
            {
              Data::listEdges[web1].insert(web2);
              Data::listEdges[web2].insert(web1);
            }
          }
        }

        //remove curWeb from graph
        for(Vertex<int>* v : vertexSet){
          if(v->getInfo() == curWeb.id){Data::g->removeVertex(v->getInfo()); break;}
        }

        //update graph with new webs
        Data::g->addVertex(wLeft.id);
        Data::g->addVertex(wRight.id);
        for (std::pair<web, std::set<web>> p : Data::listEdges)
        {
          web first = p.first;
          for (web w : p.second)
          {
            if(first.id == wLeft.id || first.id == wRight.id || w.id == wLeft.id || w.id == wRight.id){Data::g->addEdge(first.id, w.id, 0);}
          }
        }

        vertexSet = Data::g->getVertexSet();
        
        // Update totalVertices and initialize degrees for new webs
        totalVertices++;
        for (auto node : Data::g->getVertexSet())
        {
          currentDegrees[node] = node->getAdj().size();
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