#ifndef DISCO_H
#define DISCO_H

#include <string>
#include "cancion.h"

class Disco {
    private:
        int id;
        std::string titulo;
        std::string artista;
        Cancion* canciones;
        int cantidadCanciones;

        void liberarCanciones();

    public:
        Disco();
        Disco(const Disco& otro);
        Disco& operator=(const Disco& otro);
        ~Disco();

        int getId() const;
        const std::string& getTitulo() const;
        const std::string& getArtista() const;
        const Cancion* getCanciones() const;
        int getCantidadCanciones() const;

        void setId(int id);
        void setTitulo(const std::string& titulo);
        void setArtista(const std::string& artista);
        void setCanciones(const Cancion* canciones, int cantidad);
        void setCantidadCanciones(int cantidadCanciones);
        void agregarCancion(const Cancion& cancion);

        const Cancion* buscarCancionPorId(int idCancion) const;
};



#endif