#include "algoritmos/SolucionadorPD.hpp"
#include <vector>
#include <algorithm>

SolucionadorPD::SolucionadorPD()
    : contador(nullptr), temporizador(nullptr) {}

void SolucionadorPD::asignarInstrumentacion(ContadorInstrucciones* contador_, Temporizador* temporizador_) {
    contador = contador_;
    temporizador = temporizador_;
}

static void incSi(ContadorInstrucciones* c, unsigned long long v) {
    if (c) c->incrementar(v);
}

SolucionMochila SolucionadorPD::resolver(const InstanciaMochila& instancia) {
    SolucionMochila solucion;
    const auto& items = instancia.obtenerItems();
    int n = instancia.obtenerCantidadItems();
    int W = instancia.obtenerCapacidad();

    if (contador) contador->reiniciar();
    if (temporizador) temporizador->iniciar();

    // Usamos DP bottom-up con tabla (n+1) x (W+1)
    // tipo largo para evitar overflow si los valores son grandes
    std::vector<std::vector<long long>> M(n + 1, std::vector<long long>(W + 1, 0));

    for (int w = 0; w <= W; w++) {
        incSi(contador, 1); // inicialización fila 0
        M[0][w] = 0;
    }

    for (int i = 1; i <= n; i++) {
        incSi(contador, 1); // iteración i
        for (int w = 0; w <= W; w++) {
            int wi = items[i - 1].obtenerPeso();
            int vi = items[i - 1].obtenerValor();
            incSi(contador, 3); // dos lecturas de wi/vi e iteración w
            if (wi > w) {
                // no cabe
                M[i][w] = M[i - 1][w];
                incSi(contador, 1);
            } else {
                // decidir tomar o no
                long long opcion1 = M[i - 1][w];
                long long opcion2 = vi + M[i - 1][w - wi];
                M[i][w] = std::max(opcion1, opcion2);
                incSi(contador, 3); // dos lecturas/calculos y asignación
            }
        }
    }

    // reconstruir solución (índices)
    std::vector<int> seleccion;
    int w = W;
    for (int i = n; i > 0; --i) {
        incSi(contador, 1); // iteración
        if (M[i][w] != M[i - 1][w]) {
            // el item i-1 fue tomado
            seleccion.push_back(items[i - 1].obtenerId());
            w -= items[i - 1].obtenerPeso();
            incSi(contador, 2); // comparación y asignación de w
        } else {
            incSi(contador, 1); // comparación fallida
        }
    }

    int valorTotal = static_cast<int>(M[n][W]);
    int pesoTotal = 0;
    for (int id : seleccion) {
        // buscamos peso por id (lineal; se podría optimizar)
        for (const auto& it : items) {
            incSi(contador, 1);
            if (it.obtenerId() == id) {
                pesoTotal += it.obtenerPeso();
                incSi(contador, 1);
                break;
            }
        }
    }

    if (temporizador) {
        temporizador->detener();
        solucion.establecerTiempo(temporizador->obtenerSegundos());
    } else {
        solucion.establecerTiempo(0.0);
    }

    if (contador) solucion.establecerInstrucciones(contador->obtenerTotal());
    else solucion.establecerInstrucciones(0ull);

    solucion.establecerValorTotal(valorTotal);
    solucion.establecerPesoTotal(pesoTotal);
    solucion.establecerIndices(seleccion);
    return solucion;
}
