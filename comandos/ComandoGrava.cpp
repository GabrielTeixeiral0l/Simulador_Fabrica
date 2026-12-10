#include "ComandoGrava.h"

#include <sstream>
#include <utility>

using std::string;

ComandoGrava::ComandoGrava(string nome, string resto) noexcept
    : nome(std::move(nome)), resto(std::move(resto)) {}

bool ComandoGrava::validar() const {
    return !nome.empty() && resto.empty();
}

string ComandoGrava::getAjudaSimples() const {
    return "grava <nome>";
}

string ComandoGrava::getAjuda() const {
    return getAjudaSimples() + "\n"
           "  Significado: Salvaguarda em memoria uma copia do estado completo da fabrica sob o nome indicado.\n"
           "  Condicoes em que falha: nome em falta ou argumentos extra.\n"
           "  Exemplo: grava antes";
}

string ComandoGrava::executar(Fabrica&, Simulador& simulador) {
    simulador.gravarFabrica(nome);
    return "Fabrica gravada com o nome '" + nome + "'.";
}

Comando* ComandoGrava::criarDeStream(std::istringstream& iss) {
    string nome;
    string resto;
    iss >> nome >> resto;
    return new ComandoGrava(nome, resto);
}
