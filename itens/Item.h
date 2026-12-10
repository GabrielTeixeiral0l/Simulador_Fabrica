#ifndef SIMULADOR_ITEM_H
#define SIMULADOR_ITEM_H

#include <string>

class Item {
    std::string nome;
    char simbolo;
    int valor;

protected:
    Item(std::string nome, char simbolo, int valor) noexcept;

public:
    virtual ~Item() noexcept;

    std::string getNome() const;
    char getSimbolo() const noexcept;
    int getValor() const noexcept;

    virtual Item* duplicar() const = 0;

    virtual bool podeRefinar() const noexcept;
    virtual Item* criarItemRefinado() const;
    virtual bool aceitarEmOficina(int& placasFerro, int& silicioPuro, int& agua,
                                   int maxPlacas, int maxSilicio, int maxAgua) const noexcept;
    virtual void contabilizarEnvioTerra(int& minerioFerro, int& silicioBruto, int& gelo,
                                        int& placaFerro, int& silicioPuro, int& agua,
                                        int& kitHabitat) const noexcept;
};

#endif // SIMULADOR_ITEM_H
