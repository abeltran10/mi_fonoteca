#include "disco.h"
#include <cstring>

void Disco::copiarCadena(char*& destino, const char* origen) {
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

void Disco::liberarCanciones() {
    delete[] canciones;
    canciones = nullptr;
    cantidadCanciones = 0;
}

Disco::Disco() : id(0), titulo(nullptr), artista(nullptr), canciones(nullptr), cantidadCanciones(0) {}

Disco::Disco(const Disco& otro) : id(otro.id), titulo(nullptr), artista(nullptr), canciones(nullptr), cantidadCanciones(0) {
    copiarCadena(titulo, otro.titulo);
    copiarCadena(artista, otro.artista);
    setCanciones(otro.getCanciones(), otro.cantidadCanciones);
}

Disco& Disco::operator=(const Disco& otro) {
    if (this == &otro) {
        return *this;
    }

    id = otro.id;
    copiarCadena(titulo, otro.titulo);
    copiarCadena(artista, otro.artista);
    setCanciones(otro.getCanciones(), otro.cantidadCanciones);

    return *this;
}

Disco::~Disco() {
    id = 0;
    delete[] titulo;
    titulo = nullptr;
    delete[] artista;
    artista = nullptr;
    liberarCanciones();
}

int Disco::getId() const {
    return id;
}

const char* Disco::getTitulo() const {
    return titulo;
}

const char* Disco::getArtista() const {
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

void Disco::setTitulo(const char* titulo) {
    copiarCadena(this->titulo, titulo);
}

void Disco::setArtista(const char* artista) {
    copiarCadena(this->artista, artista);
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
