#include "cli/CLI.hpp"
#include <iostream>
#include <vector>
#include <string>
#include "generador/GeneradorInstanciasAleatorias.hpp"
#include "algoritmos/SolucionadorPD.hpp"
#include "algoritmos/SolucionadorFuerzaBruta.hpp"
#include "experimentos/EjecutorExperimentos.hpp"
#include "io/LectorInstancias.hpp"

void imprimirUso() {
    std::cout << "Uso:\n";
    std::cout << "  resolver <entrada> <salida> <metodo>\n";
    std::cout << "    metodo: dp | brute\n";
    std::cout << "  generar <salida> <n> <W> <pesoMin> <pesoMax> <valorMin> <valorMax> <semilla>\n";
    std::cout << "  experimento <inst1> [inst2 ...] <csv_salida> <metodo>\n";
}

int CLI::ejecutar(int argc, char** argv) {
    if (argc < 2) {
        imprimirUso();
        return 1;
    }

    std::string comando = argv[1];
    if (comando == "resolver") {
        if (argc < 5) { imprimirUso(); return 1; }
        std::string entrada = argv[2];
        std::string salida = argv[3];
        std::string metodo = argv[4];

        InstanciaMochila instancia = LectorInstancias::leerDesdeArchivo(entrada);
        SolucionMochila solucion;

        if (metodo == "dp") {
            SolucionadorPD solver;
            EjecutorExperimentos exec;
            exec.ejecutar(entrada, solver, salida);
        } else if (metodo == "brute") {
            SolucionadorFuerzaBruta solver;
            EjecutorExperimentos exec;
            exec.ejecutar(entrada, solver, salida);
        } else {
            std::cerr << "Metodo desconocido: " << metodo << "\n";
            return 1;
        }
        return 0;
    } else if (comando == "generar") {
        if (argc < 10) { imprimirUso(); return 1; }
        std::string salida = argv[2];
        int n = std::stoi(argv[3]);
        int W = std::stoi(argv[4]);
        int pesoMin = std::stoi(argv[5]);
        int pesoMax = std::stoi(argv[6]);
        int valorMin = std::stoi(argv[7]);
        int valorMax = std::stoi(argv[8]);
        unsigned int semilla = static_cast<unsigned int>(std::stoul(argv[9]));

        InstanciaMochila instancia = GeneradorInstanciasAleatorias::generar(n, W, pesoMin, pesoMax, valorMin, valorMax, semilla);
        GeneradorInstanciasAleatorias::escribirEnArchivo(instancia, salida);
        std::cout << "Instancia generada: " << salida << "\n";
        return 0;
    } else if (comando == "experimento") {
        if (argc < 5) { imprimirUso(); return 1; }
        // argumentos: experimento inst1 inst2 ... csv_salida metodo
        std::vector<std::string> archivos;
        for (int i = 2; i < argc - 2; ++i) {
            archivos.push_back(argv[i]);
        }
        std::string csvSalida = argv[argc - 2];
        std::string metodo = argv[argc - 1];

        if (metodo != "dp" && metodo != "brute") {
            std::cerr << "Metodo desconocido: " << metodo << "\n";
            return 1;
        }

        if (metodo == "dp") {
            SolucionadorPD solver;
            EjecutorExperimentos exec;
            exec.ejecutarSerie(archivos, solver, csvSalida);
        } else {
            SolucionadorFuerzaBruta solver;
            EjecutorExperimentos exec;
            exec.ejecutarSerie(archivos, solver, csvSalida);
        }
        return 0;
    } else {
        imprimirUso();
        return 1;
    }
}
