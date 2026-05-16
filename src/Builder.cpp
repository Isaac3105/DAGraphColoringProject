/**
 * @file Builder.cpp
 * @brief Implementação da construção de webs, arestas de interferência e grafo.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#include <algorithm>
#include "Builder.h"
#include "../lib/Data.h"
#include "../lib/Graph.h"

int Builder::webBuilder(){
    std::map<int, std::vector<live_range>> mapaLinhas = {};
    std::vector<std::string> seenVars = {};

    for (auto lr : Data::listLiveRanges){
        for (auto line : lr.allLines){
            if (mapaLinhas.find(line) != mapaLinhas.end()) mapaLinhas[line].push_back(lr);
            else mapaLinhas[line] = {lr};
        }
    }
    
    for (auto par : mapaLinhas){
        for (auto lr : par.second){
            for (auto lr2 : par.second){ //it migth seen expensive however since the operations are only 3 register, it only has at most 2 other live ranges there
                if (lr.id != lr2.id && lr.varName == lr2.varName) {
                    lr.myUFDS->linkSets(lr.id, lr2.id);
                }
            }
        }
    }
    int webIndex = 0;

    for (auto& lr : Data::listLiveRanges){
        bool skip = false;
        for (auto sv : seenVars){
            if (lr.varName == sv){
                skip = true;
                break;
            }
        }
        if (skip) continue;
        seenVars.push_back(lr.varName);

        for (auto w : lr.myUFDS->unpack()){
            std::set<int> mergedAllLines = {};
            std::set<int> mergedStartLine = {};
            std::set<int> mergedEndLine = {};

            for (int lrId : w){
                for (auto& lr2 : Data::listLiveRanges){
                    if (lr2.id == lrId && lr2.varName == lr.varName){
                        for (int line : lr2.allLines) mergedAllLines.insert(line);
                        for (int line : lr2.startLine) mergedStartLine.insert(line);
                        for (int line : lr2.endLine) mergedEndLine.insert(line);
                        break;
                    }
                }
            }
            
            web teia = {webIndex++, "", lr.varName, mergedAllLines, mergedStartLine, mergedEndLine};
            teia.name = "web" + std::to_string(teia.id);
            Data::listWebs.push_back(teia);
        }
    }
    
    return 0;
}

int Builder::edgeBuilder(){
    Data::dictLinha = {};
    for(web w : Data::listWebs){
        for(int i : w.allLines){
            Data::dictLinha[i].push_back(w);
        }
    }

    for(pair<int, vector<web>> p : Data::dictLinha){
        int line = p.first;
        vector<web> lineWebs = p.second;
        for(int i = 0; i < lineWebs.size(); i++){
            web web1 = lineWebs[i];
            for(int j = i + 1; j < lineWebs.size(); j++){
                web web2 = lineWebs[j];
                if(!((std::find(web1.startLine.begin(),web1.startLine.end(),line) != web1.startLine.end() && std::find(web2.endLine.begin(), web2.endLine.end(), line) != web2.endLine.end())
                    || (std::find(web1.endLine.begin(), web1.endLine.end(), line) != web1.endLine.end() && std::find(web2.startLine.begin(), web2.startLine.end(), line) != web2.startLine.end()))){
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
    Data::g = g;
    return 0;
}
