#include "itens/Item.h"
#include "Fabrica.h"
#include "terreno/Solo.h"
#include "terreno/Cratera.h"
#include "terreno/Deposito.h"
#include "FerramentasAuxiliares.h"
#include <fstream>
#include <utility>

using std::string;

Fabrica::Fabrica() noexcept
    : linhas(0), colunas(0), creditos(Settings::fabrica_creditos_iniciais), instante(1), proximoIdEngenheiro(1) {
}

Fabrica::Fabrica(const Fabrica& outro)
    : linhas(outro.linhas),
      colunas(outro.colunas),
      creditos(outro.creditos),
      instante(outro.instante),
      engenheiros(outro.engenheiros),
      proximoIdEngenheiro(outro.proximoIdEngenheiro) {
    for (auto& eng : engenheiros) {
        eng.setMaquinaId(-1);
    }
    try {
        for (int l = 0; l < linhas; ++l) {
            for (int c = 0; c < colunas; ++c) {
                grelha[l][c] = (outro.grelha[l][c] != nullptr) ? outro.grelha[l][c]->duplicar() : nullptr;
            }
        }
    } catch (...) {
        libertarMatrizTerreno(grelha);
        throw;
    }
}

void Fabrica::swap(Fabrica& outro) noexcept {
    std::swap(linhas, outro.linhas);
    std::swap(colunas, outro.colunas);
    std::swap(creditos, outro.creditos);
    std::swap(instante, outro.instante);
    std::swap(engenheiros, outro.engenheiros);
    std::swap(proximoIdEngenheiro, outro.proximoIdEngenheiro);
    for (int l = 0; l < Settings::fabrica_max_linhas; ++l) {
        for (int c = 0; c < Settings::fabrica_max_colunas; ++c) {
            std::swap(grelha[l][c], outro.grelha[l][c]);
        }
    }
}

Fabrica& Fabrica::operator=(Fabrica outro) {
    swap(outro);
    return *this;
}

Fabrica::~Fabrica() noexcept {
    libertarMatrizTerreno(grelha);
}

void Fabrica::libertarMatrizTerreno(Terreno* matriz[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas]) noexcept {
    for (int l = 0; l < Settings::fabrica_max_linhas; ++l) {
        for (int c = 0; c < Settings::fabrica_max_colunas; ++c) {
            delete matriz[l][c];
            matriz[l][c] = nullptr;
        }
    }
}

void Fabrica::limparGrelha() {
    libertarMatrizTerreno(grelha);
    for (int l = 0; l < linhas; ++l) {
        for (int c = 0; c < colunas; ++c) {
            grelha[l][c] = new Solo();
        }
    }
}

bool Fabrica::estaDentroDosLimites(int linha, int coluna) const noexcept {
    return linha >= 0 && linha < linhas && coluna >= 0 && coluna < colunas;
}

void Fabrica::sortearPosicaoLivre(int& linha, int& coluna) const {
    do {
        linha = FerramentasAuxiliares::gerarInteiro(0, linhas - 1);
        coluna = FerramentasAuxiliares::gerarInteiro(0, colunas - 1);
    } while (grelha[linha][coluna] != nullptr && !grelha[linha][coluna]->isSolo());
}

void Fabrica::criarCrateras(int numeroCrateras) {
    int linha, coluna;
    for (int i = 0; i < numeroCrateras; ++i) {
        sortearPosicaoLivre(linha, coluna);
        delete grelha[linha][coluna];
        grelha[linha][coluna] = new Cratera();
    }
}

void Fabrica::criarDepositos(int numeroDepositos, const string& nome, char simbolo) {
    int linha, coluna;
    for (int i = 0; i < numeroDepositos; ++i) {
        sortearPosicaoLivre(linha, coluna);
        int qtd = FerramentasAuxiliares::gerarInteiro(Settings::deposito_quantidade_min, Settings::deposito_quantidade_max);
        delete grelha[linha][coluna];
        grelha[linha][coluna] = new Deposito(simbolo, nome, qtd);
    }
}

