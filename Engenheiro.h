#ifndef SIMULADOR_ENGENHEIRO_H
#define SIMULADOR_ENGENHEIRO_H

#include <string>

class Maquina;

class Engenheiro {
    int id;
    std::string nome;
    Maquina* maquina; // nullptr = livre

public:
    Engenheiro(int id, std::string nome) noexcept;

    int getId() const noexcept;
    const std::string& getNome() const noexcept;
    Maquina* getMaquina() const noexcept;
    void setMaquina(Maquina* novaMaquina) noexcept;
    bool estaLivre() const noexcept;
};

#endif // SIMULADOR_ENGENHEIRO_H
