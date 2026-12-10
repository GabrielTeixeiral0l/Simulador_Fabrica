#include "Lancador.h"
#include "../Fabrica.h"
#include "../Settings.h"
#include "../FerramentasAuxiliares.h"
#include "../itens/Item.h"

#include <utility>

using std::string;

Lancador::Lancador(Orientacao orientacao) noexcept
    : Maquina(Settings::lancador_custo, orientacao),
      itemArmazenado(nullptr),
      instantesRecarga(0),
      probPerda(Settings::lancador_prob_perda) {}

Lancador::Lancador(const Lancador& outro)
    : Maquina(outro),
      itemArmazenado((outro.itemArmazenado != nullptr) ? outro.itemArmazenado->duplicar() : nullptr),
      instantesRecarga(outro.instantesRecarga),
      probPerda(outro.probPerda) {}

void Lancador::swap(Lancador& outro) noexcept {
    std::swap(itemArmazenado, outro.itemArmazenado);
    std::swap(instantesRecarga, outro.instantesRecarga);
    std::swap(probPerda, outro.probPerda);
}

Lancador& Lancador::operator=(Lancador outro) {
    Maquina::operator=(outro);
    swap(outro);
    return *this;
}

Lancador::~Lancador() noexcept {
    delete itemArmazenado;
    itemArmazenado = nullptr;
}

char Lancador::getSimbolo() const noexcept {
    return 'L';
}

string Lancador::getDescricao() const {
    string desc = "Lancador (direcao " + getOrientacaoNome() + ")";
    if (itemArmazenado != nullptr) {
        desc += " [carregado: " + itemArmazenado->getNome() + "]";
    }
    return desc;
}

bool Lancador::aceitaItem(Item* item) {
    if (item == nullptr || itemArmazenado != nullptr) {
        return false;
    }
    itemArmazenado = item;
    return true;
}

void Lancador::operar(Fabrica& fabrica, int, int) {
    const int recargaEfetiva = getDuracaoEfetiva(Settings::lancador_recarga);
    if (instantesRecarga < recargaEfetiva) {
        ++instantesRecarga;
    }

    if (itemArmazenado != nullptr && instantesRecarga >= recargaEfetiva) {
        if (!FerramentasAuxiliares::probabilidadeOcorre(probPerda)) {
            fabrica.registarEnvioTerra(itemArmazenado->getNome(), itemArmazenado->getValor());
        }
        delete itemArmazenado;
        itemArmazenado = nullptr;
        instantesRecarga = 0;
    }
}

bool Lancador::podeMelhorar() const noexcept {
    return probPerda > 0;
}

int Lancador::getCustoMelhoria() const noexcept {
    return Settings::lancador_melhoria_custo;
}

void Lancador::aplicarMelhoria() noexcept {
    probPerda = std::max(0, probPerda - Settings::lancador_melhoria_reducao_prob);
}
