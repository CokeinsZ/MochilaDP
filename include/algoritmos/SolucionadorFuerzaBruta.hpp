#ifndef SOLUCIONADORFUERZABRUTA_HPP
#define SOLUCIONADORFUERZABRUTA_HPP

#include "ISolucionadorMochila.hpp"

/**
 * Soluciona el problema de la mochila por fuerza bruta (probando todas las combinaciones posibles).
 */
class SolucionadorFuerzaBruta : public ISolucionadorMochila {
private:
    ContadorInstrucciones* contador;
    Temporizador* temporizador;

public:
    SolucionadorFuerzaBruta();
    void asignarInstrumentacion(ContadorInstrucciones* contador, Temporizador* temporizador) override;
    SolucionMochila resolver(const InstanciaMochila& instancia) override;
};

#endif
