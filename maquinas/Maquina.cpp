#include "Maquina.h"
#include "Perfuradora.h"
#include "Transportador.h"
#include "Refinaria.h"
#include "Oficina.h"
#include "Silo.h"
#include "Lancador.h"

#include "../Fabrica.h"
#include "../Settings.h"
#include "../terreno/Terreno.h"
#include "../itens/Item.h"
#include <algorithm>

using std::string;

int Maquina::proximoId = 1;

Maquina::Maquina(int custo, Orientacao orientacao) noexcept
    : id(proximoId++), orientacao(orientacao), custo(custo), numEngenheiros(0) {}

Maquina::Maquina(const Maquina& outro) noexcept
    : id(outro.id), orientacao(outro.orientacao), custo(outro.custo), numEngenheiros(0) {}

Maquina& Maquina::operator=(const Maquina& outro) noexcept {
    if (this != &outro) {
        id = outro.id;
        orientacao = outro.orientacao;
        custo = outro.custo;
        numEngenheiros = outro.numEngenheiros;
        atuouNoInstante = outro.atuouNoInstante;
    }
    return *this;
}

Item* Maquina::duplicarItem(const Item* item) {
    return (item != nullptr) ? item->duplicar() : nullptr;
}

void Maquina::libertarItem(Item*& item) noexcept {
    delete item;
    item = nullptr;
}

Maquina::~Maquina() noexcept = default;

void Maquina::adicionarEngenheiro() noexcept {
    ++numEngenheiros;
}

void Maquina::removerEngenheiro() noexcept {
    if (numEngenheiros > 0) {
        --numEngenheiros;
    }
}

void Maquina::zerarEngenheiros() noexcept {
    numEngenheiros = 0;
}

int Maquina::getNumEngenheiros() const noexcept {
    return numEngenheiros;
}

int Maquina::getDuracaoEfetiva(int duracaoBase) const noexcept {
    int reduzida = duracaoBase - numEngenheiros * Settings::engenheiro_reducao_duracao;
    return std::max(Settings::maquina_duracao_minima, reduzida);
}

bool Maquina::podeMelhorar() const noexcept {
    return false;
}

int Maquina::getCustoMelhoria() const noexcept {
    return 0;
}

void Maquina::aplicarMelhoria() noexcept {}

void Maquina::rodar() noexcept {
    orientacao.rodar();
}

void Maquina::setOrientacao(Orientacao novaOrientacao) noexcept {
    orientacao = novaOrientacao;
}

Orientacao Maquina::getOrientacao() const noexcept {
    return orientacao;
}

char Maquina::getOrientacaoChar() const noexcept {
    return orientacao.getDirecao();
}

string Maquina::getOrientacaoNome() const {
    return orientacao.getNome();
}

int Maquina::getId() const noexcept {
    return id;
}

int Maquina::getCusto() const noexcept {
    return custo;
}


bool Maquina::aceitaItem(Item*) {
    return false;
}

bool Maquina::jaAtuouNoInstante() const noexcept {
    return atuouNoInstante;
}

void Maquina::setAtuouNoInstante(bool valor) noexcept {
    atuouNoInstante = valor;
}

Orientacao Maquina::charParaOrientacao(char c) noexcept {
    switch (c) {
        case 'c': return Orientacao(Orientacao::Norte);
        case 'b': return Orientacao(Orientacao::Sul);
        case 'e': return Orientacao(Orientacao::Oeste);
        case 'd': return Orientacao(Orientacao::Este);
        default: return Orientacao(Orientacao::Norte);
    }
}

Maquina* Maquina::criar(const string& tipo, Orientacao orientacao) {
    if (tipo == "p") return new Perfuradora(orientacao);
    if (tipo == "t") return new Transportador(orientacao);
    if (tipo == "r") return new Refinaria(orientacao);
    if (tipo == "o") return new Oficina(orientacao);
    if (tipo == "s") return new Silo(orientacao);
    if (tipo == "l") return new Lancador(orientacao);
    return nullptr;
}


void Maquina::tentarEnviarItem(Fabrica& fabrica, int linha, int coluna, Item*& item) const {
    if (item == nullptr) {
        return;
    }

    int linhaDestino = linha;
    int colunaDestino = coluna;
    Fabrica::getPosicaoAdjacente(linha, coluna, getOrientacao(), linhaDestino, colunaDestino);

    Terreno* terrenoDestino = fabrica.getTerreno(linhaDestino, colunaDestino);
    if (terrenoDestino == nullptr || terrenoDestino->getMaquina() == nullptr) {
        return;
    }

    Maquina* destino = terrenoDestino->getMaquina();
    if (destino->aceitaItem(item)) {
        destino->setAtuouNoInstante(true);
        item = nullptr;
    }
}