#include <algorithm>
#include "Builder.h"
#include "../lib/Data.h"

int Builder::graphBuilder(){}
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

    for (auto lr : Data::listLiveRanges){
        bool skip = false;
        for (auto sv : seenVars){
            if (lr.varName == sv){
                skip = true;
                break;
            }
        }
        if (skip) continue;
        for (auto w : lr.myUFDS.unpack()){
            int webIndex = 0;
            for (auto lr2 : w){
                lr.allLines.merge(lr2.allLines);
                lr.startLine.merge(lr2.startLine);
                lr.endLine.merge(lr2.endLine);
            }
            
            web teia = {webIndex++, lr.varName, lr.allLines, lr.startLine, lr.endLine};
            Data::listWebs.push_back(teia);
        }
        
    }
    


}
int Builder::edgeBuilder(){}