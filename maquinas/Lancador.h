#ifndef SIMULADOR_LANCADOR_H
#define SIMULADOR_LANCADOR_H

#include "Maquina.h"

class Item;

class Lancador : public Maquina {
    Item* itemArmazenado;
    int instantesRecarga;
    int probPerda;

public:
    explicit Lancador(Orientacao orientacao = Orientacao::Norte) noexcept;
    Lancador(const Lancador& outro);
    Lancador& operator=(Lancador outro);
    void swap(Lancador& outro) noexcept;
    ~Lancador() noexcept override;

    Maquina* duplicar() const override { return new Lancador(*this); }

    char getSimbolo() const noexcept override;
    std::string getDescricao() const override;
    bool aceitaItem(Item* item) override;
    void operar(Fabrica& fabrica, int linha, int coluna) override;

    bool podeMelhorar() const noexcept override;
    int getCustoMelhoria() const noexcept override;
    void aplicarMelhoria() noexcept override;
};

#endif // SIMULADOR_LANCADOR_H
