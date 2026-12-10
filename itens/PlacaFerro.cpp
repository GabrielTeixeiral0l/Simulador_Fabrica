#include "PlacaFerro.h"
#include "../Settings.h"

PlacaFerro::PlacaFerro() noexcept
    : ProdutoRefinado("placa_ferro", 'p', Settings::valor_placa_ferro) {}

PlacaFerro::~PlacaFerro() noexcept = default;

Item* PlacaFerro::duplicar() const {
    return new PlacaFerro(*this);
}

bool PlacaFerro::aceitarEmOficina(int& placasFerro, int&, int&, int maxPlacas, int, int) const noexcept {
    if (placasFerro >= maxPlacas) return false;
    ++placasFerro;
    return true;
}
void PlacaFerro::contabilizarEnvioTerra(int&, int&, int&, int& placaFerro, int&, int&, int&) const noexcept {
    ++placaFerro;
}