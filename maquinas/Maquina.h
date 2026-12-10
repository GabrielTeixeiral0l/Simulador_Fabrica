#ifndef SIMULADOR_MAQUINA_H
#define SIMULADOR_MAQUINA_H

#include <string>
#include "Orientacao.h"

class Fabrica;
class Item;

class Maquina {
    static int proximoId;
    int id;
    Orientacao orientacao;
    int custo;
    int numEngenheiros;
    bool atuouNoInstante = false;

public:
    explicit Maquina(int custo, Orientacao orientacao = Orientacao::Norte) noexcept;
    Maquina(const Maquina& outro) noexcept;
    Maquina& operator=(const Maquina& outro) noexcept;
    virtual ~Maquina() noexcept;

    virtual char getSimbolo() const noexcept = 0;
    virtual std::string getDescricao() const = 0;
    virtual void operar(Fabrica& fabrica, int linha, int coluna) = 0;
    virtual Maquina* duplicar() const = 0;
    virtual bool aceitaItem(Item* item);
    bool jaAtuouNoInstante() const noexcept;
    void setAtuouNoInstante(bool valor) noexcept;

    void rodar() noexcept;
    void setOrientacao(Orientacao novaOrientacao) noexcept;
    Orientacao getOrientacao() const noexcept;
    char getOrientacaoChar() const noexcept;
    std::string getOrientacaoNome() const;

    int getId() const noexcept;
    int getCusto() const noexcept;

    void adicionarEngenheiro() noexcept;
    void removerEngenheiro() noexcept;
    void zerarEngenheiros() noexcept;
    int getNumEngenheiros() const noexcept;
    int getDuracaoEfetiva(int duracaoBase) const noexcept;

    virtual bool podeMelhorar() const noexcept;
    virtual int getCustoMelhoria() const noexcept;
    virtual void aplicarMelhoria() noexcept;

    static Orientacao charParaOrientacao(char c) noexcept;
    static Item* duplicarItem(const Item* item);
    static void libertarItem(Item*& item) noexcept;
    static Maquina* criar(const std::string& tipo, Orientacao orientacao = Orientacao::Este);


    void tentarEnviarItem(Fabrica& fabrica, int linha, int coluna, Item*& item) const;
};

#endif // SIMULADOR_MAQUINA_H
