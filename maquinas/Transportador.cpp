#include "Transportador.h"
#include "../Fabrica.h"
#include "../Settings.h"
#include "../itens/Item.h"

#include <utility>

using std::string;

Transportador::Transportador(Orientacao orientacao) noexcept
    : Maquina(Settings::transportador_custo, orientacao), itemArmazenado(nullptr) {}

Transportador::Transportador(const Transportador& outro)
    : Maquina(outro),
      itemArmazenado((outro.itemArmazenado != nullptr) ? outro.itemArmazenado->duplicar() : nullptr) {}

void Transportador::swap(Transportador& outro) noexcept {
    std::swap(itemArmazenado, outro.itemArmazenado);
}

Transportador& Transportador::operator=(Transportador outro) {
    Maquina::operator=(outro);
    swap(outro);
    return *this;
}

Transportador::~Transportador() noexcept {
    delete itemArmazenado;
    itemArmazenado = nullptr;
}

Maquina* Transportador::duplicar() const {
    return new Transportador(*this);
}

char Transportador::getSimbolo() const noexcept {
    if (itemArmazenado != nullptr) {
        return itemArmazenado->getSimbolo();
    }
    switch (getOrientacaoChar()) {
        case Orientacao::Norte:
            return '^';
        case Orientacao::Este:
            return '>';
        case Orientacao::Sul:
            return 'v';
        case Orientacao::Oeste:
            return '<';
    }
    return '>';
}

string Transportador::getDescricao() const {
    string desc = "Transportador (direcao " + getOrientacaoNome() + ")";
    if (itemArmazenado != nullptr) {
        desc += " com " + itemArmazenado->getNome();
    }
    return desc;
}

bool Transportador::aceitaItem(Item* item) {
    if (itemArmazenado != nullptr || item == nullptr) {
        return false;
    }
    itemArmazenado = item;
    return true;
}

void Transportador::operar(Fabrica& fabrica, int linha, int coluna) {
    tentarEnviarItem(fabrica, linha, coluna, itemArmazenado);
}
