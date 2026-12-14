#include "cancion.h"


Cancion::Cancion() : id(0){}

Cancion::Cancion(const Cancion& otra)
    : id(otra.id), titulo(otra.titulo), rutaMp3(otra.rutaMp3) {
}
Cancion& Cancion::operator=(const Cancion& otra) {
    if (this == &otra) {
        return *this;
    }

    id = otra.id;
    titulo = otra.titulo;
    rutaMp3 = otra.rutaMp3;

    return *this;
}

Cancion::~Cancion() {
}

int Cancion::getId() const {
    return id;
}

const std::string& Cancion::getTitulo() const {
    return titulo;
}

const std::string& Cancion::getRutaMp3() const {
    return rutaMp3;
}

void Cancion::setId(int id) {
    this->id = id;
}

void Cancion::setTitulo(const const std::string& titulo) {
    this->titulo = titulo;
}

void Cancion::setRutaMp3(const const std::string& rutaMp3) {
    this->rutaMp3 = rutaMp3;
}

