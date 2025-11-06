#ifndef TEMPORIZADOR_HPP
#define TEMPORIZADOR_HPP

#include <chrono>

/**
 * Mide el tiempo de ejecución del algoritmo.
 */
class Temporizador {
private:
    std::chrono::high_resolution_clock::time_point inicio;
    std::chrono::high_resolution_clock::time_point fin;
    bool corriendo;

public:
    Temporizador();

    void iniciar();
    void detener();
    double obtenerSegundos() const;
    void reiniciar();
};

#endif
