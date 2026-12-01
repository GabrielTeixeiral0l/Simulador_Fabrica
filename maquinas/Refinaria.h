#ifndef SIMULADOR_REFINARIA_H
#define SIMULADOR_REFINARIA_H

#include "Maquina.h"

class Item;

class Refinaria : public Maquina {
    Item* itemEntrada;
    Item* itemSaida;
    int instantesPassados;

public:
    explicit Refinaria(Orientacao orientacao = Orientacao::Este) noexcept;
    Refinaria(const Refinaria& outro);
    Refinaria& operator=(Refinaria outro);
    void swap(Refinaria& outro) noexcept;
    ~Refinaria() noexcept override;

    Maquina* duplicar() const override { return new Refinaria(*this); }

    char getSimbolo() const noexcept override;
    std::string getDescricao() const override;
    bool aceitaItem(Item* item) override;
    void operar(Fabrica& fabrica, int linha, int coluna) override;
};

#endif // SIMULADOR_REFINARIA_H
