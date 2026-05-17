/**
 * @file main.cpp
 * @brief Ponto de entrada da aplicação de alocação de registos por coloração de grafos.
 * * Suporta modo interativo (sem argumentos) e modo batch (-b ranges registers output).
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#include <iostream>
#include <string>

#include "Graph.h"
#include "Menu.h"
#include "Outputter.h"
#include "Parser.h"
#include "Builder.h"
#include "Runner.h"

/**
 * @brief Inicia o programa em modo menu ou em modo batch.
 * * Sem argumentos: lança Menu::run(). Com -b: lê ficheiros, constrói grafo, executa Runner
 * e grava o resultado via Outputter; em falha restaura o estado anterior.
 * @complexity Modo batch: O(T_run), onde T_run é o custo dominante de Runner::run (tipicamente O(V²)).
 * @param argc Número de argumentos da linha de comandos.
 * @param argv Argumentos: vazio (menu) ou -b, ficheiro ranges, ficheiro registers, ficheiro saída.
 * @return 0 em sucesso no modo menu; no batch termina com EXIT_FAILURE em erro.
 */
int main(int argc, char const *argv[])
{
    if (argc == 1)
    {
        Menu *menu = new Menu();
        menu->run();
    }
    else if (argc == 5 && std::string(argv[1]) == "-b")
    {
        Parser *parser = new Parser();
        if (parser->readRanges(argv[2]) != 0) {
            std::cerr << "Error: Could not read ranges file: " << argv[2] << std::endl;
            exit(EXIT_FAILURE);
        }
        if (parser->readRegisters(argv[3]) != 0) {
            std::cerr << "Error: Could not read registers file: " << argv[3] << std::endl;
            exit(EXIT_FAILURE);
        }

        Builder *builder = new Builder();
        builder->webBuilder();
        builder->edgeBuilder();
        builder->graphBuilder();

        Runner *runner = new Runner();

        vector<struct live_range> listLiveRanges = Data::listLiveRanges;
        vector<struct web> listWebs = Data::listWebs;
        map<struct web, set<struct web>> listEdges = Data::listEdges;
        int numRegisters = Data::numRegisters;
        string algorithmType = Data::algorithmType;
        int algorithmLimit = Data::algorithmLimit;
        int nextWebIndex = Data::nextWebIndex;
        vector<string> listSplitWebs = Data::listSplitWebs;
        Graph<int>* graphBackup = new Graph<int>(copyGraphByValue(*Data::g));
        map<int, vector<web>> dictLinha = Data::dictLinha;

        int res = runner->run();

        if(res != 0){
            delete Data::g;
            Data::listLiveRanges = listLiveRanges;
            Data::listWebs = listWebs;
            Data::listEdges = listEdges;
            Data::numRegisters = numRegisters;
            Data::algorithmType = algorithmType;
            Data::algorithmLimit = algorithmLimit;
            Data::nextWebIndex = nextWebIndex;
            Data::listSplitWebs = listSplitWebs;
            Data::g = graphBackup;
            Data::dictLinha = dictLinha;
        } else {
            delete graphBackup;
        }
        
        Outputter *outputter = new Outputter();
        if (outputter->createFile(argv[4]) != 0) {
            std::cerr << "Error: Could not create output file: " << argv[4] << std::endl;
            exit(EXIT_FAILURE);
        }

        if (res != 0) {
            std::cerr << "Error: Register allocation failed or exceeded limits." << std::endl;
            exit(EXIT_FAILURE);
        }
        
        std::cout << "Run Successful! Output saved to: " << argv[4] << std::endl;
    }
    else
    {
        std::cerr << "Invalid arguments. Usage: Graph_Coloring_DA -b <ranges.txt> <registers.txt> <allocation.txt>" << std::endl;
        exit(EXIT_FAILURE);
    }
    return 0;
}
