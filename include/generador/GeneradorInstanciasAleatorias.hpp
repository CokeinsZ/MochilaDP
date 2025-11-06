#ifndef GENERADORINSTANCIASALEATORIAS_HPP
#define GENERADORINSTANCIASALEATORIAS_HPP

#include <random>
#include "../modelos/InstanciaMochila.hpp"

/**
 * Genera instancias aleatorias del problema de la mochila.
 */
class GeneradorInstanciasAleatorias {
public:
    static InstanciaMochila generar(int cantidadItems, int capacidad, int pesoMin, int pesoMax, int valorMin, int valorMax, unsigned int semilla);
    static void escribirEnArchivo(const InstanciaMochila& instancia, const std::string& ruta);
};

#endif
