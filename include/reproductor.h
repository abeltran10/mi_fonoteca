#ifndef REPRODUCTOR_H
#define REPRODUCTOR_H

#include "cancion.h"
#include "disco.h"
#include "playlist.h"
#include "miniaudio.h"
#include <string>

class Reproductor {
private:
    ma_engine* motor;
    ma_sound* sonidoActual;
    bool inicializado;
    bool enPausa;
    std::string rutaActual;

    void liberarSonidoActual();

public:
    Reproductor();
    ~Reproductor();

    Reproductor(const Reproductor&) = delete;
    Reproductor& operator=(const Reproductor&) = delete;

    bool inicializar();
    void apagar();

    bool reproducirPistaDisco(const Cancion& cancion, int indiceActual, int totalCanciones);
    bool reproducirCancion(const Cancion& cancion);
    bool reproducirDisco(const Disco& disco, int indiceInicio = 0);
    bool reproducirPlaylist(const Playlist& playlist, int indiceInicio = 0);

    void pausar();
    void reanudar();
    void detener();

    bool estaReproduciendo() const;
    bool estaEnPausa() const;
    const std::string& getRutaActual() const;
};

#endif