#ifndef SIMULADOR_ENGENHEIRO_H
#define SIMULADOR_ENGENHEIRO_H

#include <string>

class Engenheiro {
    int id;
    std::string nome;
    int maquinaId; // -1 = livre

public:
    Engenheiro(int id, std::string nome) noexcept;

    int getId() const noexcept;
    const std::string& getNome() const noexcept;
    int getMaquinaId() const noexcept;
    void setMaquinaId(int idMaquina) noexcept;
    bool estaLivre() const noexcept;
};

#endif // SIMULADOR_ENGENHEIRO_H
