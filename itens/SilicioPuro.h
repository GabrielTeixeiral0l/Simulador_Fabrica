#ifndef SIMULADOR_SILICIOPURO_H
#define SIMULADOR_SILICIOPURO_H

#include "ProdutoRefinado.h"

class SilicioPuro : public ProdutoRefinado {
public:
    SilicioPuro() noexcept;
    ~SilicioPuro() noexcept override;

    Item* duplicar() const override;
    bool aceitarEmOficina(int& placasFerro, int& silicioPuro, int& agua,
                           int maxPlacas, int maxSilicio, int maxAgua) const noexcept override;
    void contabilizarEnvioTerra(int& minerioFerro, int& silicioBruto, int& gelo,
                                int& placaFerro, int& silicioPuro, int& agua,
                                int& kitHabitat) const noexcept override;
};

#endif // SIMULADOR_SILICIOPURO_H
