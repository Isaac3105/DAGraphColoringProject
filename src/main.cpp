#include <iostream>
#include <string.h>

#include "Menu.h"
#include "Outputter.h"

int main(int argc, char const *argv[])
{
    if (argc == 1)
    {
        Menu *menu = new Menu();
        menu->run();
    }
    else if (argc == 4 && (std::string)argv[1] == "-b")
    {
        std::string inputName = argv[2];
        Data::curControl.outputFileName = argv[3];
        Parser *parser = new Parser();
        GraphBuilder *builder = new GraphBuilder();
        Runner *runner = new Runner();
        Outputter *outputter = new Outputter();

        runner->g = new Graph<std::string>();
        std::map<file, vector<reviewer>> m;

        parser->readFile(inputName);
        runner->mapper(m);
        builder->builder(runner->g, &m);
        runner->run();
        outputter->createFile(runner->g);
    }
    else
    {
        std::cout << "número de argumentos invalidos" << std::endl;
        exit(EXIT_FAILURE);
    }
}
