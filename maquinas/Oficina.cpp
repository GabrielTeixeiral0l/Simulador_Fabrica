#include "Oficina.h"
#include "../Fabrica.h"
#include "../Settings.h"
#include "../itens/Item.h"
#include "../itens/KitHabitat.h"

#include <utility>

using std::string;

Oficina::Oficina(Orientacao orientacao) noexcept
    : Maquina(Settings::oficina_custo, orientacao),
      placasFerro(0),
      silicioPuro(0),
      agua(0),
      instantesPassados(0),
      melhorias(0),
      kitPronto(nullptr) {}

Oficina::Oficina(const Oficina& outro)
    : Maquina(outro),
      placasFerro(outro.placasFerro),
      silicioPuro(outro.silicioPuro),
      agua(outro.agua),
      instantesPassados(outro.instantesPassados),
      melhorias(outro.melhorias),
      kitPronto((outro.kitPronto != nullptr) ? outro.kitPronto->duplicar() : nullptr) {}

void Oficina::swap(Oficina& outro) noexcept {
    std::swap(placasFerro, outro.placasFerro);
    std::swap(silicioPuro, outro.silicioPuro);
    std::swap(agua, outro.agua);
    std::swap(instantesPassados, outro.instantesPassados);
    std::swap(melhorias, outro.melhorias);
    std::swap(kitPronto, outro.kitPronto);
}

Oficina& Oficina::operator=(Oficina outro) {
    Maquina::operator=(outro);
    swap(outro);
    return *this;
}

Oficina::~Oficina() noexcept {
    delete kitPronto;
    kitPronto = nullptr;
}

char Oficina::getSimbolo() const noexcept {
    return 'O';
}

string Oficina::getDescricao() const {
    string desc = "Oficina (direcao " + getOrientacaoNome() + ")";
    if (kitPronto != nullptr) {
        desc += " [pronto: Kit de Habitat]";
    } else {
        desc += " [PF:" + std::to_string(placasFerro) + "/" + std::to_string(Settings::oficina_receita_placas_ferro) +
                " SP:" + std::to_string(silicioPuro) + "/" + std::to_string(Settings::oficina_receita_silicio_puro) +
                " A:" + std::to_string(agua) + "/" + std::to_string(Settings::oficina_receita_agua) + "]";
    }
    return desc;
}

bool Oficina::aceitaItem(Item* item) {
    if (item == nullptr || kitPronto != nullptr) {
        return false;
    }

    const string nome = item->getNome();
    if (nome == "Placa de Ferro" && placasFerro < Settings::oficina_receita_placas_ferro) {
        ++placasFerro;
    } else if (nome == "Silicio Puro" && silicioPuro < Settings::oficina_receita_silicio_puro) {
        ++silicioPuro;
    } else if (nome == "Agua" && agua < Settings::oficina_receita_agua) {
        ++agua;
    } else {
        return false;
    }

    delete item;
    return true;
}

void Oficina::operar(Fabrica& fabrica, int linha, int coluna) {
    if (kitPronto != nullptr) {
        tentarEnviarItem(fabrica, linha, coluna, kitPronto);
        return;
    }

    if (placasFerro < Settings::oficina_receita_placas_ferro ||
        silicioPuro < Settings::oficina_receita_silicio_puro ||
        agua < Settings::oficina_receita_agua) {
        return;
    }

    ++instantesPassados;
    const int duracaoBase = Settings::oficina_duracao - melhorias * Settings::oficina_melhoria_reducao_duracao;
    if (instantesPassados >= getDuracaoEfetiva(duracaoBase)) {
        placasFerro -= Settings::oficina_receita_placas_ferro;
        silicioPuro -= Settings::oficina_receita_silicio_puro;
        agua -= Settings::oficina_receita_agua;
        instantesPassados = 0;
        kitPronto = new KitHabitat();
        tentarEnviarItem(fabrica, linha, coluna, kitPronto);
    }
}

bool Oficina::podeMelhorar() const noexcept {
    return melhorias < Settings::oficina_melhoria_max;
}

int Oficina::getCustoMelhoria() const noexcept {
    return Settings::oficina_melhoria_custo;
}

void Oficina::aplicarMelhoria() noexcept {
    if (podeMelhorar()) {
        ++melhorias;
    }
}
