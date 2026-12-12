#include "coleccion.h"

Coleccion::Coleccion() : discos(nullptr), cantidadDiscos(0) {
}

Coleccion::Coleccion(const Coleccion& coleccion)
    : discos(nullptr), cantidadDiscos(0) {
    
    setDiscos(coleccion.getDiscos(), coleccion.getCantidadDiscos());
}

Coleccion& Coleccion::operator=(const Coleccion& coleccion) {
    if (this == &coleccion) {
        return *this;
    }

    setDiscos(coleccion.getDiscos(), coleccion.getCantidadDiscos());

    return *this;
}

Coleccion::~Coleccion() {
    liberarDiscos();
}

void Coleccion::liberarDiscos() {
    delete[] discos;
    discos = nullptr;
    cantidadDiscos = 0;
}

const Disco* Coleccion::getDiscos() const {
    return discos;
}

int Coleccion::getCantidadDiscos() const {
    return cantidadDiscos;
}

void Coleccion::setDiscos(const Disco* nuevosDiscos, int cantidad) {
    liberarDiscos();

    if (nuevosDiscos == nullptr || cantidad <= 0) {
        return;
    }

    discos = new Disco[cantidad];
    for (int i = 0; i < cantidad; ++i) {
        discos[i] = nuevosDiscos[i];
    }
    cantidadDiscos = cantidad;
}

void Coleccion::setCantidadDiscos(int cantidadDiscos) {
    this->cantidadDiscos = cantidadDiscos;
}

void Coleccion::agregarDisco(const Disco& disco) {
    int nuevaCantidad = cantidadDiscos + 1;
    Disco* nuevoArreglo = new Disco[nuevaCantidad];

    for (int i = 0; i < cantidadDiscos; ++i) {
        nuevoArreglo[i] = discos[i];
    }

    nuevoArreglo[cantidadDiscos] = disco;

    delete[] discos;
    discos = nuevoArreglo;
    cantidadDiscos = nuevaCantidad;
}

const Disco* Coleccion::buscarDiscoPorId(int idDisco) const {
    const Disco* discos = this->discos;
    int total = this->cantidadDiscos;
    if (discos == nullptr || total <= 0) {
        return nullptr;
    }
    for (int i = 0; i < total; ++i) {
        if (discos[i].getId() == idDisco) {
            return &discos[i];
        }
    }
    return nullptr;
}