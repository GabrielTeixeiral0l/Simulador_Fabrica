#ifndef SIMULADOR_TERRENO_H
#define SIMULADOR_TERRENO_H

#include <string>
#include "../maquinas/Maquina.h"

class Terreno {
    Maquina* maquina;
    virtual char getSimboloTerreno() const noexcept = 0;

public:
    Terreno() noexcept;
    Terreno(const Terreno& outro);
    virtual ~Terreno() noexcept;
    Terreno& operator=(const Terreno&) = delete;

    virtual Terreno* duplicar() const = 0;

    char getSimbolo() const noexcept;
    virtual std::string getDescricao() const = 0;

    virtual bool podeConstruir() const noexcept;
    virtual bool isSolo() const noexcept;
    virtual bool esgotado() const noexcept;
    virtual bool extrair(int quantidade = 1) noexcept;
    virtual int getQuantidade() const noexcept;

    bool colocarMaquina(Maquina* novaMaquina) noexcept;
    Maquina* removerMaquina() noexcept;
    const Maquina* getMaquina() const noexcept;
    Maquina* getMaquina() noexcept;

    virtual Item* extrairItem();
};

#endif // SIMULADOR_TERRENO_H
