#ifndef SIMULADOR_GELO_H
#define SIMULADOR_GELO_H

#include "MateriaPrima.h"

class Gelo : public MateriaPrima {
public:
    Gelo() noexcept;
    ~Gelo() noexcept override;

    Item* duplicar() const override;
    bool podeRefinar() const noexcept override;
    Item* criarItemRefinado() const override;
    void contabilizarEnvioTerra(int& minerioFerro, int& silicioBruto, int& gelo,
                                int& placaFerro, int& silicioPuro, int& agua,
                                int& kitHabitat) const noexcept override;
};

#endif // SIMULADOR_GELO_H
