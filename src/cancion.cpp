#include "cancion.h"
#include <cstring>

void Cancion::copiarCadena(char*& destino, const char* origen) {
    // 1. Liberar memoria anterior si existía
    delete[] destino;
    destino = nullptr;

    // 2. Si el origen es nulo, dejar destino en nullptr de forma segura
    if (origen == nullptr) {
        return;
    }

    // 3. Reservar espacio exacto (+1 para el terminador '\0') y copiar
    std::size_t longitud = std::strlen(origen) + 1;
    destino = new char[longitud];
    std::strcpy(destino, origen);
}

Cancion::Cancion() : id(0), titulo(nullptr), rutaMp3(nullptr){}

Cancion::Cancion(const Cancion& otra)
    : id(otra.id), titulo(nullptr), rutaMp3(nullptr) {
    copiarCadena(titulo, otra.titulo);
    copiarCadena(rutaMp3, otra.rutaMp3);
}

Cancion& Cancion::operator=(const Cancion& otra) {
    if (this == &otra) {
        return *this;
    }

    id = otra.id;
    copiarCadena(titulo, otra.titulo);
    copiarCadena(rutaMp3, otra.rutaMp3);

    return *this;
}

Cancion::~Cancion() {
    id = 0;
    delete[] titulo;
    titulo = nullptr;
    delete[] rutaMp3;    
    rutaMp3 = nullptr;
}

int Cancion::getId() const {
    return id;
}

const char* Cancion::getTitulo() const {
    return titulo;
}

const char* Cancion::getRutaMp3() const {
    return rutaMp3;
}

void Cancion::setId(int id) {
    this->id = id;
}

void Cancion::setTitulo(const char* titulo) {
    copiarCadena(this->titulo, titulo);
}

void Cancion::setRutaMp3(const char* rutaMp3) {
    copiarCadena(this->rutaMp3, rutaMp3);
}

