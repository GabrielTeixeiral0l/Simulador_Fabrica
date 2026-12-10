#ifndef SIMULADOR_PLACAFERRO_H
#define SIMULADOR_PLACAFERRO_H

#include "ProdutoRefinado.h"

class PlacaFerro : public ProdutoRefinado {
public:
    PlacaFerro() noexcept;
    ~PlacaFerro() noexcept override;

    Item* duplicar() const override;
    bool aceitarEmOficina(int& placasFerro, int& silicioPuro, int& agua,
                           int maxPlacas, int maxSilicio, int maxAgua) const noexcept override;
    void contabilizarEnvioTerra(int& minerioFerro, int& silicioBruto, int& gelo,
                                int& placaFerro, int& silicioPuro, int& agua,
                                int& kitHabitat) const noexcept override;
};

#endif // SIMULADOR_PLACAFERRO_H
