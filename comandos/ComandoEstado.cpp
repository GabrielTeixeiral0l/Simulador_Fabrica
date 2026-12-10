#include "ComandoEstado.h"
#include "../Fabrica.h"

#include <sstream>
#include <utility>

using std::string;

ComandoEstado::ComandoEstado(string resto) noexcept
    : resto(std::move(resto)) {}

bool ComandoEstado::validar() const {
    return resto.empty();
}

string ComandoEstado::getAjudaSimples() const {
    return "estado";
}

string ComandoEstado::getAjuda() const {
    return getAjudaSimples() + "\n"
           "  Significado: Apresenta instante, creditos, maquinas, engenheiros e itens enviados para a Terra.\n"
           "  Condicoes em que falha: parametros adicionais inesperados.\n"
           "  Exemplo: estado";
}

string ComandoEstado::executar(Fabrica& fabrica, Simulador&) {
    std::ostringstream oss;
    oss << "Estado da Fabrica:\n"
        << "  Instante: " << fabrica.getInstante() << "\n"
        << "  Creditos: " << fabrica.getCreditos() << "\n";

    int numMaquinas = 0;
    std::ostringstream maquinasOss;
    for (int l = 0; l < fabrica.getLinhas(); ++l) {
        for (int c = 0; c < fabrica.getColunas(); ++c) {
            const Terreno* t = fabrica.getTerreno(l, c);
            if (t != nullptr && t->getMaquina() != nullptr) {
                const Maquina* m = t->getMaquina();
                char lChar = static_cast<char>('a' + l);
                char cChar = static_cast<char>('a' + c);
                maquinasOss << "    - [" << lChar << cChar << "] " << m->getDescricao()
                           << " (ID: " << m->getId()
                           << ", dir: " << m->getOrientacaoNome()
                           << ", eng: " << m->getNumEngenheiros() << ")\n";
                ++numMaquinas;
            }
        }
    }
    oss << "  Maquinas (" << numMaquinas << " instaladas):\n";
    if (numMaquinas == 0) {
        oss << "    (nenhuma maquina instalada)\n";
    } else {
        oss << maquinasOss.str();
    }

    oss << "  Engenheiros (" << fabrica.getNumEngenheiros() << "):\n"
        << fabrica.getInfoEngenheiros();

    oss << "  Itens enviados com sucesso para a Terra (desde o inicio):\n"
        << fabrica.getInfoTotaisEnviados();

    return oss.str();
}

Comando* ComandoEstado::criarDeStream(std::istringstream& iss) {
    string resto;
    iss >> resto;
    return new ComandoEstado(resto);
}
