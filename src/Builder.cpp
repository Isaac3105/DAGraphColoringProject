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
        int webIndex = 0;

        for (auto w : lr.myUFDS->unpack()){
            std::unordered_set<int> mergedAllLines = {};
            std::unordered_set<int> mergedStartLine = {};
            std::unordered_set<int> mergedEndLine = {};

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
            
            web teia = {webIndex++, lr.varName, mergedAllLines, mergedStartLine, mergedEndLine};
            Data::listWebs.push_back(teia);
        }
    }
    
    return 0;
}
int Builder::edgeBuilder(){}
