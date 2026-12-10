#ifndef SIMULADOR_SILICIOBRUTO_H
#define SIMULADOR_SILICIOBRUTO_H

#include "MateriaPrima.h"

class SilicioBruto : public MateriaPrima {
public:
    SilicioBruto() noexcept;
    ~SilicioBruto() noexcept override;

    Item* duplicar() const override;
    bool podeRefinar() const noexcept override;
    Item* criarItemRefinado() const override;
    void contabilizarEnvioTerra(int& minerioFerro, int& silicioBruto, int& gelo,
                                int& placaFerro, int& silicioPuro, int& agua,
                                int& kitHabitat) const noexcept override;
};

#endif // SIMULADOR_SILICIOBRUTO_H
