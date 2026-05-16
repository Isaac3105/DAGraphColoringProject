/**
 * @file Builder.h
 * @brief Definição da classe responsável pela construção de webs, arestas e grafo de interferência.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef GRAPH_COLORING_DA_BUILDER_H
#define GRAPH_COLORING_DA_BUILDER_H
#include "../lib/Graph.h"
#include "../lib/Data.h"
#include <string>
#include <map>
#include <vector>
#include <set>

using std::map;
using std::pair;
using std::string;
using std::to_string;
using std::vector;
using std::set;

/**
 * @brief Constrói webs a partir de live ranges, arestas de interferência e o grafo final.
 * * Utiliza UFDS para fundir intervalos da mesma variável e gera o grafo onde cada vértice
 * é uma web e cada aresta representa interferência simultânea de registos.
 */
class Builder
{
public:
    /**
     * @brief Construtor padrão da classe Builder.
     * @complexity O(1) — tempo constante.
     */
    Builder(){}

    /**
     * @brief Instancia o grafo de interferência a partir de Data::listWebs e Data::listEdges.
     * * Cria um vértice por web e adiciona arestas entre pares que interferem.
     * @complexity O(n + a) — n webs, a arestas de interferência.
     * @return 0 em caso de sucesso.
     */
    int graphBuilder();

    /**
     * @brief Funde live ranges sobrepostos da mesma variável em webs (teias).
     * * Agrupa por linha, liga intervalos da mesma variável no UFDS e gera uma web por componente.
     * @complexity O(l) — l é o total de linhas nos live ranges (poucos intervalos por linha na prática).
     * @return 0 em caso de sucesso.
     */
    int webBuilder();

    /**
     * @brief Constrói o mapa de interferência entre webs (Data::listEdges e Data::dictLinha).
     * * Duas webs na mesma linha interferem exceto quando uma termina e a outra começa nessa linha.
     * @complexity O(l) — l é o número de linhas do programa; em cada linha compara pares de webs.
     * @return 0 em caso de sucesso.
     */
    int edgeBuilder();
};


#endif //GRAPH_COLORING_DA_BUILDER_H
