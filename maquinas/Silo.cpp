#include "Silo.h"
#include "../Fabrica.h"
#include "../Settings.h"
#include "../FerramentasAuxiliares.h"

using std::string;

Silo::Silo(Orientacao orientacao) noexcept
    : Maquina(Settings::silo_custo, orientacao), probPerda(Settings::silo_prob_perda) {}

Silo::~Silo() noexcept = default;

char Silo::getSimbolo() const noexcept {
    return 'S';
}

string Silo::getDescricao() const {
    return armazenamento.getInfoEstado() + " (direcao " + getOrientacaoNome() + ")";
}

bool Silo::aceitaItem(Item* item) {
    return armazenamento.adicionarItem(item);
}

void Silo::operar(Fabrica& fabrica, int linha, int coluna) {
    if (armazenamento.getQuantidadeTotal() > 0 && FerramentasAuxiliares::ocorreEvento(probPerda)) {
        armazenamento.descartarItemMaisAntigo();
    }

    Item* maisAntigo = armazenamento.obterItemMaisAntigo();
    if (maisAntigo == nullptr) {
        return;
    }

    int linhaDestino = linha;
    int colunaDestino = coluna;
    Fabrica::getPosicaoAdjacente(linha, coluna, getOrientacao(), linhaDestino, colunaDestino);

    Terreno* terrenoDestino = fabrica.getTerreno(linhaDestino, colunaDestino);
    if (terrenoDestino == nullptr || terrenoDestino->getMaquina() == nullptr) {
        return;
    }

    if (terrenoDestino->getMaquina()->aceitaItem(maisAntigo)) {
        Item* transferido = nullptr;
        armazenamento.removerItemMaisAntigo(transferido);
    }
}

bool Silo::podeMelhorar() const noexcept {
    return probPerda > 0;
}

int Silo::getCustoMelhoria() const noexcept {
    return Settings::silo_melhoria_custo;
}

void Silo::aplicarMelhoria() noexcept {
    probPerda = std::max(0, probPerda - Settings::silo_melhoria_reducao_prob);
}

Maquina* Silo::duplicar() const {
    return new Silo(*this);
}
