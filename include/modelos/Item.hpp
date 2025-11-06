#ifndef ITEM_HPP
#define ITEM_HPP

#include <string>

/**
 * Representa un objeto con peso y valor.
 */
class Item {
private:
    int peso;
    int valor;
    int id;

public:
    Item() = default;
    Item(int id, int peso, int valor);

    int obtenerPeso() const;
    int obtenerValor() const;
    int obtenerId() const;
};

#endif