bool Fabrica::parseCoordenadas(const string& coordenadas, int& linha, int& coluna) noexcept {
    if (!FerramentasAuxiliares::isCoordenada(coordenadas)) {
        return false;
    }
    char l = coordenadas[0], c = coordenadas[1];
    linha = (l >= 'a' && l <= 'z') ? (l - 'a') : (l - 'A');
    coluna = (c >= 'a' && c <= 'z') ? (c - 'a') : (c - 'A');
    return true;
}

Terreno* Fabrica::obterTerrenoPorCoord(const string& coordenadas) noexcept {
    int l, c;
    if (!parseCoordenadas(coordenadas, l, c) || !estaDentroDosLimites(l, c)) {
        return nullptr;
    }
    return grelha[l][c];
}

bool Fabrica::gerarAleatoria(int numeroLinhas, int numeroColunas) {
    if (numeroLinhas < 1 || numeroLinhas > Settings::fabrica_max_linhas || numeroColunas < 1 || numeroColunas > Settings::fabrica_max_colunas) {
        return false;
    }

    linhas = numeroLinhas;
    colunas = numeroColunas;
    limparGrelha();
    creditos = Settings::fabrica_creditos_iniciais;
    instante = 1;

    int totalCelulas = linhas * colunas;
    int celulasNecessarias = Settings::fabrica_num_crateras
                           + Settings::fabrica_num_depositos_ferro
                           + Settings::fabrica_num_depositos_silicio
                           + Settings::fabrica_num_depositos_gelo;

    if (totalCelulas >= celulasNecessarias) {
        criarCrateras(Settings::fabrica_num_crateras);
        criarDepositos(Settings::fabrica_num_depositos_ferro, "Ferro", '%');
        criarDepositos(Settings::fabrica_num_depositos_silicio, "Silicio", '$');
        criarDepositos(Settings::fabrica_num_depositos_gelo, "Gelo", '~');
    }

    return true;
}

bool Fabrica::carregarFicheiro(const string& nomeFicheiro) {
    std::ifstream fich(nomeFicheiro);
    if (!fich.is_open()) {
        return false;
    }

    int linhasFich, colunasFich;
    if (!(fich >> linhasFich >> colunasFich)) {
        return false;
    }

    if (linhasFich < 1 || linhasFich > Settings::fabrica_max_linhas || colunasFich < 1 || colunasFich > Settings::fabrica_max_colunas) {
        return false;
    }

    Terreno* temp[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas]{};

    for (int i = 0; i < linhasFich; ++i) {
        string linhaMapa;
        fich >> linhaMapa;
        if (static_cast<int>(linhaMapa.length()) != colunasFich) {
            libertarMatrizTerreno(temp);
            return false;
        }

        for (int j = 0; j < colunasFich; ++j) {
            char ch = linhaMapa[j];
            int qtd = FerramentasAuxiliares::gerarInteiro(Settings::deposito_quantidade_min, Settings::deposito_quantidade_max);

            if (ch == '.') temp[i][j] = new Solo();
            else if (ch == '#') temp[i][j] = new Cratera();
            else if (ch == '%') temp[i][j] = new Deposito('%', "Ferro", qtd);
            else if (ch == '$') temp[i][j] = new Deposito('$', "Silicio", qtd);
            else if (ch == '~') temp[i][j] = new Deposito('~', "Gelo", qtd);
            else {
                libertarMatrizTerreno(temp);
                return false;
            }
        }
    }

    libertarMatrizTerreno(grelha);
    linhas = linhasFich;
    colunas = colunasFich;
    creditos = Settings::fabrica_creditos_iniciais;
    instante = 1;

    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            grelha[i][j] = temp[i][j];
            temp[i][j] = nullptr;
        }
    }

    return true;
}

