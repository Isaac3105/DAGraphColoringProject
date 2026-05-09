#include "Menu.h"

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
        while (action < 1 || action > 8)
        {
            action = -1;
            std::cout << "1. Read file" << std::endl;
            std::cout << "2. Show submissions" << std::endl;
            std::cout << "3. Show reviewers" << std::endl;
            std::cout << "4. Show parameters" << std::endl;
            std::cout << "5. Show control" << std::endl;
            std::cout << "6. Build graph" << std::endl;
            std::cout << "7. Run Program" << std::endl;
            std::cout << "8. Show results" << std::endl;
            std::string temp;
            std::cin >> temp;
            try
            {
                action = std::stoi(temp);
            }
            catch(const std::exception& e)
            {
                action = -1;
            }
        }
        if(action == 1){
            readFileMenu();
        }
        else if(action == 2){
            showSumbissionsMenu();
        }
        else if(action == 3){
            showReviewersMenu();
        }
        else if(action == 4){
            showParametersMenu();
        }
        else if(action == 5){
            showControlMenu();
        }
        else if(action == 6){
            buildGraphMenu();
        }
        else if(action == 7){
            runProgramMenu();
        }
        else if(action == 8){
            showResultsMenu();
        }
        action = -1;
    }
}

void Menu::readFileMenu() const{
    std::cout << std::endl;

    std::cout << "Write input filename" << std::endl;
    std::string filename;
    std::cin >> filename;

    std::cout << "Reading..." << std::endl;

    Data::listLiveRanges = {};
    Data::listWebs = {};
    Data::listEdges = {};
    runner->g = new Graph<std::string>();
    int retVal = parser->readFile(filename);
    if(retVal == 0){std::cout << "Read successful" << std::endl;}
    else{std::cout << "Error" << std::endl;}
    std::cout << std::endl;
    return;
}

void Menu::showSumbissionsMenu() const{
    UFDS test = UFDS(6);
    test.linkSets(2,3);
    test.linkSets(1,2);
    test.linkSets(4,5);
    std::vector<std::vector<int>> unpacked_sets = test.unpack();
    std::cout << std::endl;
    for(std::vector<int> i : unpacked_sets){
        for(int j : i){
            std::cout << j << " ";
        }
        std::cout << std::endl;
    }

}

void Menu::showReviewersMenu() const{
}

void Menu::showParametersMenu() const{
}

void Menu::showControlMenu() const{
}

void Menu::buildGraphMenu() const{
}

void Menu::runProgramMenu() const{
}

void Menu::showResultsMenu() const{
}

