#ifndef LECTORINSTANCIAS_HPP
#define LECTORINSTANCIAS_HPP

#include <string>
#include "../modelos/InstanciaMochila.hpp"
#include "../modelos/SolucionMochila.hpp"

/**
 * Encargado de leer y escribir archivos de entrada/salida.
 */
class LectorInstancias {
public:
    static InstanciaMochila leerDesdeArchivo(const std::string& ruta);
    static void escribirSolucion(const SolucionMochila& solucion, const std::string& ruta);
};

#endif
