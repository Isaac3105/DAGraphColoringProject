/**
 * @file Runner.h
 * @brief Definição da classe responsável pela execução dos algoritmos de fluxo e análise de risco.
 * * Engloba a lógica principal do projeto, aplicando o algoritmo de Edmonds-Karp e gerindo 
 * as diferentes etapas de análise de risco (k=0, k=1, k>1) para a verificação das submissões.
 * * Projeto: Organização de Conferências Científicas (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ1_T13_G05
 */

#ifndef MAXFLOW_PROJECT_RUNNER
#define MAXFLOW_PROJECT_RUNNER

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <map>

#include "../lib/Graph.h"
#include "../lib/Data.h"

/**
 * @brief Splits the live range (web) of maxNode into two sub-ranges along a weighted line boundary.
 * @return 0 on success, 1 if the interference pattern cannot be split.
 */
int splitting(Vertex<int>* maxNode, std::map<Vertex<int> *, int>& currentDegrees,
              int& totalVertices, std::vector<Vertex<int>*>& vertexSet, bool& again, bool force);

/************************* Runner  **************************/

/**
 * @brief Classe que orquestra a execução da rede de fluxo e distribuição das revisões.
 * * Executa o fluxo máximo para atribuição inicial e testa conjuntos de revisores "críticos"
 * (análise de risco) para verificar a robustez do emparelhamento gerado.
 */
class Runner {
public:

    /**
     * @brief Variável estática responsável por identificar se o grafo foi corretamente construído.
     * * Valida se todas as submissões alcançaram o número de revisões solicitadas.
     */
    static bool buildSuccess;

    /**
     * @brief Construtor padrão da classe Runner.
     * * Inicializa a instância instanciando um novo grafo genérico de strings.
     */
    Runner();

    /**
     * @brief Executa os algoritmos principais dependendo do nível de risco configurado (k).
     * * Aplica primeiro o Edmonds-Karp (maximum flow) verificando se o fluxo final iguala o peso. 
     * Se k=1 ou k>1, efetua a análise de risco percorrendo revisores e redirecionando fluxos caso necessário.
     * @complexity Para k=1 a complexidade real é O((V+E)²), pois o recálculo DFSEdmonds opera numa deep-copy.
     * * @return 0 se as atribuições cumprirem os requisitos e a rede for segura, 1 (ou >0) se ocorrer falha na distribuição.
     */
    int run();
    
    /**
     * @brief Mapeia as ligações viáveis entre submissões (files) e os seus potenciais revisores.
     * * Cria um dicionário cujas chaves são ficheiros e os valores são os revisores capazes de o avaliar.
     * * @param m Referência ao dicionário (map) a ser preenchido com as correspondências (file -> revisores).
     * @return 0 se o mapeamento for bem-sucedido, -1 se houver parâmetros inválidos.
     */
    int mapper();
};

#endif /* MAXFLOW_PROJECT_RUNNER */