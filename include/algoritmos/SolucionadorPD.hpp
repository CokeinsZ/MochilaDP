#ifndef SOLUCIONADORPD_HPP
#define SOLUCIONADORPD_HPP

#include "ISolucionadorMochila.hpp"

/**
 * Soluciona el problema de la mochila utilizando Programación Dinámica (abajo hacia arriba).
 */
class SolucionadorPD : public ISolucionadorMochila {
private:
    ContadorInstrucciones* contador;
    Temporizador* temporizador;

public:
    SolucionadorPD();
    void asignarInstrumentacion(ContadorInstrucciones* contador, Temporizador* temporizador) override;
    SolucionMochila resolver(const InstanciaMochila& instancia) override;
};

#endif
