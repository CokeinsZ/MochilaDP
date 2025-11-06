#include "algoritmos/SolucionadorFuerzaBruta.hpp"
#include <vector>
#include <limits>

SolucionadorFuerzaBruta::SolucionadorFuerzaBruta()
    : contador(nullptr), temporizador(nullptr) {}

void SolucionadorFuerzaBruta::asignarInstrumentacion(ContadorInstrucciones* contador_, Temporizador* temporizador_) {
    contador = contador_;
    temporizador = temporizador_;
}

static void incrementarSi(ContadorInstrucciones* c, unsigned long long v) {
    if (c) c->incrementar(v);
}

SolucionMochila SolucionadorFuerzaBruta::resolver(const InstanciaMochila& instancia) {
    SolucionMochila solucion;
    const auto& items = instancia.obtenerItems();
    int n = instancia.obtenerCantidadItems();
    int W = instancia.obtenerCapacidad();

    if (temporizador) temporizador->iniciar();
    if (contador) contador->reiniciar();

    int mejorValor = 0;
    int mejorPeso = 0;
    std::vector<int> mejorSeleccion;

    // Vector de booleanos para representar la combinación actual
    // false = no incluir item, true = incluir item
    std::vector<bool> combinacion(n, false);

    // Generar todas las combinaciones iterativamente
    while (true) {
        incrementarSi(contador, 1); // iteración del bucle principal
        
        // Calcular peso y valor de la combinación actual
        int pesoActual = 0;
        int valorActual = 0;
        std::vector<int> seleccionActual;

        for (int i = 0; i < n; ++i) {
            incrementarSi(contador, 1); // iteración del bucle for
            if (combinacion[i]) {
                incrementarSi(contador, 1); // acceso y suma
                pesoActual += items[i].obtenerPeso();
                valorActual += items[i].obtenerValor();
                seleccionActual.push_back(items[i].obtenerId());
            }
        }

        // Verificar si la combinación es válida (peso <= capacidad)
        incrementarSi(contador, 1); // comparación de peso
        if (pesoActual <= W) {
            // Verificar si es mejor que la mejor solución encontrada
            incrementarSi(contador, 1); // comparación de valor
            if (valorActual > mejorValor) {
                incrementarSi(contador, 1); // actualización de mejor solución
                mejorValor = valorActual;
                mejorPeso = pesoActual;
                mejorSeleccion = seleccionActual;
            }
        }

        // Generar la siguiente combinación
        int i = n - 1;
        incrementarSi(contador, 1); // inicialización del índice
        
        while (i >= 0 && combinacion[i] == true) {
            incrementarSi(contador, 1); // iteración del while interno
            combinacion[i] = false;
            --i;
        }

        incrementarSi(contador, 1); // verificación final
        if (i < 0) break; // Ya se generaron todas las combinaciones (2^n)

        incrementarSi(contador, 1); // establecer siguiente bit
        combinacion[i] = true;
    }

    if (temporizador) {
        temporizador->detener();
        solucion.establecerTiempo(temporizador->obtenerSegundos());
    } else {
        solucion.establecerTiempo(0.0);
    }

    if (contador) solucion.establecerInstrucciones(contador->obtenerTotal());
    else solucion.establecerInstrucciones(0ull);

    solucion.establecerValorTotal(mejorValor);
    solucion.establecerPesoTotal(mejorPeso);
    solucion.establecerIndices(mejorSeleccion);
    return solucion;
}
