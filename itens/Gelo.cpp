#include "Agua.h"
#include "Gelo.h"
#include "../Settings.h"

Gelo::Gelo() noexcept
    : MateriaPrima("gelo", 'g', Settings::valor_gelo) {}

Gelo::~Gelo() noexcept = default;

Item* Gelo::duplicar() const {
    return new Gelo(*this);
}

bool Gelo::podeRefinar() const noexcept { return true; }
Item* Gelo::criarItemRefinado() const { return new Agua(); }
void Gelo::contabilizarEnvioTerra(int&, int&, int& gelo, int&, int&, int&, int&) const noexcept {
    ++gelo;
}