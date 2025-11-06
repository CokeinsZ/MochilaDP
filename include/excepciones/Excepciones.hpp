#ifndef EXCEPCIONES_HPP
#define EXCEPCIONES_HPP

#include <stdexcept>
#include <string>

class ExcepcionLectura : public std::runtime_error {
public:
    explicit ExcepcionLectura(const std::string& mensaje) : std::runtime_error(mensaje) {}
};

class ExcepcionArchivo : public std::runtime_error {
public:
    explicit ExcepcionArchivo(const std::string& mensaje) : std::runtime_error(mensaje) {}
};

class ExcepcionArgumentos : public std::invalid_argument {
public:
    explicit ExcepcionArgumentos(const std::string& mensaje) : std::invalid_argument(mensaje) {}
};

#endif
