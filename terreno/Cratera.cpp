#include "Cratera.h"

char Cratera::getSimboloTerreno() const noexcept {
    return '#';
}

std::string Cratera::getDescricao() const {
    return "Cratera";
}

Terreno* Cratera::duplicar() const {
    return new Cratera(*this);
}