bool Fabrica::comprarMaquina(const string& tipoMaquina, const string& coordenadas, char orientacao) {
    Terreno* terreno = obterTerrenoPorCoord(coordenadas);
    if (terreno == nullptr || !terreno->podeConstruir()) {
        return false;
    }

    Maquina* novaMaquina = Maquina::criar(tipoMaquina, Maquina::charParaOrientacao(orientacao));
    if (novaMaquina == nullptr) {
        return false;
    }

    if (creditos < novaMaquina->getCusto()) {
        delete novaMaquina;
        return false;
    }

    creditos -= novaMaquina->getCusto();
    terreno->colocarMaquina(novaMaquina);
    return true;
}

bool Fabrica::venderMaquina(const string& coordenadas) {
    Terreno* terreno = obterTerrenoPorCoord(coordenadas);
    if (terreno == nullptr) {
        return false;
    }

    Maquina* maquina = terreno->removerMaquina();
    if (maquina == nullptr) {
        return false;
    }

    const int idMaquina = maquina->getId();
    for (auto& eng : engenheiros) {
        if (eng.getMaquinaId() == idMaquina) {
            eng.setMaquinaId(-1);
        }
    }

    creditos += (maquina->getCusto() * Settings::maquina_percentagem_venda) / 100;
    delete maquina;
    return true;
}

bool Fabrica::rodarMaquina(const string& coordenadas, char orientacao) {
    if (orientacao != 'c' && orientacao != 'b' && orientacao != 'e' && orientacao != 'd') {
        return false;
    }

    Terreno* terreno = obterTerrenoPorCoord(coordenadas);
    Maquina* maquina = (terreno != nullptr) ? terreno->getMaquina() : nullptr;
    if (maquina == nullptr) {
        return false;
    }

    maquina->setOrientacao(Maquina::charParaOrientacao(orientacao));
    return true;
}

void Fabrica::avancarInstante(int numeroInstantes) {
    if (numeroInstantes < 1) {
        return;
    }

    for (int passo = 0; passo < numeroInstantes; ++passo) {
        ++instante;
        const int creditosAntes = creditos;
        int enviadosNoInstante = 0;
        int creditosGanhosNoInstante = 0;
        int maquinasAtuaram = 0;
        int maquinasBloqueadas = 0;
        int depositosEsgotados = 0;

        for (int l = 0; l < linhas; ++l) {
            for (int c = 0; c < colunas; ++c) {
                if (grelha[l][c] != nullptr && grelha[l][c]->getMaquina() != nullptr) {
                    grelha[l][c]->getMaquina()->setAtuouNoInstante(false);
                }
            }
        }

        for (int linha = 0; linha < linhas; ++linha) {
            for (int coluna = 0; coluna < colunas; ++coluna) {
                Terreno* t = grelha[linha][coluna];
                if (t == nullptr) {
                    continue;
                }
                Maquina* maquina = t->getMaquina();
                if (maquina == nullptr || maquina->jaAtuouNoInstante()) {
                    continue;
                }

                const int creditosPreMaquina = creditos;
                const string descAntes = maquina->getDescricao();
                maquina->operar(*this, linha, coluna);
                maquina->setAtuouNoInstante(true);
                ++maquinasAtuaram;

                if (creditos > creditosPreMaquina) {
                    const int ganho = creditos - creditosPreMaquina;
                    creditosGanhosNoInstante += ganho;
                    ++enviadosNoInstante;
                }

                if (descAntes == maquina->getDescricao() && maquina->getSimbolo() != 'S') {
                    ++maquinasBloqueadas;
                }

                if (grelha[linha][coluna]->esgotado()) {
                    Terreno* antigo = grelha[linha][coluna];
                    Maquina* mAtual = antigo->removerMaquina();
                    delete antigo;
                    Solo* novoSolo = new Solo();
                    if (mAtual != nullptr) {
                        novoSolo->colocarMaquina(mAtual);
                    }
                    grelha[linha][coluna] = novoSolo;
                    ++depositosEsgotados;
                }
            }
        }

        const int salarios = static_cast<int>(engenheiros.size()) * Settings::engenheiro_salario;
        creditos -= salarios;
        const int engAntesFalencia = static_cast<int>(engenheiros.size());
        verificarFalenciaEngenheiros();
        const bool falenciaOcorreu = (engAntesFalencia > 0 && engenheiros.empty());

        std::string partes;
        if (maquinasAtuaram > 0) {
            partes += std::to_string(maquinasAtuaram) + " maq";
        }
        if (enviadosNoInstante > 0) {
            if (!partes.empty()) partes += ", ";
            partes += "env:" + std::to_string(enviadosNoInstante) + " (+" + std::to_string(creditosGanhosNoInstante) + " cr)";
        }
        if (maquinasBloqueadas > 0) {
            if (!partes.empty()) partes += ", ";
            partes += "paradas:" + std::to_string(maquinasBloqueadas);
        }
        if (depositosEsgotados > 0) {
            if (!partes.empty()) partes += ", ";
            partes += "dep esg:" + std::to_string(depositosEsgotados);
        }
        if (salarios > 0) {
            if (!partes.empty()) partes += ", ";
            partes += "sal:-" + std::to_string(salarios);
        }
        if (falenciaOcorreu) {
            if (!partes.empty()) partes += ", ";
            partes += "eng sairam";
        }
        if (partes.empty() && creditos != creditosAntes) {
            partes = "creditos alterados";
        }
        resumoUltimoInstante = partes.empty() ? "Sem atividade" : partes;
    }
}

