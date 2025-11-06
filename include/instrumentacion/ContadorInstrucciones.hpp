#ifndef CONTADORINSTRUCCIONES_HPP
#define CONTADORINSTRUCCIONES_HPP

#include <atomic>

/**
 * Permite contar el número de instrucciones simples ejecutadas.
 */
class ContadorInstrucciones {
private:
    std::atomic_ullong contador;

public:
    ContadorInstrucciones();

    void incrementar(unsigned long long n = 1);
    unsigned long long obtenerTotal() const;
    void reiniciar();
};

#endif
