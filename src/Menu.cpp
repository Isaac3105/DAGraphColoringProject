/**
 * @file Menu.cpp
 * @brief Implementação do menu interativo da aplicação.
 * * Projeto: Coloração de Grafos / Alocação de Registos (DA)
 * Autores: Antonio Faria, Dalton Djoesman, Isaac Santos
 * Grupo: DA2026_PRJ2_T13_G05
 */

#include "Menu.h"
#include "Builder.h"

Menu::Menu(){
    this->parser = new Parser();
    this->builder = new Builder();
    this->runner = new Runner();
}

void Menu::run() const
{
    int action = -1;
    while (action == -1)
    {
        while (action < 0 || action > 9)
        {
            action = -1;
            std::cout << "0. Exit" << std::endl;
            std::cout << "1. Read ranges file" << std::endl;
            std::cout << "2. Read registers file" << std::endl;
            std::cout << "3. Build webs" << std::endl;
            std::cout << "4. Show ranges" << std::endl;
            std::cout << "5. Show registers" << std::endl;
            std::cout << "6. Show webs" << std::endl;
            std::cout << "7. Build graph" << std::endl;
            std::cout << "8. Run Program" << std::endl;
            std::cout << "9. Show results" << std::endl;
            std::cout << "10. Outputter" << std::endl;
            std::string temp;
            if (!(std::cin >> temp)) return; // Handle EOF
            try
            {
                action = std::stoi(temp);
            }
            catch(const std::exception& e)
            {
                action = -1;
            }
        }
        if(action == 0){
            return;
        }
        else if(action == 1){
            readRangesMenu();
        }
        else if(action == 2){
            readRegistersMenu();
        }
        else if(action == 3){
            buildWebsMenu();
        }
        else if(action == 4){
            showRangesMenu();
        }
        else if(action == 5){
            showRegistersMenu();
        }
        else if(action == 6){
            showWebsMenu();
        }
        else if(action == 7) {
            buildGraphMenu();
        }
        else if(action == 8) {
            runProgramMenu();
        }
        else if(action == 9){
            showResultsMenu();
        }
        action = -1;
    }
}

void Menu::readRangesMenu() const{
    std::cout << std::endl;

    std::cout << "Write ranges filename" << std::endl;
    std::string filename;
    std::cin >> filename;

    std::cout << "Reading..." << std::endl;

    Data::listLiveRanges = {};
    Data::listWebs = {};
    Data::listEdges = {};
    Data::g = new Graph<int>();
    int retVal = parser->readRanges(filename);
    if(retVal == 0){std::cout << "Read successful" << std::endl;}
    else{std::cout << "Error" << std::endl;}
    std::cout << std::endl;
    return;
}

void Menu::readRegistersMenu() const{
    std::cout << std::endl;

    std::cout << "Write registers filename" << std::endl;
    std::string filename;
    std::cin >> filename;

    std::cout << "Reading..." << std::endl;

    Data::numRegisters = 0;
    Data::algorithmType = "none";
    int retVal = parser->readRegisters(filename);
    if(retVal == 0){std::cout << "Read successful" << std::endl;}
    else{std::cout << "Error" << std::endl;}
    std::cout << std::endl;
    return;
}

void Menu::showRangesMenu() const{
    std::cout << std::endl;
    if(Data::listLiveRanges.empty()){
        std::cout << "No ranges loaded." << std::endl;
    }
    else{
        std::cout << "Live Ranges:" << std::endl;
        for(const auto& range : Data::listLiveRanges){
            std::cout << "ID: " << range.id << " | Variable: " << range.varName 
                    << " | Lines: ";
            for(int line : range.allLines){
                std::cout << line << " ";
            }
            std::cout << std::endl;
        }
    }
    std::cout << std::endl;
}

void Menu::showRegistersMenu() const{
    std::cout << std::endl;
    std::cout << "Number of registers: " << Data::numRegisters << std::endl;
    std::cout << "Algorithm type: " << Data::algorithmType << std::endl;
    std::cout << std::endl;
}

void Menu::showWebsMenu() const{
    std::cout << std::endl;
    if(Data::listWebs.empty()){
        std::cout << "No webs loaded." << std::endl;
    }
    else{
        std::cout << "Webs:" << std::endl;
        for(const auto& web_item : Data::listWebs){
            std::cout << "ID: " << web_item.id << " | Variable: " << web_item.varName << " | Lines: ";
            for(int line : web_item.allLines){
                std::cout << line << " ";
            }
            std::cout << std::endl;
        }
    }
    std::cout << std::endl;
}

void Menu::buildWebsMenu() const{
    std::cout << std::endl;
    Data::listWebs = {};
    std::cout << "Building webs..." << std::endl;
    int retVal = builder->webBuilder();
    if(retVal == 0){
        std::cout << "Webs built successfully" << std::endl;
    }
    else{
        std::cout << "Error building webs" << std::endl;
    }
    std::cout << std::endl;
}

void Menu::buildGraphMenu() const{
    std::cout << std::endl;
    std::cout << "Building edge..." << std::endl;
    int retVal = builder->edgeBuilder();
    if(retVal == 0){std::cout << "Build edge successful" << std::endl;}
    else{std::cout << "Error" << std::endl;}  
    std::cout << "Building graph..." << std::endl;  
    retVal = builder->graphBuilder();
    if(retVal == 0){std::cout << "Build successful" << std::endl;}
    else{std::cout << "Error" << std::endl;}
    std::cout << std::endl;
}

void Menu::runProgramMenu() const{
    std::cout << "Running..." << std::endl;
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
    int retv = runner->run();
    if (retv){
        std::cout << "Error" << std::endl;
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
        std::cout << "Run Successful!" << std::endl;
    }
}

void Menu::showResultsMenu() const{
    std::cout << "somewhere" << std::endl;
    std::cout << std::endl;
    if(Data::g == nullptr){
        std::cout << "No graph built yet." << std::endl;
    }
    else if(Data::g->getVertexSet().empty()){
        std::cout << "No results available." << std::endl;
    }
    else{
        std::cout << "hi" << std::endl;
        std::cout << "Graph Coloring Results:" << std::endl;
        for (auto v : Data::g->getVertexSet()){
            std::cout << "here" << std::endl;
            std::cout << "Web: " << v->getInfo() << " | Color: " << v->getNum() << std::endl;
        }
    }
    std::cout << std::endl;
}
