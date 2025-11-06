#include "instrumentacion/ContadorInstrucciones.hpp"

ContadorInstrucciones::ContadorInstrucciones()
    : contador(0ull) {}

void ContadorInstrucciones::incrementar(unsigned long long n) {
    contador.fetch_add(n, std::memory_order_relaxed);
}

unsigned long long ContadorInstrucciones::obtenerTotal() const {
    return contador.load(std::memory_order_relaxed);
}

void ContadorInstrucciones::reiniciar() {
    contador.store(0ull, std::memory_order_relaxed);
}
