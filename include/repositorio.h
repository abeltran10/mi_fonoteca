#ifndef REPOSITORIO_H
#define REPOSITORIO_H

#include "coleccion.h"
#include <sqlite3.h>
#include <string>

class Repositorio {
private:
    std::string rutaDb;
    sqlite3* db;

    bool abrirConexion();
    void cerrarConexion();
    bool crearTablas();
    bool cargarCancionesDeDisco(int discoId, Disco& discoDestino);

public:
    explicit Repositorio(const std::string& rutaDb);
    Repositorio(const Repositorio& otro);
    Repositorio& operator=(const Repositorio& otro);
    ~Repositorio();

    const std::string& getRutaDb() const;
    void setRutaDb(const std::string& rutaDb);

    bool inicializar();
    bool cargarColeccion(Coleccion& coleccionDestino);
};

#endif