#ifndef SIMULADOR_AGUA_H
#define SIMULADOR_AGUA_H

#include "ProdutoRefinado.h"

class Agua : public ProdutoRefinado {
public:
    Agua() noexcept;
    ~Agua() noexcept override;

    Item* duplicar() const override;
    bool aceitarEmOficina(int& placasFerro, int& silicioPuro, int& agua,
                           int maxPlacas, int maxSilicio, int maxAgua) const noexcept override;
    void contabilizarEnvioTerra(int& minerioFerro, int& silicioBruto, int& gelo,
                                int& placaFerro, int& silicioPuro, int& agua,
                                int& kitHabitat) const noexcept override;
};

#endif // SIMULADOR_AGUA_H
