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
    else
    {
        std::cout << "número de argumentos invalidos" << std::endl;
        exit(EXIT_FAILURE);
    }
}
