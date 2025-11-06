#ifndef EJECUTOREXPERIMENTOS_HPP
#define EJECUTOREXPERIMENTOS_HPP

#include <string>
#include <vector>
#include "../algoritmos/ISolucionadorMochila.hpp"

/**
 * Ejecuta múltiples pruebas del algoritmo y guarda resultados en tabla o CSV.
 */
class EjecutorExperimentos {
public:
    void ejecutar(const std::string& archivoInstancia, ISolucionadorMochila& solucionador, const std::string& archivoSalida);
    void ejecutarSerie(const std::vector<std::string>& archivosInstancia, ISolucionadorMochila& solucionador, const std::string& archivoCSV);
};

#endif
