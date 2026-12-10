#ifndef SIMULADOR_KITHABITAT_H
#define SIMULADOR_KITHABITAT_H

#include "ProdutoRefinado.h"

class KitHabitat : public ProdutoRefinado {
public:
    KitHabitat() noexcept;
    ~KitHabitat() noexcept override;

    Item* duplicar() const override;
    void contabilizarEnvioTerra(int& minerioFerro, int& silicioBruto, int& gelo,
                                int& placaFerro, int& silicioPuro, int& agua,
                                int& kitHabitat) const noexcept override;
};

#endif // SIMULADOR_KITHABITAT_H
