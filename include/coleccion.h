#ifndef COLECCION_H
#define COLECCION_H

#include "disco.h"

class Coleccion {
    private:
        Disco* discos;
        int cantidadDiscos;

        void liberarDiscos();
    
    public:
        Coleccion();
        Coleccion(const Coleccion& coleccion);
        Coleccion& operator=(const Coleccion& coleccion);
        ~Coleccion();

        const Disco* getDiscos() const;
        int getCantidadDiscos() const;

        void setDiscos(const Disco* discos, int cantidad);
        void setCantidadDiscos(int cantidadDiscos);
        void agregarDisco(const Disco& disco);

        const Disco* buscarDiscoPorId(int idDisco) const;
};

#endif