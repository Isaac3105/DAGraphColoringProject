/**
 * @file Runner.h
 * @brief Definição da classe responsável pela execução dos algoritmos de coloração e alocação de registos.
 * * Engloba a lógica principal do projeto: simplificação do grafo de interferência, coloração
 * (básica, DSATUR, spilling, splitting) e atribuição de registos às webs.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef GRAPH_COLORING_PROJECT_RUNNER
#define GRAPH_COLORING_PROJECT_RUNNER

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <map>

#include "../lib/Graph.h"
#include "../lib/Data.h"

/************************* Runner  **************************/

/**
 * @brief Classe que orquestra a coloração do grafo de interferência e a alocação de registos.
 * * Consoante Data::algorithmType, executa coloração livre (basic + DSATUR), alocação básica,
 * spilling (derrama para memória) ou splitting (divisão de live ranges).
 */
class Runner {
public:

    /**
     * @brief Indica se a construção do grafo e a alocação terminaram com sucesso.
     */
    static bool buildSuccess;

    /**
     * @brief Construtor padrão da classe Runner.
     * @complexity O(1).
     */
    Runner();

    /**
     * @brief Executa o algoritmo de alocação configurado em Data::algorithmType.
     * * Despacha para runBasic, runSpilling, runSplitting ou modo "free" (compara basic e DSATUR).
     * @complexity Depende do modo: O(V+E) por passagem de simplificação; spilling/splitting podem
     * repetir até O(V) vezes com reconstrução do grafo no splitting.
     * @return 0 se a alocação for bem-sucedida dentro dos limites, 1 em caso de falha ou limite excedido.
     */
    int run();

    /**
     * @brief Função reservada para mapeamento auxiliar (não implementada neste projeto).
     * @complexity O(1).
     * @return 1 (não implementado).
     */
    int mapper();

private:

    /**
     * @brief Seleciona o vértice não processado com maior grau efetivo.
     * @complexity O(V).
     * @param currentDegrees Mapa vértice -> grau atual no grafo de interferência.
     * @return Ponteiro para o vértice de maior grau, ou nullptr se todos estiverem processados.
     */
    Vertex<int>* getMaxNode(std::map<Vertex<int>*, int>& currentDegrees);

    /**
     * @brief Ordena vértices por grau decrescente (para escolha de candidatos a split).
     * @complexity O(V log V).
     * @param vertexSet Conjunto de vértices a ordenar.
     * @param currentDegrees Mapa vértice -> grau atual.
     * @return Cópia do vetor ordenado por grau decrescente.
     */
    std::vector<Vertex<int>*> sortNodes(std::vector<Vertex<int>*> vertexSet,
                                        std::map<Vertex<int>*, int>& currentDegrees);

    /**
     * @brief Divide o live range (web) quando a alocação fica bloqueada.
     * * Calcula pesos cumulativos de interferência por linha, escolhe uma linha de corte e substitui
     * a web por duas sub-webs, atualizando incrementalmente dictLinha, listEdges e o grafo nas linhas afetadas.
     * @complexity O(L · n̄ + Σ_{l∈L} n_l + deg(curWeb)), onde L é o número de linhas da web dividida,
     * n_l webs na linha l e n̄ o tamanho médio de dictLinha[l]; evita reconstrução global O(Σ n_l² + V + E).
     * @param maxNode Vértice da web a dividir.
     * @param currentDegrees Mapa grau atual de cada vértice no grafo.
     * @param totalVertices Referência ao número total de vértices (atualizada após o split).
     * @param vertexSet Conjunto de vértices do grafo (atualizado após o split).
     * @param again Flag indicando que o ciclo de simplificação deve recomeçar.
     * @param force Se true, ignora padrões de interferência ambíguos e força a divisão.
     * @return 0 se o split foi aplicado, 1 se o padrão impede o split, 2 se a web tem uma só linha.
     */
    int splitting(Vertex<int>* maxNode, std::map<Vertex<int>*, int>& currentDegrees,
                  int& totalVertices, std::vector<Vertex<int>*>& vertexSet, bool& again, bool force);

    /**
     * @brief Coloração por simplificação (menor grau primeiro) sem limite de registos.
     * * Remove vértices de menor grau empilhando-os e, na fase de coloração, atribui a menor cor disponível.
     * @complexity O(V² + E) no pior caso pela seleção repetida do mínimo grau.
     * @param g Grafo de interferência a colorir.
     * @return Número de cores (registos) utilizadas.
     */
    int runBasicFree(Graph<int>* g);

    /**
     * @brief Coloração DSATUR (maior grau de saturação, desempate por grau) sem limite de registos.
     * @complexity O(V² + E) no pior caso pelo cálculo da saturação em cada iteração.
     * @param g Grafo de interferência a colorir.
     * @return Número de cores (registos) utilizadas.
     */
    int runDSaturFree(Graph<int>* g);

    /**
     * @brief Alocação básica com k registos (simplificação estilo Chaitin).
     * * Remove apenas vértices com grau < k; falha se nenhum puder ser removido.
     * @complexity O(V · (V + E)) no pior caso.
     * @return 0 se todos receberem registo em [0, k-1], 1 se a alocação falhar.
     */
    int runBasic();

    /**
     * @brief Alocação com spilling: quando bloqueado, marca o vértice de maior grau como spilled (-2).
     * * Respeita Data::algorithmLimit no número máximo de spills.
     * @complexity O(V · (V + E)) no pior caso, com até V spills.
     * @return 0 em sucesso, 1 se exceder o limite ou não for possível concluir.
     */
    int runSpilling();

    /**
     * @brief Alocação com splitting: quando bloqueado, divide webs por linha de corte de interferência.
     * * Tenta split em vértices ordenados por grau; força split no maior se necessário.
     * @complexity O(S · (L · n̄ + Σ_{l∈L} n_l) + V · (V + E)), onde S é o número de splits e L/n_l referem-se à web dividida em cada split.
     * @return 0 em sucesso, 1 se exceder Data::algorithmLimit ou o split falhar.
     */
    int runSplitting();
};

#endif /* GRAPH_COLORING_PROJECT_RUNNER */
