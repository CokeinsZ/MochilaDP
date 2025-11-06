#include "modelos/SolucionMochila.hpp"
#include <sstream>

SolucionMochila::SolucionMochila()
    : valorTotal(0), pesoTotal(0), instruccionesEjecutadas(0), tiempoSegundos(0.0) {}

void SolucionMochila::establecerIndices(const std::vector<int>& indices) {
    indicesSeleccionados = indices;
}

void SolucionMochila::establecerValorTotal(int valor) {
    valorTotal = valor;
}

void SolucionMochila::establecerPesoTotal(int peso) {
    pesoTotal = peso;
}

void SolucionMochila::establecerInstrucciones(unsigned long long instrucciones) {
    instruccionesEjecutadas = instrucciones;
}

void SolucionMochila::establecerTiempo(double segundos) {
    tiempoSegundos = segundos;
}

const std::vector<int>& SolucionMochila::obtenerIndices() const {
    return indicesSeleccionados;
}

int SolucionMochila::obtenerValorTotal() const {
    return valorTotal;
}

int SolucionMochila::obtenerPesoTotal() const {
    return pesoTotal;
}

unsigned long long SolucionMochila::obtenerInstrucciones() const {
    return instruccionesEjecutadas;
}

double SolucionMochila::obtenerTiempo() const {
    return tiempoSegundos;
}

std::string SolucionMochila::aTexto() const {
    std::ostringstream ss;
    ss << "{\n";
    ss << "  \"valor_total\": " << valorTotal << ",\n";
    ss << "  \"peso_total\": " << pesoTotal << ",\n";
    ss << "  \"indices_seleccionados\": [";
    for (size_t i = 0; i < indicesSeleccionados.size(); ++i) {
        if (i) ss << ", ";
        ss << indicesSeleccionados[i];
    }
    ss << "],\n";
    ss << "  \"instrucciones\": " << instruccionesEjecutadas << ",\n";
    ss << "  \"tiempo_segundos\": " << tiempoSegundos << "\n";
    ss << "}\n";
    return ss.str();
}
