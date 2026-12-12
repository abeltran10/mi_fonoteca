#define MINIAUDIO_IMPLEMENTATION
#include "reproductor.h"

#include <cstring>
#include <iostream>

void Reproductor::copiarCadena(char*& destino, const char* origen) {
    delete[] destino;
    destino = nullptr;

    if (origen == nullptr) {
        return;
    }

    std::size_t len = std::strlen(origen);
    destino = new char[len + 1];
    std::memcpy(destino, origen, len + 1);
}

Reproductor::Reproductor()
    : motor(nullptr),
      sonidoActual(nullptr),
      inicializado(false),
      enPausa(false),
      rutaActual(nullptr) {
}

Reproductor::~Reproductor() {
    apagar();
}

void Reproductor::liberarSonidoActual() {
    if (sonidoActual != nullptr) {
        ma_sound_uninit(sonidoActual);
        delete sonidoActual;
        sonidoActual = nullptr;
    }
    enPausa = false;
    delete[] rutaActual;
    rutaActual = nullptr;
}

bool Reproductor::inicializar() {
    if (inicializado && motor != nullptr) {
        return true;
    }

    motor = new ma_engine;
    ma_result res = ma_engine_init(nullptr, motor);
    if (res != MA_SUCCESS) {
        std::cerr << "Error al inicializar el motor de audio (miniaudio).\n";
        delete motor;
        motor = nullptr;
        inicializado = false;
        return false;
    }

    inicializado = true;
    return true;
}

void Reproductor::apagar() {
    liberarSonidoActual();

    if (motor != nullptr) {
        ma_engine_uninit(motor);
        delete motor;
        motor = nullptr;
    }
    inicializado = false;
}

bool Reproductor::reproducirPistaDisco(const Cancion* cancion, int indiceActual, int totalCanciones) {
    if (cancion == nullptr || cancion->getRutaMp3() == nullptr || cancion->getRutaMp3()[0] == '\0') {
        std::cerr << "Error: canción o ruta MP3 no válida.\n";
        return false;
    }

    if (!inicializar()) {
        return false;
    }

    liberarSonidoActual();

    sonidoActual = new ma_sound;
    ma_result res = ma_sound_init_from_file(motor, cancion->getRutaMp3(), 0, nullptr, nullptr, sonidoActual);
    if (res != MA_SUCCESS) {
        std::cerr << "Error al cargar el archivo MP3: " << cancion->getRutaMp3() << "\n";
        delete sonidoActual;
        sonidoActual = nullptr;
        return false;
    }

    res = ma_sound_start(sonidoActual);
    if (res != MA_SUCCESS) {
        std::cerr << "Error al iniciar la reproducción.\n";
        liberarSonidoActual();
        return false;
    }

    copiarCadena(rutaActual, cancion->getRutaMp3());
    enPausa = false;

    std::cout << "Reproduciendo [" << (indiceActual + 1) << "/" << totalCanciones << "]: "
              << (cancion->getTitulo() ? cancion->getTitulo() : "Sin título")
              << "\n" << std::flush;

    return true;
}

bool Reproductor::reproducirCancion(const Cancion* cancion) {
    if (cancion == nullptr || cancion->getRutaMp3() == nullptr || cancion->getRutaMp3()[0] == '\0') {
        std::cerr << "Error: canción o ruta MP3 no válida.\n";
        return false;
    }

    if (!inicializar()) {
        return false;
    }

    liberarSonidoActual();

    sonidoActual = new ma_sound;
    ma_result res = ma_sound_init_from_file(motor, cancion->getRutaMp3(), 0, nullptr, nullptr, sonidoActual);
    if (res != MA_SUCCESS) {
        std::cerr << "Error al cargar el archivo MP3: " << cancion->getRutaMp3() << "\n";
        delete sonidoActual;
        sonidoActual = nullptr;
        return false;
    }

    res = ma_sound_start(sonidoActual);
    if (res != MA_SUCCESS) {
        std::cerr << "Error al iniciar la reproducción.\n";
        liberarSonidoActual();
        return false;
    }

    copiarCadena(rutaActual, cancion->getRutaMp3());
    enPausa = false;

    std::cout << "Reproduciendo: "
              << (cancion->getTitulo() ? cancion->getTitulo() : "Sin título")
              << "\n" << std::flush;

    return true;
}

bool Reproductor::reproducirDisco(const Disco* disco, int indiceInicio) {
    if (disco == nullptr || disco->getCanciones() == nullptr || disco->getCantidadCanciones() <= 0) {
        std::cerr << "Error: el disco no tiene canciones.\n";
        return false;
    }

    if (indiceInicio < 0 || indiceInicio >= disco->getCantidadCanciones()) {
        std::cerr << "Error: índice de canción fuera de rango.\n";
        return false;
    }

    if (!inicializar()) {
        return false;
    }

    const Cancion* pistas = disco->getCanciones();
    int total = disco->getCantidadCanciones();

    return reproducirPistaDisco(&pistas[indiceInicio], indiceInicio, total);
}

void Reproductor::pausar() {
    if (sonidoActual != nullptr && !enPausa && ma_sound_is_playing(sonidoActual)) {
        ma_sound_stop(sonidoActual);
        enPausa = true;
    }
}

void Reproductor::reanudar() {
    if (sonidoActual != nullptr && enPausa) {
        if (ma_sound_start(sonidoActual) == MA_SUCCESS) {
            enPausa = false;
        }
    }
}

void Reproductor::detener() {
    liberarSonidoActual();
}

bool Reproductor::estaReproduciendo() const {
    if (sonidoActual == nullptr || enPausa) {
        return false;
    }
    return ma_sound_is_playing(sonidoActual) == MA_TRUE;
}

bool Reproductor::estaEnPausa() const {
    return enPausa;
}

const char* Reproductor::getRutaActual() const {
    return rutaActual;
}