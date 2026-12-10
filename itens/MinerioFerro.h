#ifndef SIMULADOR_MINERIOFERRO_H
#define SIMULADOR_MINERIOFERRO_H

#include "MateriaPrima.h"

class MinerioFerro : public MateriaPrima {
public:
    MinerioFerro() noexcept;
    ~MinerioFerro() noexcept override;

    Item* duplicar() const override;
    bool podeRefinar() const noexcept override;
    Item* criarItemRefinado() const override;
    void contabilizarEnvioTerra(int& minerioFerro, int& silicioBruto, int& gelo,
                                int& placaFerro, int& silicioPuro, int& agua,
                                int& kitHabitat) const noexcept override;
};

#endif // SIMULADOR_MINERIOFERRO_H
