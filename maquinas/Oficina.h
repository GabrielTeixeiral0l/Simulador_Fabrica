#ifndef SIMULADOR_OFICINA_H
#define SIMULADOR_OFICINA_H

#include "Maquina.h"

class Item;

class Oficina : public Maquina {
    int placasFerro;
    int silicioPuro;
    int agua;
    int instantesPassados;
    int melhorias;
    Item* kitPronto;

public:
    explicit Oficina(Orientacao orientacao = Orientacao::Este) noexcept;
    Oficina(const Oficina& outro);
    Oficina& operator=(Oficina outro);
    void swap(Oficina& outro) noexcept;
    ~Oficina() noexcept override;

    Maquina* duplicar() const override { return new Oficina(*this); }

    char getSimbolo() const noexcept override;
    std::string getDescricao() const override;
    bool aceitaItem(Item* item) override;
    void operar(Fabrica& fabrica, int linha, int coluna) override;

    bool podeMelhorar() const noexcept override;
    int getCustoMelhoria() const noexcept override;
    void aplicarMelhoria() noexcept override;
};

#endif // SIMULADOR_OFICINA_H
