#ifndef CLI_HPP
#define CLI_HPP

#include <string>

/**
 * Interpreta los argumentos de consola y ejecuta el modo correspondiente.
 */
class CLI {
public:
    int ejecutar(int argc, char** argv);
};

#endif
