#ifndef INSTANCIAMOCHILA_HPP
#define INSTANCIAMOCHILA_HPP

#include <vector>
#include <string>
#include "Item.hpp"

/**
 * Representa una instancia del problema de la mochila.
 */
class InstanciaMochila {
private:
    std::vector<Item> items;
    int capacidad;
    std::string nombre;

public:
    InstanciaMochila() = default;
    InstanciaMochila(const std::vector<Item>& items, int capacidad, const std::string& nombre = "");

    const std::vector<Item>& obtenerItems() const;
    int obtenerCapacidad() const;
    int obtenerCantidadItems() const;
    std::string obtenerNombre() const;
};

#endif
