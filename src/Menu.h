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
    Builder* builder;
    Runner* runner;

    void readRangesMenu() const;

    void readRegistersMenu() const;

    void buildGraphMenu() const;
    
    void buildWebsMenu() const;

    void showRangesMenu() const;

    void showRegistersMenu() const;
    
    void showWebsMenu() const;

    void runProgramMenu() const;

    void showResultsMenu() const;
};

#endif /* GRAPH_COLORING_PROJECT_MENU */