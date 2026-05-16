#include <iostream>
#include <string>

#include "Menu.h"
#include "Outputter.h"
#include "Parser.h"
#include "Builder.h"
#include "Runner.h"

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
        int res = runner->run();
        
        if (res != 0) {
            std::cerr << "Error: Register allocation failed or exceeded limits." << std::endl;
            exit(EXIT_FAILURE);
        }

        Outputter *outputter = new Outputter();
        if (outputter->createFile(argv[4]) != 0) {
            std::cerr << "Error: Could not create output file: " << argv[4] << std::endl;
            exit(EXIT_FAILURE);
        }
        
        std::cout << "Run Successful! Output saved to: " << argv[4] << std::endl;
    }
    else
    {
        std::cerr << "Invalid arguments. Usage: myProg -b <ranges.txt> <registers.txt> <allocation.txt>" << std::endl;
        exit(EXIT_FAILURE);
    }
    return 0;
}
