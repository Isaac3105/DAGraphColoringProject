#include "Builder.h"
#include "Data.h"
#include "Graph.h"

int Builder::webBuilder(){}
int Builder::edgeBuilder(){
    map<int, vector<web>> dictLinha;
    for(web w : Data::listWebs){
        for(int i : w.allLines){
            dictLinha[i].push_back(w);
        }
    }

    for(pair<int, vector<web>> p : dictLinha){
        int line = p.first;
        vector<web> lineWebs = p.second;
        for(int i = 0; i < lineWebs.size(); i++){
            web web1 = lineWebs[i];
            for(int j = i; j < lineWebs.size(); j++){
                web web2 = lineWebs[j];
                if(!((web1.startLine.find(line) != web1.startLine.end() && web2.endLine.find(line) != web2.endLine.end())
                    || (web1.endLine.find(line) != web1.endLine.end() && web2.startLine.find(line) != web2.startLine.end()))){
                    Data::listEdges[web1].insert(web2);
                    Data::listEdges[web2].insert(web1);
                }
            }
        }
    }
    return 0;
}

int Builder::graphBuilder(){
    Graph<int>* g = new Graph<int>();
    for(web w : Data::listWebs){
        g->addVertex(w.id);
    }
    for(pair<web, set<web>> p : Data::listEdges){
        web first = p.first;
        for(web w : p.second){
            g->addEdge(first.id, w.id, 0);

        }
    }
    return 0;
}
