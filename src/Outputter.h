/**
 * @file Outputter.h
 * @brief Definição da classe responsável por exportar os resultados para ficheiro.
 * * Projeto: Organização de Conferências Científicas (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ1_T13_G05
 */

#ifndef MAXFLOW_PROJECT_OUTPUTTER
#define MAXFLOW_PROJECT_OUTPUTTER

#include <iostream>
#include <string>
#include "../lib/Graph.h"

/**
 * @brief Classe que lida com a geração dos ficheiros de saída (Output).
 * * Analisa o grafo final após a execução dos algoritmos de fluxo e escreve as 
 * atribuições definitivas (quem revê o quê) num ficheiro no formato especificado.
 */
class Outputter {
  public:
    /**
     * @brief Cria o ficheiro de resultados lendo o fluxo atual do grafo.
     * * Percorre o grafo para identificar quais as arestas entre submissões e revisores 
     * que contêm fluxo efetivo e regista essas ligações no ficheiro `.csv` de output.
     * @complexity O(V + E), onde V é o número de vértices e E o número de arestas do grafo.
     * * @param g Apontador para o grafo do qual serão extraídos os dados de fluxo final.
     * @return int Retorna um código de estado (ex: 0 para sucesso ou outro valor caso falhe a escrita).
     */
    int createFile(Graph<std::string>* g);
};

#endif /* MAXFLOW_PROJECT_OUTPUTTER */