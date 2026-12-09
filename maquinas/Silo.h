#ifndef SIMULADOR_SILO_H
#define SIMULADOR_SILO_H

#include "Maquina.h"
#include "../Armazem.h"

class Silo : public Maquina {
    Armazem armazenamento;
    int probPerda;

public:
    explicit Silo(Orientacao orientacao = Orientacao::Este) noexcept;
    ~Silo() noexcept override;

    Maquina* duplicar() const override { return new Silo(*this); }

    char getSimbolo() const noexcept override;
    std::string getDescricao() const override;
    bool aceitaItem(Item* item) override;
    void operar(Fabrica& fabrica, int linha, int coluna) override;

    bool podeMelhorar() const noexcept override;
    int getCustoMelhoria() const noexcept override;
    void aplicarMelhoria() noexcept override;
};

#endif // SIMULADOR_SILO_H
