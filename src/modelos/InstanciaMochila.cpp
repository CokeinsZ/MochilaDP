#include "modelos/InstanciaMochila.hpp"

InstanciaMochila::InstanciaMochila(const std::vector<Item>& items, int capacidad, const std::string& nombre)
    : items(items), capacidad(capacidad), nombre(nombre) {}

const std::vector<Item>& InstanciaMochila::obtenerItems() const {
    return items;
}

int InstanciaMochila::obtenerCapacidad() const {
    return capacidad;
}

int InstanciaMochila::obtenerCantidadItems() const {
    return static_cast<int>(items.size());
}

std::string InstanciaMochila::obtenerNombre() const {
    return nombre;
}
