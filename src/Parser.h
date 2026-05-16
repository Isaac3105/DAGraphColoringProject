/**
 * @file Parser.h
 * @brief Definição da classe responsável pela leitura dos ficheiros de intervalos e registos.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef GRAPH_COLORING_PROJECT_PARSER
#define GRAPH_COLORING_PROJECT_PARSER

#include <iostream>
#include <string>
#include "../lib/UFDS.h"

/**
 * @brief Lê e interpreta ficheiros de entrada do formato do projeto (ranges e registers).
 */
class Parser {
  public:
    /**
     * @brief Lê o ficheiro de live ranges e preenche Data::listLiveRanges.
     * * Cada linha descreve uma variável, linhas vivas e marcadores de início (+) e fim (-).
     * Atribui ids por variável e associa um UFDS partilhado por nome de variável.
     * @complexity O(N · L), onde N é o número de linhas do ficheiro e L o tamanho médio de cada registo.
     * @param filename Caminho do ficheiro de intervalos de vida.
     * @return 0 em sucesso, -1 se o ficheiro não puder ser aberto.
     */
    int readRanges(std::string filename);

    /**
     * @brief Lê o ficheiro de configuração de registos e algoritmo.
     * * Extrai Data::numRegisters, Data::algorithmType e opcionalmente Data::algorithmLimit.
     * @complexity O(N), onde N é o número de linhas do ficheiro.
     * @param filename Caminho do ficheiro de registos/algoritmo.
     * @return 0 em sucesso, -1 se o ficheiro não puder ser aberto.
     */
    int readRegisters(std::string filename);
};

#endif /* GRAPH_COLORING_PROJECT_PARSER */
