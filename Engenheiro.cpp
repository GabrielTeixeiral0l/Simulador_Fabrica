#include "Engenheiro.h"
#include <utility>

Engenheiro::Engenheiro(int id, std::string nome) noexcept
    : id(id), nome(std::move(nome)), maquinaId(-1) {}

int Engenheiro::getId() const noexcept {
    return id;
}

const std::string& Engenheiro::getNome() const noexcept {
    return nome;
}

int Engenheiro::getMaquinaId() const noexcept {
    return maquinaId;
}

void Engenheiro::setMaquinaId(int idMaquina) noexcept {
    maquinaId = idMaquina;
}

bool Engenheiro::estaLivre() const noexcept {
    return maquinaId == -1;
}
