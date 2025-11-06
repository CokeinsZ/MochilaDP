#ifndef ISOLUCIONADORMOCHILA_HPP
#define ISOLUCIONADORMOCHILA_HPP

#include "../modelos/InstanciaMochila.hpp"
#include "../modelos/SolucionMochila.hpp"
#include "../instrumentacion/ContadorInstrucciones.hpp"
#include "../instrumentacion/Temporizador.hpp"

/**
 * Interfaz común para todos los solucionadores del problema de la mochila.
 */
class ISolucionadorMochila {
public:
    virtual ~ISolucionadorMochila() = default;

    virtual SolucionMochila resolver(const InstanciaMochila& instancia) = 0;

    virtual void asignarInstrumentacion(ContadorInstrucciones* contador, Temporizador* temporizador) = 0;
};

#endif
