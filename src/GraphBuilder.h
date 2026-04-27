/**
 * @file GraphBuilder.h
 * @brief Definição da classe responsável pela construção inicial do grafo.
 * * Projeto: Organização de Conferências Científicas (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ1_T13_G05
 */

#ifndef MAX_FLOW_DA_GRAPHBUILDER_H
#define MAX_FLOW_DA_GRAPHBUILDER_H
#include "../lib/Graph.h"
#include "../lib/Data.h"
#include <string>
#include <map>
#include <vector>

using std::map;
using std::pair;
using std::string;
using std::to_string;
using std::vector;

/**
 * @brief Classe utilizada para instanciar e povoar o grafo bipartido.
 * * É responsável por criar os vértices (revisores, submissões, super source e super sink)
 * e as respetivas arestas com as capacidades adequadas, formando a rede de fluxo que será resolvida.
 */
class GraphBuilder
{
public:
    /**
     * @brief Construtor padrão da classe GraphBuilder.
     */
    GraphBuilder(){}

    /**
     * @brief Constrói o grafo adicionando os vértices e arestas necessários.
     * * Utiliza o mapa de ligações para conectar cada submissão (ligada à Super Source) aos 
     * revisores aptos (ligados ao Super Sink), atribuindo os pesos/capacidades a cada aresta.
     * @complexity O(F * R), onde F é o número de ficheiros/submissões e R é o número de revisores possíveis por ficheiro.
     * * @param myGraph Apontador para o grafo vazio onde a rede será construída.
     * @param linking Apontador para o mapa que relaciona cada ficheiro aos seus possíveis revisores.
     * @return int Retorna um código de estado (ex: 0 para sucesso).
     */
    int builder (Graph<string> *myGraph, map<file, vector<reviewer>> *linking);
};


#endif //MAX_FLOW_DA_GRAPHBUILDER_H
