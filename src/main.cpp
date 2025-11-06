#include "cli/CLI.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        CLI cli;
        cli.ejecutar(argc, argv);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
