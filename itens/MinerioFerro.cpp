#include "PlacaFerro.h"
#include "MinerioFerro.h"
#include "../Settings.h"

MinerioFerro::MinerioFerro() noexcept
    : MateriaPrima("minerio_ferro", 'f', Settings::valor_minerio_ferro) {}

MinerioFerro::~MinerioFerro() noexcept = default;

Item* MinerioFerro::duplicar() const {
    return new MinerioFerro(*this);
}

bool MinerioFerro::podeRefinar() const noexcept { return true; }
Item* MinerioFerro::criarItemRefinado() const { return new PlacaFerro(); }
void MinerioFerro::contabilizarEnvioTerra(int& minerioFerro, int&, int&, int&, int&, int&, int&) const noexcept {
    ++minerioFerro;
}