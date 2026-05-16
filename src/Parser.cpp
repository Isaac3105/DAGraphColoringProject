/**
 * @file Parser.cpp
 * @brief Implementação da leitura de ficheiros de live ranges e configuração de registos.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#include <string>
#include <fstream>
#include <sstream>
#include <cctype>
#include "../lib/Data.h"
#include "Parser.h"

using std::ifstream;

/**
 * @brief Remove espaços em branco no início e no fim de uma string.
 * @complexity O(n), onde n é o comprimento da string.
 * @param value String de entrada.
 * @return Cópia da string sem espaços à esquerda e à direita.
 */
static std::string trim(const std::string &value) {
  size_t start = 0;
  size_t end = value.size();

  while (start < end && std::isspace(static_cast<unsigned char>(value[start]))) start++;
  while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) end--;

  return value.substr(start, end - start);
}

int Parser::readRanges(string filename) {
  ifstream f(filename);
  if (!f.is_open()) {
    return -1;
  }

  std::map<string,int> namesTimes = {};
  std::map<string,UFDS*> namesUFDS = {};

  string line = "initial";

  while(getline(f,line)){
    if(line[0] == '#') {continue;}
    struct live_range var;

    std::stringstream ss(line);
    std::string field;

    int iteration = 0;
    while(std::getline(ss,field,':')){
      if(iteration == 0){var.varName = field;}
      if(iteration == 1){
        
        field = trim(field);
        std::stringstream ss2(field);
        std::string line;

        std::set<int> allLines = {};
        std::set<int> startLine = {};
        std::set<int> endLine = {};
        while(std::getline(ss2,line,',')){
          if(!line.empty() && line.back() == '+'){startLine.insert(std::stoi(line));}
          if(!line.empty() && line.back() == '-'){endLine.insert(std::stoi(line));}
          allLines.insert(std::stoi(line));
        }

        var.allLines = allLines;
        var.startLine = startLine;
        var.endLine = endLine;
      }
      iteration++;
    }

    if(namesTimes.find(var.varName) == namesTimes.end()){
      namesTimes[var.varName] = 1;
    }
    else{
      namesTimes[var.varName] += 1;
    }

    var.id = namesTimes[var.varName]-1;

    Data::listLiveRanges.push_back(var);
  }

  for(live_range& lv : Data::listLiveRanges){
    if(namesUFDS.find(lv.varName) == namesUFDS.end()){
      namesUFDS[lv.varName] = new UFDS(namesTimes[lv.varName]);
    }
    lv.myUFDS = namesUFDS[lv.varName];
  }

  f.close();
  return 0;
}

int Parser::readRegisters(string filename) {
  ifstream f(filename);
  if (!f.is_open()) {
    return -1;
  }

  string line = "initial";

  while(getline(f,line)){
    if(line[0] == '#') {continue;}
    struct live_range var;

    std::stringstream ss(line);
    std::string field;

    bool rOrA = false; // 0 means registers, 1 means algorithm

    while(std::getline(ss,field,':')){
      if(field == "registers"){
        rOrA = false;
        continue;
      }
      if(field == "algorithm"){
        rOrA = true;
        continue;
      }
      if(!rOrA){
        field = trim(field);
        Data::numRegisters = std::stoi(field);
      }
      if(rOrA){
        field = trim(field);
        size_t commaPos = field.find(',');
        if (commaPos != std::string::npos) {
            Data::algorithmType = trim(field.substr(0, commaPos));
            Data::algorithmLimit = std::stoi(trim(field.substr(commaPos + 1)));
        } else {
            Data::algorithmType = field;
            Data::algorithmLimit = -1;
        }
      }
    }
  }

  f.close();
  return 0;
}