string Fabrica::getInfoPosicao(int linha, int coluna) const {
    if (!estaDentroDosLimites(linha, coluna)) {
        return "Posicao fora dos limites da fabrica";
    }

    string rotuloPosicao;
    if (linha >= 0 && linha < Settings::fabrica_max_linhas && coluna >= 0 && coluna < Settings::fabrica_max_colunas) {
        rotuloPosicao += static_cast<char>('a' + linha);
        rotuloPosicao += static_cast<char>('a' + coluna);
    } else {
        rotuloPosicao = "(" + std::to_string(linha) + "," + std::to_string(coluna) + ")";
    }

    const Terreno* terreno = grelha[linha][coluna];
    if (terreno == nullptr) {
        return "Posicao " + rotuloPosicao + ": Vazia";
    }

    string descricao = terreno->getDescricao();
    const Maquina* maquina = terreno->getMaquina();
    if (maquina != nullptr) {
        descricao += " [ID: " + std::to_string(maquina->getId())
                  + ", dir: " + maquina->getOrientacaoNome()
                  + ", eng: " + std::to_string(maquina->getNumEngenheiros()) + "]";
    }

    return "Posicao " + rotuloPosicao + ": " + descricao;
}

string Fabrica::getInfoPosicao(const string& coordenadas) const {
    int linha = 0;
    int coluna = 0;
    if (!parseCoordenadas(coordenadas, linha, coluna)) {
        return "Coordenadas invalidas (devem ter 2 letras, ex: ce)";
    }
    return getInfoPosicao(linha, coluna);
}

int Fabrica::getLinhas() const noexcept { return linhas; }
int Fabrica::getColunas() const noexcept { return colunas; }
int Fabrica::getCreditos() const noexcept { return creditos; }
int Fabrica::getInstante() const noexcept { return instante; }

int Fabrica::getNumMaquinas() const noexcept {
    int numMaquinas = 0;
    for (int l = 0; l < linhas; ++l) {
        for (int c = 0; c < colunas; ++c) {
            if (grelha[l][c] != nullptr && grelha[l][c]->getMaquina() != nullptr) {
                ++numMaquinas;
            }
        }
    }
    return numMaquinas;
}

const Terreno* Fabrica::getTerreno(int linha, int coluna) const noexcept {
    return estaDentroDosLimites(linha, coluna) ? grelha[linha][coluna] : nullptr;
}

