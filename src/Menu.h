/**
 * @file Menu.h
 * @brief Definição da interface de utilizador baseada em terminal.
 * * Contém a declaração da classe Menu responsável por orquestrar a interação
 * com o utilizador, chamando os parsers, builders e o runner.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#ifndef GRAPH_COLORING_PROJECT_MENU
#define GRAPH_COLORING_PROJECT_MENU

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <sstream>

#include "Runner.h"
#include "Parser.h"
#include "Builder.h"
#include "../lib/Data.h"


/************************* Menu  **************************/

/**
 * @brief Classe principal de interação com o sistema.
 * * Controla os fluxos de ecrã do utilizador, a leitura das opções e a chamada
 * subsequente dos diferentes serviços (leitura de datasets, construção do grafo e execução).
 */
class Menu {
public:
    /**
     * @brief Construtor da classe Menu.
     * * Inicializa os ponteiros Parser, Builder e Runner.
     * @complexity O(1) — tempo constante.
     */
    Menu();

    /**
     * @brief Inicia o ciclo principal de execução do Menu.
     * * Apresenta continuamente as opções disponíveis no terminal até que o utilizador
     * decida terminar a aplicação. Trata e encaminha a escolha do utilizador.
     * @complexity Depende do utilizador — corre até escolher sair.
     */
    void run() const;

private:
    Parser* parser;
    Builder* builder;
    Runner* runner;

    /**
     * @brief Menu para carregar o ficheiro de live ranges.
     * @complexity O(t) — t é o tamanho do ficheiro lido.
     */
    void readRangesMenu() const;

    /**
     * @brief Menu para carregar o ficheiro de registos e algoritmo.
     * @complexity O(t) — t é o tamanho do ficheiro lido.
     */
    void readRegistersMenu() const;

    /**
     * @brief Menu para construir o grafo de interferência (arestas + vértices).
     * @complexity O(n + a) — igual a edgeBuilder + graphBuilder.
     */
    void buildGraphMenu() const;

    /**
     * @brief Menu para construir webs a partir dos live ranges carregados.
     * @complexity O(l) — igual a webBuilder.
     */
    void buildWebsMenu() const;

    /**
     * @brief Exibe os live ranges atualmente carregados.
     * @complexity O(r) — r é o número de live ranges.
     */
    void showRangesMenu() const;

    /**
     * @brief Exibe o número de registos e o tipo de algoritmo configurado.
     * @complexity O(1) — tempo constante.
     */
    void showRegistersMenu() const;

    /**
     * @brief Exibe as webs construídas e as respetivas linhas.
     * @complexity O(n) — n é o número de webs.
     */
    void showWebsMenu() const;

    /**
     * @brief Executa o algoritmo de alocação com backup do estado em caso de falha.
     * @complexity Igual a Runner::run.
     */
    void runProgramMenu() const;

    /**
     * @brief Apresenta a coloração/atribuição de registos por vértice do grafo.
     * @complexity O(n) — n é o número de webs.
     */
    void showResultsMenu() const;
};

#endif /* GRAPH_COLORING_PROJECT_MENU */
