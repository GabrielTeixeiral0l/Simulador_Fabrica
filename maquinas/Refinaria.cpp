#include "Refinaria.h"
#include "../Fabrica.h"
#include "../Settings.h"
#include "../itens/Item.h"
#include "../itens/PlacaFerro.h"
#include "../itens/Agua.h"
#include "../itens/SilicioPuro.h"

#include <utility>

using std::string;

Refinaria::Refinaria(Orientacao orientacao) noexcept
    : Maquina(Settings::refinaria_custo, orientacao),
      itemEntrada(nullptr),
      itemSaida(nullptr),
      instantesPassados(0) {}

Refinaria::Refinaria(const Refinaria& outro)
    : Maquina(outro),
      itemEntrada((outro.itemEntrada != nullptr) ? outro.itemEntrada->duplicar() : nullptr),
      itemSaida((outro.itemSaida != nullptr) ? outro.itemSaida->duplicar() : nullptr),
      instantesPassados(outro.instantesPassados) {}

void Refinaria::swap(Refinaria& outro) noexcept {
    std::swap(itemEntrada, outro.itemEntrada);
    std::swap(itemSaida, outro.itemSaida);
    std::swap(instantesPassados, outro.instantesPassados);
}

Refinaria& Refinaria::operator=(Refinaria outro) {
    Maquina::operator=(outro);
    swap(outro);
    return *this;
}

Refinaria::~Refinaria() noexcept {
    delete itemEntrada;
    itemEntrada = nullptr;
    delete itemSaida;
    itemSaida = nullptr;
}

char Refinaria::getSimbolo() const noexcept {
    return 'R';
}

string Refinaria::getDescricao() const {
    string desc = "Refinaria (direcao " + getOrientacaoNome() + ")";
    if (itemSaida != nullptr) {
        desc += " [pronto: " + itemSaida->getNome() + "]";
    } else if (itemEntrada != nullptr) {
        desc += " [refinando: " + itemEntrada->getNome() + " " +
                std::to_string(instantesPassados) + "/" +
                std::to_string(Settings::refinaria_duracao) + "]";
    }
    return desc;
}

bool Refinaria::aceitaItem(Item* item) {
    if (item == nullptr || itemEntrada != nullptr || itemSaida != nullptr) {
        return false;
    }
    const string nome = item->getNome();
    if (nome != "Minerio de Ferro" && nome != "Gelo" && nome != "Silicio Bruto") {
        return false;
    }
    itemEntrada = item;
    instantesPassados = 0;
    return true;
}

void Refinaria::operar(Fabrica& fabrica, int linha, int coluna) {
    if (itemSaida != nullptr) {
        tentarEnviarItem(fabrica, linha, coluna, itemSaida);
        return;
    }

    if (itemEntrada == nullptr) {
        return;
    }

    ++instantesPassados;
    if (instantesPassados >= getDuracaoEfetiva(Settings::refinaria_duracao)) {
        const string nome = itemEntrada->getNome();
        if (nome == "Minerio de Ferro") {
            itemSaida = new PlacaFerro();
        } else if (nome == "Gelo") {
            itemSaida = new Agua();
        } else if (nome == "Silicio Bruto") {
            itemSaida = new SilicioPuro();
        }
        delete itemEntrada;
        itemEntrada = nullptr;
        instantesPassados = 0;
        tentarEnviarItem(fabrica, linha, coluna, itemSaida);
    }
}
