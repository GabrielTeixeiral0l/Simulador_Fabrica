#ifndef SIMULADOR_PERFURADORA_H
#define SIMULADOR_PERFURADORA_H

#include "Maquina.h"

class Item;

class Perfuradora : public Maquina {
    Item* itemArmazenado;
    int instantesPassados;
    int probPerda;

public:
    explicit Perfuradora(Orientacao orientacao = Orientacao::Norte) noexcept;
    Perfuradora(const Perfuradora& outro);
    Perfuradora& operator=(Perfuradora outro);
    void swap(Perfuradora& outro) noexcept;
    ~Perfuradora() noexcept override;

    Maquina* duplicar() const override;

    char getSimbolo() const noexcept override;
    std::string getDescricao() const override;
    void operar(Fabrica& fabrica, int linha, int coluna) override;

    bool podeMelhorar() const noexcept override;
    int getCustoMelhoria() const noexcept override;
    void aplicarMelhoria() noexcept override;
};

#endif // SIMULADOR_PERFURADORA_H
