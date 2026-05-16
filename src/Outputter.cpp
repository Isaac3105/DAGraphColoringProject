/**
 * @file Outputter.cpp
 * @brief Implementação da exportação do resultado de alocação para ficheiro.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "../lib/Data.h"
#include "Outputter.h"
#include "Runner.h"

using std::ofstream;

int Outputter::createFile(std::string filename) {
    std::stringstream ss;
    ss << "# Total number of webs followed by the listing of the program points of each one" << std::endl << "# program points in each web are sorted in ascending order" << std::endl;
    
    ss << "Webs: " << Data::listWebs.size() << std::endl;

    for (int i = 0; i < Data::listWebs.size(); i++){
        ss << Data::listWebs[i].name << ": ";
        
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
    int maxReg = -1;
    
    for (int i = 0; i < Data::listWebs.size(); i++){
        auto vertex = Data::g->findVertex(Data::listWebs[i].id);
        if (vertex != nullptr){
            int color = vertex->getNum();
            registerToWebs[color].push_back(i);
            maxReg = std::max(maxReg, color);
        }
    }
    
    ss << "registers: " << (maxReg >= 0 ? maxReg + 1 : 0) << std::endl;
    
    for (auto regWeb : registerToWebs){
        for (int i = 0; i < regWeb.second.size(); i++){
            if (regWeb.first < 0) continue;
            ss << "r" << regWeb.first << ": " << Data::listWebs[regWeb.second[i]].name << std::endl;
        }
    }
    
    if (Data::algorithmType == "spilling"){
        ss << "# Spilled webs" << std::endl;
        ss << "spilled: ";
        int spilledCount = 0;
        for (int i = 0; i < Data::listWebs.size(); i++){
            auto vertex = Data::g->findVertex(Data::listWebs[i].id);
            if (vertex != nullptr && vertex->getNum() == -2){
                if (spilledCount > 0) ss << ",";
                ss << Data::listWebs[i].name;
                spilledCount++;
            }
        }
        if (spilledCount == 0) ss << "none";
        ss << std::endl;
    }
    
    if (Data::algorithmType == "splitting"){
        ss << "# Split webs" << std::endl;
        ss << "split: ";
        if (Data::listSplitWebs.empty()) {
            ss << "none";
        } else {
            for (int i = 0; i < Data::listSplitWebs.size(); i++){
                if (i > 0) ss << ",";
                ss << Data::listSplitWebs[i];
            }
        }
        ss << std::endl;
    }

    ofstream f(filename);
    if (!f.is_open()) return -1;
    f << ss.str();
    f.close();
    return 0;
}

