#include "playlist.h"

void Playlist::liberarCanciones() {
    delete[] canciones;
    canciones = nullptr;
    cantidadCanciones = 0;
}

Playlist::Playlist() : id(0) {
    canciones = nullptr;
    cantidadCanciones = 0;
}

Playlist::Playlist(const Playlist& otro)
    : id(otro.id),
      titulo(otro.titulo),
      canciones(nullptr),
      cantidadCanciones(otro.cantidadCanciones) {
    
        setCanciones(otro.getCanciones(), otro.getCantidadCanciones());    
}

Playlist& Playlist::operator=(const Playlist& otro) {
    if (this == &otro) {
        return *this;
    }

    id = otro.id;
    titulo = otro.titulo;
    
    setCanciones(otro.getCanciones(), otro.getCantidadCanciones());

    return *this;
}

Playlist::~Playlist() {
    liberarCanciones();
}

int Playlist::getId() const {
    return id;
}

const std::string& Playlist::getTitulo() const {
    return titulo;
}

const Cancion* Playlist::getCanciones() const {
    return canciones;
}

int Playlist::getCantidadCanciones() const {
    return cantidadCanciones;
}

void Playlist::setId(int id) {
    this->id = id;
}

void Playlist::setTitulo(const std::string& titulo) {
    this->titulo = titulo;
}


void Playlist::setCanciones(const Cancion* nuevasCanciones, int cantidad) {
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

void Playlist::setCantidadCanciones(int cantidadCanciones) {
    this->cantidadCanciones = cantidadCanciones;
}

void Playlist::agregarCancion(const Cancion& nuevaCancion) {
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
