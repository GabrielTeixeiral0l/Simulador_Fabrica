#ifndef SIMULADOR_LANCADOR_H
#define SIMULADOR_LANCADOR_H

#include "Maquina.h"

class Lancador : public Maquina {
public:
    explicit Lancador(Orientacao orientacao = Orientacao::Norte) noexcept;
    ~Lancador() noexcept override = default;

    Maquina* duplicar() const override { return new Lancador(*this); }

    char getSimbolo() const noexcept override;
    std::string getDescricao() const override;
    void operar(Fabrica& fabrica, int linha, int coluna) override;
};

#endif // SIMULADOR_LANCADOR_H
