/**
 * @file Menu.h
 * @brief Definição da interface de utilizador baseada em terminal.
 * * Contém a declaração da classe Menu responsável por orquestrar a interação 
 * com o utilizador, chamando os parsers, construtores de grafos e runners.
 * * Projeto: Organização de Conferências Científicas (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ1_T13_G05
 */

#ifndef MAXFLOW_PROJECT_MENU
#define MAXFLOW_PROJECT_MENU

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <sstream>

#include "Runner.h"
#include "Parser.h"
#include "GraphBuilder.h"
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
     * * Inicializa os ponteiros e objetos necessários para o funcionamento (Parser, Builder, Runner).
     */
    Menu();

    /**
     * @brief Inicia o ciclo principal de execução do Menu.
     * * Apresenta continuamente as opções disponíveis no terminal até que o utilizador
     * decida terminar a aplicação. Trata e encaminha a escolha do utilizador.
     */
    void run() const;

private:
    Parser* parser;
    GraphBuilder* builder;
    Runner* runner;

    /**
     * @brief Menu para o carregamento dos ficheiros (datasets).
     */
    void readFileMenu() const;

    /**
     * @brief Exibe o menu associado às submissões.
     */
    void showSumbissionsMenu() const;

    /**
     * @brief Exibe o menu com as informações sobre os revisores.
     */
    void showReviewersMenu() const;

    /**
     * @brief Exibe e permite gerir o menu dos parâmetros do modelo.
     */
    void showParametersMenu() const;

    /**
     * @brief Exibe e permite alterar as variáveis de controlo de execução do programa.
     */
    void showControlMenu() const;

    /**
     * @brief Despoleta o processo de construção do grafo bipartido.
     */
    void buildGraphMenu() const;

    /**
     * @brief Executa os algoritmos principais (Edmonds-Karp) a partir da interface do menu.
     */
    void runProgramMenu() const;

    /**
     * @brief Apresenta os resultados finais gerados pelo modelo.
     */
    void showResultsMenu() const;
};

#endif /* MAXFLOW_PROJECT_MENU */