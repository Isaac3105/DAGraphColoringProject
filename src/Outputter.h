/**
 * @file Outputter.h
 * @brief Definição da classe responsável por exportar os resultados para ficheiro.
 * * Projeto: Coloração de Grafos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef GRAPH_COLORING_DA_OUTPUTTER
#define GRAPH_COLORING_DA_OUTPUTTER

#include <iostream>
#include <string>
#include "../lib/Graph.h"

class Outputter {
  public:
    int createFile(Graph<int>* g);
};

#endif /* GRAPH_COLORING_DA_OUTPUTTER */