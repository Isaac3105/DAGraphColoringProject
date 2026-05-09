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
            if (node->getAdj().size() < N){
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
        g->addFilledVertex(*node);
    }
    
}


int Runner::mapper()
{
    return 1;
}