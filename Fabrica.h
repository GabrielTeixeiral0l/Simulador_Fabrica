#ifndef SIMULADOR_FABRICA_H
#define SIMULADOR_FABRICA_H

#include <functional>
#include <string>
#include <vector>
#include "Settings.h"
#include "Engenheiro.h"
#include "terreno/Terreno.h"
#include "maquinas/Maquina.h"

class Item;

class Fabrica {
    int linhas;
    int colunas;
    int creditos;
    int instante;
    Terreno* grelha[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas]{};
    std::vector<Engenheiro> engenheiros;
    int proximoIdEngenheiro;
    int enviadosMinerioFerro = 0;
    int enviadosSilicioBruto = 0;
    int enviadosGelo = 0;
    int enviadosPlacaFerro = 0;
    int enviadosSilicioPuro = 0;
    int enviadosAgua = 0;
    int enviadosKitHabitat = 0;
    std::string resumoUltimoInstante = "Nenhum instante executado";

    Maquina* encontrarMaquinaPorId(int id) noexcept;
    void desassociarEngenheiro(Engenheiro& eng) noexcept;
    void verificarFalenciaEngenheiros() noexcept;

    static void libertarMatrizTerreno(Terreno* matriz[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas]) noexcept;
    void limparGrelha();
    bool estaDentroDosLimites(int linha, int coluna) const noexcept;
    void sortearPosicaoLivre(int& linha, int& coluna) const;
    void criarCrateras(int numeroCrateras);
    void criarDepositos(int numeroDepositos, const std::string& nome, char simbolo);
    static bool parseCoordenadas(const std::string& coordenadas, int& linha, int& coluna) noexcept;
    Terreno* obterTerrenoPorCoord(const std::string& coordenadas) noexcept;
    template <typename Func>
    void paraCadaCelula(Func&& fn) {
        for (int l = 0; l < linhas; ++l) {
            for (int c = 0; c < colunas; ++c) {
                if (grelha[l][c] != nullptr) {
                    fn(l, c, grelha[l][c]);
                }
            }
        }
    }
    template <typename Func>
    void paraCadaCelula(Func&& fn) const {
        for (int l = 0; l < linhas; ++l) {
            for (int c = 0; c < colunas; ++c) {
                if (grelha[l][c] != nullptr) {
                    fn(l, c, grelha[l][c]);
                }
            }
        }
    }

public:
    Fabrica() noexcept;
    Fabrica(const Fabrica& outro);
    Fabrica& operator=(Fabrica outro);
    void swap(Fabrica& outro) noexcept;
    ~Fabrica() noexcept;

    bool gerarAleatoria(int numeroLinhas, int numeroColunas);
    bool carregarFicheiro(const std::string& nomeFicheiro);

    bool comprarMaquina(const std::string& tipoMaquina, const std::string& coordenadas, char orientacao = 'c');
    bool venderMaquina(const std::string& coordenadas);
    bool rodarMaquina(const std::string& coordenadas, char orientacao);
    bool melhorarMaquina(const std::string& coordenadas, std::string& mensagem);

    bool contratarEngenheiro(const std::string& nome, int& idCriado);
    bool atribuirEngenheiro(int idEngenheiro, const std::string& coordenadas, std::string& mensagem);
    bool despedirEngenheiro(int idEngenheiro);

    void avancarInstante(int numeroInstantes = 1);

    void adicionarCreditos(int valor) noexcept;
    void registarEnvioTerra(const Item& item);
    void registarEnvioTerra(const std::string& nomeItem, int valorCreditos);
    std::string getResumoUltimoInstante() const;
    std::string getInfoEngenheiros() const;
    std::string getInfoTotaisEnviados() const;
    static void getPosicaoAdjacente(int linha, int coluna, const Orientacao& orientacao, int& linhaDestino, int& colunaDestino) noexcept;

    std::string getInfoPosicao(int linha, int coluna) const;
    std::string getInfoPosicao(const std::string& coordenadas) const;
    std::string getInfoMaquinas() const;

    int getLinhas() const noexcept;
    int getColunas() const noexcept;
    int getCreditos() const noexcept;
    int getInstante() const noexcept;
    int getNumMaquinas() const noexcept;
    int getNumEngenheiros() const noexcept;
    const Terreno* getTerreno(int linha, int coluna) const noexcept;
    Terreno* getTerreno(int linha, int coluna) noexcept;
};

#endif // SIMULADOR_FABRICA_H