#ifndef SOLUCIONMOCHILA_HPP
#define SOLUCIONMOCHILA_HPP

#include <vector>
#include <string>

/**
 * Representa la solución encontrada para una instancia de mochila.
 */
class SolucionMochila {
private:
    std::vector<int> indicesSeleccionados;
    int valorTotal;
    int pesoTotal;
    unsigned long long instruccionesEjecutadas;
    double tiempoSegundos;

public:
    SolucionMochila();

    void establecerIndices(const std::vector<int>& indices);
    void establecerValorTotal(int valor);
    void establecerPesoTotal(int peso);
    void establecerInstrucciones(unsigned long long instrucciones);
    void establecerTiempo(double segundos);

    const std::vector<int>& obtenerIndices() const;
    int obtenerValorTotal() const;
    int obtenerPesoTotal() const;
    unsigned long long obtenerInstrucciones() const;
    double obtenerTiempo() const;

    std::string aTexto() const;
};

#endif
