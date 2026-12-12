#include "Engenheiro.h"
#include <utility>

Engenheiro::Engenheiro(int id, std::string nome) noexcept
    : id(id), nome(std::move(nome)), maquina(nullptr) {}

int Engenheiro::getId() const noexcept {
    return id;
}

const std::string& Engenheiro::getNome() const noexcept {
    return nome;
}

Maquina* Engenheiro::getMaquina() const noexcept {
    return maquina;
}

void Engenheiro::setMaquina(Maquina* novaMaquina) noexcept {
    maquina = novaMaquina;
}

bool Engenheiro::estaLivre() const noexcept {
    return maquina == nullptr;
}
