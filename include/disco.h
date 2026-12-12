#ifndef DISCO_H
#define DISCO_H

#include "cancion.h"

class Disco {
    private:
        int id;
        char* titulo;
        char* artista;
        Cancion* canciones;
        int cantidadCanciones;

        void copiarCadena(char*& destino, const char* origen);
        void liberarCanciones();

    public:
        Disco();
        Disco(const Disco& otro);
        Disco& operator=(const Disco& otro);
        ~Disco();

        int getId() const;
        const char* getTitulo() const;
        const char* getArtista() const;
        const Cancion* getCanciones() const;
        int getCantidadCanciones() const;

        void setId(int id);
        void setTitulo(const char* titulo);
        void setArtista(const char* artista);
        void setCanciones(const Cancion* canciones, int cantidad);
        void setCantidadCanciones(int cantidadCanciones);
        void agregarCancion(const Cancion& cancion);

        const Cancion* buscarCancionPorId(int idCancion) const;
};



#endif