#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "../lib/Data.h"
#include "Outputter.h"
#include "Runner.h"

using std::ofstream;

int Outputter::createFile() {
    std::stringstream ss;
    ss << "# Total number of webs followed by the listing of the program points of each one" << std::endl << "# program points in each web are sorted in ascending order" << std::endl;
    
    ss << "Webs: " << Data::listWebs.size() << std::endl;

    for (int i = 0; i < Data::listWebs.size(); i++){
        ss << "web" << i << ": ";
        
        int first = 0;
        for (auto l : Data::listWebs[i].allLines){
            if (first > 0) ss << ",";
            ss << l;
            
            if (Data::listWebs[i].startLine.find(l) != Data::listWebs[i].startLine.end()){
                ss << "+";
            }
            if (Data::listWebs[i].endLine.find(l) != Data::listWebs[i].endLine.end()){
                ss << "-";
            }
            
            first++;
        }
        ss << std::endl;
    }
    

    ss << "# Total number of registers used, followed by assignment to webs" << std::endl;

    std::map<int, std::vector<int>> registerToWebs;
    int maxReg = 0;
    
    for (int i = 0; i < Data::listWebs.size(); i++){
        auto vertex = Data::g->findVertex(Data::listWebs[i].id);
        if (vertex != nullptr){
            int color = vertex->getNum();
            registerToWebs[color].push_back(i);
            maxReg = std::max(maxReg, color);
        }
    }
    
    ss << "registers: " << maxReg + 1 << std::endl;
    
    for (auto regWeb : registerToWebs){
        for (int i = 0; i < regWeb.second.size(); i++){
            ss << "r" << regWeb.first << ": " << "web" << regWeb.second[i] << std::endl;
        }
    }
    
    ofstream f("output.txt");
    if (!f.is_open()) return -1;
    f << ss.str();
    f.close();
    return 0;
}

