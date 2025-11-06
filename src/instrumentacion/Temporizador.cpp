#include "instrumentacion/Temporizador.hpp"

Temporizador::Temporizador()
    : corriendo(false) {}

void Temporizador::iniciar() {
    inicio = std::chrono::high_resolution_clock::now();
    corriendo = true;
}

void Temporizador::detener() {
    if (corriendo) {
        fin = std::chrono::high_resolution_clock::now();
        corriendo = false;
    }
}

double Temporizador::obtenerSegundos() const {
    if (corriendo) {
        auto ahora = std::chrono::high_resolution_clock::now();
        auto dur = std::chrono::duration_cast<std::chrono::duration<double>>(ahora - inicio);
        return dur.count();
    } else {
        auto dur = std::chrono::duration_cast<std::chrono::duration<double>>(fin - inicio);
        return dur.count();
    }
}

void Temporizador::reiniciar() {
    corriendo = false;
}
