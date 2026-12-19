#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include "cancion.h"

class Playlist {
    private:
        int id;
        std::string titulo;
        Cancion* canciones;
        int cantidadCanciones;

        void liberarCanciones();

    public:
        Playlist();
        Playlist(const Playlist& otro);
        Playlist& operator=(const Playlist& otro);
        ~Playlist();

        int getId() const;
        const std::string& getTitulo() const;
        const Cancion* getCanciones() const;
        int getCantidadCanciones() const;

        void setId(int id);
        void setTitulo(const std::string& titulo);
        void setCanciones(const Cancion* canciones, int cantidad);
        void setCantidadCanciones(int cantidadCanciones);
        void agregarCancion(const Cancion& cancion);
};

#endif