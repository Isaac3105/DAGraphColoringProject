/**
 * @file Outputter.h
 * @brief Definição da classe responsável por exportar os resultados para ficheiro.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef GRAPH_COLORING_DA_OUTPUTTER
#define GRAPH_COLORING_DA_OUTPUTTER

#include <string>

/**
 * @brief Classe que gera o ficheiro de saída com webs e atribuição de registos.
 * * Formata a listagem de webs, o número de registos usados e, consoante o algoritmo,
 * webs com spill (-2) ou split.
 */
class Outputter {
  public:
  /**
   * @brief Cria o ficheiro de alocação a partir do estado atual em Data.
   * * Escreve webs com pontos de programa, mapeamento registo->web e secções spilled/split se aplicável.
   * @complexity O(V + W), onde V é o número de vértices do grafo e W o número de webs.
   * @param filename Caminho do ficheiro de saída (por omissão "output.txt").
   * @return 0 em sucesso, -1 se não for possível abrir o ficheiro para escrita.
   */
  int createFile(std::string filename = "output.txt");
};

#endif /* GRAPH_COLORING_DA_OUTPUTTER */
