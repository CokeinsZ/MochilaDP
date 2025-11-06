#include "io/LectorInstancias.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include "excepciones/Excepciones.hpp"

InstanciaMochila LectorInstancias::leerDesdeArchivo(const std::string& ruta) {
    std::ifstream in(ruta);
    if (!in.is_open()) {
        throw ExcepcionLectura("No se pudo abrir archivo de instancia: " + ruta);
    }

    int n, W;
    if (!(in >> n >> W)) {
        throw ExcepcionLectura("Formato inválido en la primera línea (se espera: n W)");
    }

    std::vector<Item> items;
    items.reserve(n);
    for (int i = 0; i < n; ++i) {
        int w, v;
        if (!(in >> w >> v)) {
            throw ExcepcionLectura("Formato inválido en la línea de un item (se espera: w v)");
        }
        items.emplace_back(i + 1, w, v);
    }

    // opcional: leer nombre si existe una línea extra
    std::string nombre = ruta;
    return InstanciaMochila(items, W, nombre);
}

void LectorInstancias::escribirSolucion(const SolucionMochila& solucion, const std::string& ruta) {
    std::ofstream out(ruta);
    if (!out.is_open()) {
        throw ExcepcionArchivo("No se pudo abrir archivo de salida: " + ruta);
    }
    out << solucion.aTexto();
    out.close();
}
