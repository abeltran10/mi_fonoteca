#ifndef REPRODUCTOR_H
#define REPRODUCTOR_H

#include "cancion.h"
#include "disco.h"
#include "miniaudio.h"

class Reproductor {
private:
    ma_engine* motor;
    ma_sound* sonidoActual;
    bool inicializado;
    bool enPausa;
    char* rutaActual;

    void copiarCadena(char*& destino, const char* origen);
    void liberarSonidoActual();
    bool reproducirPistaDisco(const Cancion* cancion, int indiceActual, int totalCanciones);

public:
    Reproductor();
    Reproductor(const Reproductor&) = delete;
    Reproductor& operator=(const Reproductor&) = delete;
    ~Reproductor();

    bool inicializar();
    void apagar();

    bool reproducirCancion(const Cancion* cancion);
    bool reproducirDisco(const Disco* disco, int indiceInicio = 0);
    void pausar();
    void reanudar();
    void detener();

    bool estaReproduciendo() const;
    bool estaEnPausa() const;
    const char* getRutaActual() const;
};

#endif