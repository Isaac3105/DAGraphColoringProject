#include "Runner.h"
#include <algorithm>
#include <stack>
#include "../lib/Data.h"

bool Runner::buildSuccess = false;

Runner::Runner()
{
    this->g = new Graph<int>();
}

int Runner::run(){
    std::stack<Vertex<int>*> s;
    while (g->getNumVertex()){
        bool again = false;
        for (auto node : g->getVertexSet()){
            if (node->getAdj().size() < Data::numRegisters){
                s.push(node);
                g->removeVertexIncomming(node->getInfo());
                again = true;
            }
        }
        if (!again){
            return false;
        }
        
    }
    while (g->getNumVertex()) {
        auto node = s.top();
        s.pop();
        std::vector<bool> available(Data::numRegisters, true);
        for (auto i : node->getAdj()){
            available[i->getDest()->getNum()] = false;
        }
        for (int i = 0; i < available.size(); i++){
            if (available[i]){
                node->setNum(i);
                break;
            }
        }
        g->addFilledVertex(*node);
    }
    return 0;
}


int Runner::mapper()
{
    return 1;
}