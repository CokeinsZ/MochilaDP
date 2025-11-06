#include "modelos/Item.hpp"

Item::Item(int id, int peso, int valor)
    : peso(peso), valor(valor), id(id) {}

int Item::obtenerPeso() const {
    return peso;
}

int Item::obtenerValor() const {
    return valor;
}

int Item::obtenerId() const {
    return id;
}
