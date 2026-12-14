#include "repositorio.h"
#include <iostream>

Repositorio::Repositorio(const std::string& rutaDb)
    : rutaDb(rutaDb), db(nullptr) {
}

Repositorio::Repositorio(const Repositorio& otro)
    : rutaDb(otro.rutaDb), db(nullptr) {
}

Repositorio& Repositorio::operator=(const Repositorio& otro) {
    if (this == &otro) {
        return *this;
    }

    cerrarConexion();
    rutaDb = otro.rutaDb;
    return *this;
}

Repositorio::~Repositorio() {
    cerrarConexion();
}

const std::string& Repositorio::getRutaDb() const {
    return rutaDb;
}

void Repositorio::setRutaDb(const std::string& rutaDb) {
    cerrarConexion();
    this->rutaDb = rutaDb;
}

bool Repositorio::abrirConexion() {
    if (db != nullptr) {
        return true;
    }

    if (rutaDb.empty()) {
        std::cerr << "Error: ruta de base de datos no válida.\n";
        return false;
    }

    int rc = sqlite3_open(rutaDb.c_str(), &db);
    if (rc != SQLITE_OK) {
        std::cerr << "Error al abrir SQLite: "
                  << (db ? sqlite3_errmsg(db) : "sin memoria") << "\n";
        cerrarConexion();
        return false;
    }

    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    return true;
}

void Repositorio::cerrarConexion() {
    if (db != nullptr) {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool Repositorio::crearTablas() {
    if (!abrirConexion()) {
        return false;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS discos ("
        "    id INTEGER PRIMARY KEY,"
        "    titulo TEXT NOT NULL,"
        "    artista TEXT NOT NULL"
        ");"
        "CREATE TABLE IF NOT EXISTS canciones ("
        "    id INTEGER PRIMARY KEY,"
        "    disco INTEGER NOT NULL,"
        "    titulo TEXT NOT NULL,"
        "    ruta_mp3 TEXT NOT NULL,"
        "    FOREIGN KEY (disco) REFERENCES discos(id) ON DELETE CASCADE"
        ");";

    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "Error al crear tablas: "
                  << (errMsg ? errMsg : "error desconocido") << "\n";
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

bool Repositorio::cargarCancionesDeDisco(int discoId, Disco& discoDestino) {
    const char* sqlCanciones =
        "SELECT id, titulo, ruta_mp3 FROM canciones WHERE disco = ? ORDER BY id ASC;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sqlCanciones, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Error preparando consulta de canciones: " << sqlite3_errmsg(db) << "\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, discoId);

    int rc = 0;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int idCancion = sqlite3_column_int(stmt, 0);
        const unsigned char* rawTitulo = sqlite3_column_text(stmt, 1);
        const unsigned char* rawRuta = sqlite3_column_text(stmt, 2);

        std::string tituloCancion = rawTitulo ? reinterpret_cast<const char*>(rawTitulo) : "";
        std::string rutaCancion = rawRuta ? reinterpret_cast<const char*>(rawRuta) : "";

        Cancion cancion;
        cancion.setId(idCancion);
        cancion.setTitulo(tituloCancion);
        cancion.setRutaMp3(rutaCancion);

        discoDestino.agregarCancion(cancion);
    }

    bool ok = (rc == SQLITE_DONE);
    if (!ok) {
        std::cerr << "Error leyendo canciones: " << sqlite3_errmsg(db) << "\n";
    }

    sqlite3_finalize(stmt);
    return ok;
}

bool Repositorio::cargarColeccion(Coleccion& coleccionDestino) {
    if (!inicializar()) {
        return false;
    }

    coleccionDestino.setDiscos(nullptr, 0);

    const char* sqlDiscos =
        "SELECT id, titulo, artista FROM discos ORDER BY id ASC;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sqlDiscos, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Error preparando consulta de discos: " << sqlite3_errmsg(db) << "\n";
        return false;
    }

    int rc = 0;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        int idDisco = sqlite3_column_int(stmt, 0);
        const unsigned char* rawTitulo = sqlite3_column_text(stmt, 1);
        const unsigned char* rawArtista = sqlite3_column_text(stmt, 2);

        std::string tituloDisco = rawTitulo ? reinterpret_cast<const char*>(rawTitulo) : "";
        std::string artistaDisco = rawArtista ? reinterpret_cast<const char*>(rawArtista) : "";

        Disco disco;
        disco.setId(idDisco);
        disco.setTitulo(tituloDisco);
        disco.setArtista(artistaDisco);

        if (!cargarCancionesDeDisco(idDisco, disco)) {
            sqlite3_finalize(stmt);
            return false;
        }

        coleccionDestino.agregarDisco(disco);
    }

    bool ok = (rc == SQLITE_DONE);
    if (!ok) {
        std::cerr << "Error leyendo discos: " << sqlite3_errmsg(db) << "\n";
    }

    sqlite3_finalize(stmt);
    return ok;
}

bool Repositorio::inicializar() {
    return abrirConexion() && crearTablas();
}