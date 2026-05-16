/**
 * @file Data.cpp
 * @brief Definição das variáveis estáticas da classe Data.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#include "Data.h"

vector<struct live_range> Data::listLiveRanges;
vector<struct web> Data::listWebs;
std::map<struct web, std::set<struct web>> Data::listEdges;
int Data::numRegisters;
std::string Data::algorithmType;
int Data::algorithmLimit = -1;
int Data::nextWebIndex = 0;
vector<string> Data::listSplitWebs;
Graph<int>* Data::g;
std::map<int, vector<web>> Data::dictLinha;
