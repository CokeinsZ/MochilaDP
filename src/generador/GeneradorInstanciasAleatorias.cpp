#include "generador/GeneradorInstanciasAleatorias.hpp"
#include <random>
#include <fstream>
#include <stdexcept>
#include "io/LectorInstancias.hpp"

InstanciaMochila GeneradorInstanciasAleatorias::generar(int cantidadItems, int capacidad, int pesoMin, int pesoMax, int valorMin, int valorMax, unsigned int semilla) {
    if (cantidadItems <= 0 || capacidad < 0 || pesoMin < 0 || pesoMax < pesoMin || valorMax < valorMin) {
        throw std::invalid_argument("Parametros inválidos para generar instancia.");
    }

    std::mt19937 rng(semilla);
    std::uniform_int_distribution<int> distPeso(pesoMin, pesoMax);
    std::uniform_int_distribution<int> distValor(valorMin, valorMax);

    std::vector<Item> items;
    items.reserve(cantidadItems);
    for (int i = 0; i < cantidadItems; ++i) {
        int w = distPeso(rng);
        int v = distValor(rng);
        items.emplace_back(i + 1, w, v);
    }

    std::string nombre = "aleatoria_n" + std::to_string(cantidadItems) + "_W" + std::to_string(capacidad);
    return InstanciaMochila(items, capacidad, nombre);
}

void GeneradorInstanciasAleatorias::escribirEnArchivo(const InstanciaMochila& instancia, const std::string& ruta) {
    std::ofstream out(ruta);
    if (!out.is_open()) {
        throw std::runtime_error("No se pudo crear archivo de instancia: " + ruta);
    }

    int n = instancia.obtenerCantidadItems();
    int W = instancia.obtenerCapacidad();
    out << n << " " << W << "\n";
    const auto& items = instancia.obtenerItems();
    for (const auto& it : items) {
        out << it.obtenerPeso() << " " << it.obtenerValor() << "\n";
    }
    out.close();
}
