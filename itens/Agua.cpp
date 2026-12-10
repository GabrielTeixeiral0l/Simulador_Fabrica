#include "Agua.h"
#include "../Settings.h"

Agua::Agua() noexcept
    : ProdutoRefinado("agua", 'a', Settings::valor_agua) {}

Agua::~Agua() noexcept = default;

Item* Agua::duplicar() const {
    return new Agua(*this);
}

bool Agua::aceitarEmOficina(int&, int&, int& agua, int, int, int maxAgua) const noexcept {
    if (agua >= maxAgua) return false;
    ++agua;
    return true;
}
void Agua::contabilizarEnvioTerra(int&, int&, int&, int&, int&, int& agua, int&) const noexcept {
    ++agua;
}