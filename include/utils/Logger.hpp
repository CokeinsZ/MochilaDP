#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <string>

/**
 * Proporciona una salida simple para depuración y mensajes informativos.
 */
class Logger {
public:
    enum Nivel { INFO, ADVERTENCIA, ERROR };

    static void log(const std::string& mensaje, Nivel nivel = INFO);
};

#endif
