#include "SilicioPuro.h"
#include "../Settings.h"

SilicioPuro::SilicioPuro() noexcept
    : ProdutoRefinado("silicio_puro", 'i', Settings::valor_silicio_puro) {}

SilicioPuro::~SilicioPuro() noexcept = default;

Item* SilicioPuro::duplicar() const {
    return new SilicioPuro(*this);
}

bool SilicioPuro::aceitarEmOficina(int&, int& silicioPuro, int&, int, int maxSilicio, int) const noexcept {
    if (silicioPuro >= maxSilicio) return false;
    ++silicioPuro;
    return true;
}
void SilicioPuro::contabilizarEnvioTerra(int&, int&, int&, int&, int& silicioPuro, int&, int&) const noexcept {
    ++silicioPuro;
}