Terreno* Fabrica::getTerreno(int linha, int coluna) noexcept {
    return estaDentroDosLimites(linha, coluna) ? grelha[linha][coluna] : nullptr;
}

void Fabrica::adicionarCreditos(int valor) noexcept {
    creditos += valor;
    if (creditos < 0) {
        creditos = 0;
    }
}

void Fabrica::getPosicaoAdjacente(int linha, int coluna, const Orientacao& orientacao, int& linhaDestino, int& colunaDestino) noexcept {
    linhaDestino = linha + orientacao.getPassoLinha();
    colunaDestino = coluna + orientacao.getPassoColuna();
}

string Fabrica::getInfoMaquinas() const {
    string resultado;
    for (int linha = 0; linha < linhas; ++linha) {
        for (int coluna = 0; coluna < colunas; ++coluna) {
            if (grelha[linha][coluna] != nullptr && grelha[linha][coluna]->getMaquina() != nullptr) {
                if (!resultado.empty()) {
                    resultado += '\n';
                }
                resultado += getInfoPosicao(linha, coluna);
            }
        }
    }
    return resultado.empty() ? "Nenhuma maquina na fabrica" : resultado;
}

Maquina* Fabrica::encontrarMaquinaPorId(int id) noexcept {
    if (id < 0) {
        return nullptr;
    }
    for (int l = 0; l < linhas; ++l) {
        for (int c = 0; c < colunas; ++c) {
            if (grelha[l][c] != nullptr) {
                Maquina* m = grelha[l][c]->getMaquina();
                if (m != nullptr && m->getId() == id) {
                    return m;
                }
            }
        }
    }
    return nullptr;
}

void Fabrica::desassociarEngenheiro(Engenheiro& eng) noexcept {
    if (!eng.estaLivre()) {
        Maquina* antiga = encontrarMaquinaPorId(eng.getMaquinaId());
        if (antiga != nullptr) {
            antiga->removerEngenheiro();
        }
        eng.setMaquinaId(-1);
    }
}

void Fabrica::verificarFalenciaEngenheiros() noexcept {
    if (creditos > 0 || engenheiros.empty()) {
        return;
    }
    engenheiros.clear();
    for (int l = 0; l < linhas; ++l) {
        for (int c = 0; c < colunas; ++c) {
            if (grelha[l][c] != nullptr && grelha[l][c]->getMaquina() != nullptr) {
                grelha[l][c]->getMaquina()->zerarEngenheiros();
            }
        }
    }
}

bool Fabrica::contratarEngenheiro(const string& nome, int& idCriado) {
    if (nome.empty() || creditos < Settings::engenheiro_custo_contratacao) {
        return false;
    }
    creditos -= Settings::engenheiro_custo_contratacao;
    idCriado = proximoIdEngenheiro++;
    engenheiros.emplace_back(idCriado, nome);
    verificarFalenciaEngenheiros();
    return true;
}

bool Fabrica::atribuirEngenheiro(int idEngenheiro, const string& coordenadas, string& mensagem) {
    Terreno* terreno = obterTerrenoPorCoord(coordenadas);
    Maquina* destino = (terreno != nullptr) ? terreno->getMaquina() : nullptr;
    if (destino == nullptr) {
        mensagem = "Posicao invalida ou sem maquina em '" + coordenadas + "'.";
        return false;
    }

    for (auto& eng : engenheiros) {
        if (eng.getId() == idEngenheiro) {
            desassociarEngenheiro(eng);
            eng.setMaquinaId(destino->getId());
            destino->adicionarEngenheiro();
            mensagem = "Engenheiro #" + std::to_string(idEngenheiro) + " (" + eng.getNome() +
                       ") atribuido a maquina em '" + coordenadas + "'.";
            return true;
        }
    }

    mensagem = "Engenheiro #" + std::to_string(idEngenheiro) + " nao encontrado.";
    return false;
}

