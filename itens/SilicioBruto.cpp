#include "SilicioPuro.h"
#include "SilicioBruto.h"
#include "../Settings.h"

SilicioBruto::SilicioBruto() noexcept
    : MateriaPrima("silicio_bruto", 's', Settings::valor_silicio_bruto) {}

SilicioBruto::~SilicioBruto() noexcept = default;

Item* SilicioBruto::duplicar() const {
    return new SilicioBruto(*this);
}

bool SilicioBruto::podeRefinar() const noexcept { return true; }
Item* SilicioBruto::criarItemRefinado() const { return new SilicioPuro(); }
void SilicioBruto::contabilizarEnvioTerra(int&, int& silicioBruto, int&, int&, int&, int&, int&) const noexcept {
    ++silicioBruto;
}