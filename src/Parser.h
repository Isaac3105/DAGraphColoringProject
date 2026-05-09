/**
 * @file Parser.h
 * @brief Definição da classe responsável pela leitura e processamento dos ficheiros de dados.
 * * Projeto: Organização de Conferências Científicas (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ1_T13_G05
 */

#ifndef MAXFLOW_PROJECT_PARSER
#define MAXFLOW_PROJECT_PARSER

#include <iostream>
#include <string>
#include "../lib/UFDS.h"

class Parser {
  public: 
    /**
     * @brief Lê e extrai os dados do ficheiro de texto especificado.
     * * Abre o ficheiro, percorre-o linha a linha separando os valores formatados, 
     * e povoa as estruturas de dados adequadas para a execução do programa.
     * @complexity O(N), onde N é o número de linhas (registos) do ficheiro a ser lido.
     * * @param filename O caminho/nome do diretório e ficheiro a ser processado.
     * @return int Código de estado da operação (ex: 0 para sucesso, outro valor para falha de leitura).
     */
    int readRanges(std::string filename);
    int readRegisters(std::string filename);
};

#endif /* MAXFLOW_PROJECT_PARSER */