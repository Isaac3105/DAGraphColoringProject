/**
 * @file Data.h
 * @brief Definição das estruturas de dados principais e da classe estática Data.
 * * Este ficheiro agrupa as estruturas fundamentais (ficheiros/submissões, revisores, parâmetros e controlo) 
 * utilizadas em todo o programa, servindo como uma base de dados global em memória.
 * * Projeto: Organização de Conferências Científicas (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ1_T13_G05
 */

#ifndef MAXFLOW_PROJECT_DATA
#define MAXFLOW_PROJECT_DATA

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include "UFDS.h"
#include <set>
#include "Graph.h"
#include <map>

//Macros
#define ReviewerThemeDefault -1
#define FileThemeDefault -2
#define SuperNodeDefault -3

using std::string;
using std::vector;


struct live_range
{
  int id;
  string varName;
  std::set<int> allLines;
  std::set<int> startLine;
  std::set<int> endLine;
  UFDS* myUFDS;

  /**
   * @brief Operador de comparação para ordenação de submissões.
   * * Permite ordenar as submissões com base no seu identificador (id).
   * * @param f Referência para o objeto file a comparar.
   * @return true se o id atual for menor que o id do ficheiro f, false caso contrário.
   */
  bool operator<(const live_range& f) const {
    return this->id < f.id;
  }
};



struct web
{
  int id;
  string name;
  string varName;
  std::set<int> allLines;
  std::set<int> startLine;
  std::set<int> endLine;
  bool operator<(const web& f) const {
    return this->id < f.id;
  }

};

/**
 * @brief Classe global de acesso aos dados do projeto.
 * * Trata-se de uma classe estática utilizada para armazenar e aceder facilmente 
 * às listas de revisores, submissões e aos parâmetros/controlos em todo o projeto.
 */
class Data 
{
  public:
  static vector<struct live_range> listLiveRanges;
  static vector<struct web> listWebs;
  static std::map<struct web, std::set<struct web>> listEdges;
  static int numRegisters;
  static std::string algorithmType;
  static int algorithmLimit;
  static int nextWebIndex;
  static vector<string> listSplitWebs;
  static Graph<int>* g;
  static std::map<int, vector<web>> dictLinha;
};

#endif /* MAXFLOW_PROJECT_DATA */