#ifndef REPOSITORIO_H
#define REPOSITORIO_H

#include "coleccion.h"
#include <sqlite3.h>

class Repositorio {
private:
    char* rutaDb;
    sqlite3* db;

    void copiarCadena(char*& destino, const char* origen);
    bool abrirConexion();
    void cerrarConexion();
    bool crearTablas();
    bool cargarCancionesDeDisco(int discoId, Disco& discoDestino);

public:
    explicit Repositorio(const char* rutaDb);
    Repositorio(const Repositorio& otro);
    Repositorio& operator=(const Repositorio& otro);
    ~Repositorio();

    const char* getRutaDb() const;
    void setRutaDb(const char* rutaDb);

    bool inicializar();
    bool cargarColeccion(Coleccion& coleccionDestino);
};

#endif