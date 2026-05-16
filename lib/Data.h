/**
 * @file Data.h
 * @brief Definição das estruturas de dados principais e da classe estática Data.
 * * Este ficheiro agrupa as estruturas fundamentais (live ranges, webs/teias de interferência)
 * e o estado global utilizado em todo o programa para alocação de registos por coloração de grafos.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef GRAPH_COLORING_PROJECT_DATA
#define GRAPH_COLORING_PROJECT_DATA

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include "UFDS.h"
#include "Graph.h"

/** @brief Valor por omissão para temas de revisor (macro legada, não utilizada neste projeto). */
#define ReviewerThemeDefault -1
/** @brief Valor por omissão para temas de ficheiro (macro legada, não utilizada neste projeto). */
#define FileThemeDefault -2
/** @brief Identificador por omissão do super-nó (macro legada, não utilizada neste projeto). */
#define SuperNodeDefault -3

using std::string;
using std::vector;

/**
 * @brief Representa um intervalo de vida (live range) de uma variável num programa.
 * * Armazena o identificador, o nome da variável, o conjunto de linhas onde está viva,
 * as linhas de início (+) e fim (-) do intervalo, e o UFDS partilhado entre intervalos
 * da mesma variável para fusão posterior em webs.
 */
struct live_range
{
  int id;
  string varName;
  std::set<int> allLines;
  std::set<int> startLine;
  std::set<int> endLine;
  UFDS* myUFDS;

  /**
   * @brief Operador de comparação para ordenação de live ranges.
   * * Permite ordenar os intervalos com base no identificador (id).
   * @complexity O(1) — tempo constante.
   * @param f Referência ao live range a comparar.
   * @return true se o id atual for menor que o id de f, false caso contrário.
   */
  bool operator<(const live_range& f) const {
    return this->id < f.id;
  }
};

/**
 * @brief Representa uma teia (web) de interferência após fusão de live ranges.
 * * Uma web agrupa linhas e pontos de programa onde variáveis simultâneas competem
 * pelo mesmo registo físico; cada web corresponde a um vértice no grafo de interferência.
 */
struct web
{
  int id;
  string name;
  string varName;
  std::set<int> allLines;
  std::set<int> startLine;
  std::set<int> endLine;

  /**
   * @brief Operador de comparação para ordenação de webs.
   * * Permite ordenar as teias com base no identificador (id).
   * @complexity O(1) — tempo constante.
   * @param f Referência à web a comparar.
   * @return true se o id atual for menor que o id de f, false caso contrário.
   */
  bool operator<(const web& f) const {
    return this->id < f.id;
  }

};

/**
 * @brief Classe global de acesso aos dados do projeto.
 * * Armazena estaticamente live ranges, webs, arestas de interferência, o grafo de alocação,
 * parâmetros do algoritmo (número de registos, tipo e limite) e estruturas auxiliares.
 */
class Data 
{
  public:
  /** @brief Lista de todos os live ranges carregados a partir do ficheiro de intervalos. */
  static vector<struct live_range> listLiveRanges;
  /** @brief Lista de webs (teias) construídas a partir dos live ranges fundidos. */
  static vector<struct web> listWebs;
  /** @brief Mapa de adjacência: cada web para o conjunto de webs com as quais interfere. */
  static std::map<struct web, std::set<struct web>> listEdges;
  /** @brief Número de registos físicos disponíveis (k na coloração). */
  static int numRegisters;
  /** @brief Tipo de algoritmo: "basic", "free", "spilling" ou "splitting". */
  static std::string algorithmType;
  /** @brief Limite de spills/splits (-1 significa sem limite). */
  static int algorithmLimit;
  /** @brief Índice do próximo identificador de web a atribuir. */
  static int nextWebIndex;
  /** @brief Nomes das webs que foram divididas (split) durante a execução. */
  static vector<string> listSplitWebs;
  /** @brief Grafo de interferência onde cada vértice é uma web e a cor é o registo atribuído. */
  static Graph<int>* g;
  /** @brief Mapa linha -> lista de webs vivas nessa linha (índice para construção de arestas). */
  static std::map<int, vector<web>> dictLinha;
};

#endif /* GRAPH_COLORING_PROJECT_DATA */
