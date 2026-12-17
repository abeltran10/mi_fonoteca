#include "disco.h"

void Disco::liberarCanciones() {
    delete[] canciones;
    canciones = nullptr;
    cantidadCanciones = 0;
}

Disco::Disco() : id(0) {
    canciones = nullptr;
    cantidadCanciones = 0;
}

Disco::Disco(const Disco& otro)
    : id(otro.id),
      titulo(otro.titulo),
      artista(otro.artista),
      canciones(nullptr),
      cantidadCanciones(otro.cantidadCanciones) {
    if (cantidadCanciones > 0 && otro.canciones != nullptr) {
        canciones = new Cancion[cantidadCanciones];
        for (int i = 0; i < cantidadCanciones; ++i) {
            canciones[i] = otro.canciones[i];
        }
    } else {
        cantidadCanciones = 0;
    }
}

Disco& Disco::operator=(const Disco& otro) {
    if (this == &otro) {
        return *this;
    }

    delete[] canciones;
    canciones = nullptr;
    cantidadCanciones = 0;

    id = otro.id;
    titulo = otro.titulo;
    artista = otro.artista;

    if (otro.cantidadCanciones > 0 && otro.canciones != nullptr) {
        cantidadCanciones = otro.cantidadCanciones;
        canciones = new Cancion[cantidadCanciones];
        for (int i = 0; i < cantidadCanciones; ++i) {
            canciones[i] = otro.canciones[i];
        }
    }

    return *this;
}

Disco::~Disco() {
    liberarCanciones();
}

int Disco::getId() const {
    return id;
}

const std::string& Disco::getTitulo() const {
    return titulo;
}

const std::string& Disco::getArtista() const {
    return artista;
}

const Cancion* Disco::getCanciones() const {
    return canciones;
}

int Disco::getCantidadCanciones() const {
    return cantidadCanciones;
}

void Disco::setId(int id) {
    this->id = id;
}

void Disco::setTitulo(const std::string& titulo) {
    this->titulo = titulo;
}

void Disco::setArtista(const std::string& artista) {
    this->artista = artista;
}


void Disco::setCanciones(const Cancion* nuevasCanciones, int cantidad) {
    // 1. Limpiar el arreglo actual antes de reasignar
    liberarCanciones();

    // 2. Validar argumentos antes de reservar memoria
    if (nuevasCanciones == nullptr || cantidad <= 0) {
        return;
    }

    // 3. Reservar arreglo nuevo y copiar cada Cancion (usa Cancion::operator=)
    canciones = new Cancion[cantidad];
    for (int i = 0; i < cantidad; ++i) {
        canciones[i] = nuevasCanciones[i];
    }
    cantidadCanciones = cantidad;
}

void Disco::setCantidadCanciones(int cantidadCanciones) {
    this->cantidadCanciones = cantidadCanciones;
}

void Disco::agregarCancion(const Cancion& nuevaCancion) {
    int nuevaCantidad = cantidadCanciones + 1;
    Cancion* nuevoArreglo = new Cancion[nuevaCantidad];

    for (int i = 0; i < cantidadCanciones; ++i) {
        nuevoArreglo[i] = canciones[i];
    }

    nuevoArreglo[cantidadCanciones] = nuevaCancion;

    delete[] canciones;
    canciones = nuevoArreglo;
    cantidadCanciones = nuevaCantidad;
}

const Cancion* Disco::buscarCancionPorId(int idCancion) const {
    const Cancion* canciones = this->canciones;
    int total = this->cantidadCanciones;
    if (canciones == nullptr || total <= 0) {
        return nullptr;
    }
    for (int i = 0; i < total; ++i) {
        if (canciones[i].getId() == idCancion) {
            return &canciones[i];
        }
    }
    return nullptr;
}
