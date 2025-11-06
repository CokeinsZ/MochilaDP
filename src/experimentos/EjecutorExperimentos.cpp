#include "experimentos/EjecutorExperimentos.hpp"
#include <fstream>
#include "io/LectorInstancias.hpp"
#include "instrumentacion/ContadorInstrucciones.hpp"
#include "instrumentacion/Temporizador.hpp"
#include <iostream>

void EjecutorExperimentos::ejecutar(const std::string& archivoInstancia, ISolucionadorMochila& solucionador, const std::string& archivoSalida) {
    // Leemos instancia
    InstanciaMochila instancia = LectorInstancias::leerDesdeArchivo(archivoInstancia);

    // Creamos instrumentación local y se la inyectamos
    ContadorInstrucciones contador;
    Temporizador temporizador;
    solucionador.asignarInstrumentacion(&contador, &temporizador);

    // Ejecutamos
    SolucionMochila solucion = solucionador.resolver(instancia);

    // Escribimos solución
    LectorInstancias::escribirSolucion(solucion, archivoSalida);
}

void EjecutorExperimentos::ejecutarSerie(const std::vector<std::string>& archivosInstancia, ISolucionadorMochila& solucionador, const std::string& archivoCSV) {
    std::ofstream csv(archivoCSV);
    if (!csv.is_open()) {
        throw std::runtime_error("No se pudo abrir archivo CSV de salida: " + archivoCSV);
    }
    // cabecera
    csv << "instance,n,W,solver,instructions,time_seconds,value\n";

    for (const auto& ruta : archivosInstancia) {
        try {
            InstanciaMochila instancia = LectorInstancias::leerDesdeArchivo(ruta);
            // instrumentacion local
            ContadorInstrucciones contador;
            Temporizador temporizador;
            solucionador.asignarInstrumentacion(&contador, &temporizador);

            SolucionMochila solucion = solucionador.resolver(instancia);

            csv << instancia.obtenerNombre() << ",";
            csv << instancia.obtenerCantidadItems() << ",";
            csv << instancia.obtenerCapacidad() << ",";
            // no tenemos nombre del solver; para simplicidad, pedimos al usuario dar un identificador
            // aquí usaremos tipoid demangling? simplificamos y dejamos campo vacío
            csv << "solver,";
            csv << solucion.obtenerInstrucciones() << ",";
            csv << solucion.obtenerTiempo() << ",";
            csv << solucion.obtenerValorTotal() << "\n";
        } catch (const std::exception& ex) {
            std::cerr << "Error en instancia " << ruta << ": " << ex.what() << "\n";
        }
    }
    csv.close();
}
