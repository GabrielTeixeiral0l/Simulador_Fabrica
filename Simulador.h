#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "Fabrica.h"
#include "Ecra.h"
#include <map>
#include <string>

class Simulador {
    Fabrica fabrica;
    Ecra ecra;
    bool emExecucao;
    std::string ultimaMensagem;
    std::map<std::string, Fabrica> gravacoes;

    void desenharEcraInicial();
    void desenharRegua() noexcept;
    void desenharGrelha() noexcept;
    void desenharPainel(int colunaPainel);
    void desenharFabrica();
    static std::string extrairResumoPainel(const std::string& texto);

public:
    Simulador();

    void atualizarEcra();
    std::string processarLinha(const std::string& linha);
    void parar() noexcept;
    void executar();

    void gravarFabrica(const std::string& nome);
    bool recuperarFabrica(const std::string& nome);
};

#endif // SIMULADOR_H