bool Fabrica::despedirEngenheiro(int idEngenheiro) {
    for (auto it = engenheiros.begin(); it != engenheiros.end(); ++it) {
        if (it->getId() == idEngenheiro) {
            desassociarEngenheiro(*it);
            engenheiros.erase(it);
            return true;
        }
    }
    return false;
}

bool Fabrica::melhorarMaquina(const string& coordenadas, string& mensagem) {
    Terreno* terreno = obterTerrenoPorCoord(coordenadas);
    Maquina* maquina = (terreno != nullptr) ? terreno->getMaquina() : nullptr;
    if (maquina == nullptr) {
        mensagem = "Posicao invalida ou sem maquina em '" + coordenadas + "'.";
        return false;
    }

    if (!maquina->podeMelhorar()) {
        mensagem = "Maquina em '" + coordenadas + "' nao pode ser melhorada (ou ja atingiu o maximo).";
        return false;
    }

    const int custo = maquina->getCustoMelhoria();
    if (creditos < custo) {
        mensagem = "Creditos insuficientes para melhorar (custo: " + std::to_string(custo) + ").";
        return false;
    }

    creditos -= custo;
    maquina->aplicarMelhoria();
    verificarFalenciaEngenheiros();
    mensagem = "Maquina em '" + coordenadas + "' melhorada por " + std::to_string(custo) + " creditos.";
    return true;
}

int Fabrica::getNumEngenheiros() const noexcept {
    return static_cast<int>(engenheiros.size());
}

void Fabrica::registarEnvioTerra(const Item& item) {
    adicionarCreditos(item.getValor());
    item.contabilizarEnvioTerra(enviadosMinerioFerro, enviadosSilicioBruto, enviadosGelo,
                                 enviadosPlacaFerro, enviadosSilicioPuro, enviadosAgua,
                                 enviadosKitHabitat);
}

void Fabrica::registarEnvioTerra(const string& nomeItem, int valorCreditos) {
    adicionarCreditos(valorCreditos);
    if (nomeItem == "minerio_ferro") ++enviadosMinerioFerro;
    else if (nomeItem == "silicio_bruto") ++enviadosSilicioBruto;
    else if (nomeItem == "gelo") ++enviadosGelo;
    else if (nomeItem == "placa_ferro") ++enviadosPlacaFerro;
    else if (nomeItem == "silicio_puro") ++enviadosSilicioPuro;
    else if (nomeItem == "agua") ++enviadosAgua;
    else if (nomeItem == "kit_habitat") ++enviadosKitHabitat;
}

string Fabrica::getResumoUltimoInstante() const {
    return resumoUltimoInstante;
}

string Fabrica::getInfoEngenheiros() const {
    if (engenheiros.empty()) {
        return "    (nenhum engenheiro contratado)\n";
    }
    string out;
    for (const auto& eng : engenheiros) {
        out += "    - #" + std::to_string(eng.getId()) + " " + eng.getNome() + ": ";
        if (eng.estaLivre()) {
            out += "livre\n";
        } else {
            out += "associado a maquina ID " + std::to_string(eng.getMaquinaId()) + "\n";
        }
    }
    return out;
}

string Fabrica::getInfoTotaisEnviados() const {
    return "    - Minerio de ferro: " + std::to_string(enviadosMinerioFerro) + "\n"
         + "    - Silicio bruto: " + std::to_string(enviadosSilicioBruto) + "\n"
         + "    - Gelo: " + std::to_string(enviadosGelo) + "\n"
         + "    - Placa de ferro: " + std::to_string(enviadosPlacaFerro) + "\n"
         + "    - Silicio puro: " + std::to_string(enviadosSilicioPuro) + "\n"
         + "    - Agua: " + std::to_string(enviadosAgua) + "\n"
         + "    - Kit de habitat: " + std::to_string(enviadosKitHabitat) + "\n";
}
