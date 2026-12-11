#include "coleccion.h"
#include "disco.h"
#include "cancion.h"
#include "repositorio.h"
#include "reproductor.h"

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

std::string leerLineaTrim(const std::string& prompt) {
    std::cout << prompt;
    std::string linea;
    if (!std::getline(std::cin, linea)) {
        return "q";
    }

    while (!linea.empty() && std::isspace(static_cast<unsigned char>(linea.front()))) {
        linea.erase(linea.begin());
    }
    while (!linea.empty() && std::isspace(static_cast<unsigned char>(linea.back()))) {
        linea.pop_back();
    }
    return linea;
}

bool esComandoVolver(const std::string& entrada) {
    return entrada == "q" || entrada == "Q";
}

bool parsearEnteroPositivo(const std::string& entrada, int& valor) {
    if (entrada.empty()) {
        return false;
    }
    for (char c : entrada) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    char* fin = nullptr;
    long num = std::strtol(entrada.c_str(), &fin, 10);
    if (fin == entrada.c_str() || *fin != '\0' || num <= 0) {
        return false;
    }
    valor = static_cast<int>(num);
    return true;
}

const Disco* buscarDiscoPorId(const Coleccion& coleccion, int idBuscado) {
    const Disco* discos = coleccion.getDiscos();
    int total = coleccion.getCantidadDiscos();
    if (discos == nullptr || total <= 0) {
        return nullptr;
    }
    for (int i = 0; i < total; ++i) {
        if (discos[i].getId() == idBuscado) {
            return &discos[i];
        }
    }
    return nullptr;
}

const Cancion* buscarCancionPorId(const Disco& disco, int idBuscado) {
    const Cancion* canciones = disco.getCanciones();
    int total = disco.getCantidadCanciones();
    if (canciones == nullptr || total <= 0) {
        return nullptr;
    }
    for (int i = 0; i < total; ++i) {
        if (canciones[i].getId() == idBuscado) {
            return &canciones[i];
        }
    }
    return nullptr;
}

void mostrarCancionesDisco(const Disco& disco) {
    std::cout << "\n--- Disco [" << disco.getId() << "]: "
              << (disco.getTitulo() ? disco.getTitulo() : "Sin título")
              << " - "
              << (disco.getArtista() ? disco.getArtista() : "Artista desconocido")
              << " ---\n";

    const Cancion* canciones = disco.getCanciones();
    int total = disco.getCantidadCanciones();

    if (canciones == nullptr || total <= 0) {
        std::cout << "Este disco no tiene canciones.\n";
        return;
    }

    for (int i = 0; i < total; ++i) {
        std::cout << "  ID " << canciones[i].getId() << ": "
                  << (canciones[i].getTitulo() ? canciones[i].getTitulo() : "Sin título")
                  << "\n";
    }
}

void menuDisco(const Disco& disco, Reproductor& reproductor) {
    while (true) {
        mostrarCancionesDisco(disco);
        std::cout << "\nOpciones:\n"
                  << "  - Escribe el ID de una canción para reproducirla\n"
                  << "  - Escribe 'todo' (o 't') para reproducir el disco completo\n"
                  << "  - Escribe 'q' para volver a la colección\n";

        std::string opcion = leerLineaTrim("> ");
        if (esComandoVolver(opcion)) {
            reproductor.detener();
            return;
        }

        if (opcion == "todo" || opcion == "TODO" || opcion == "t" || opcion == "T") {
            if (disco.getCantidadCanciones() <= 0) {
                std::cout << "No hay canciones para reproducir en este disco.\n";
                continue;
            }
            std::cout << "Reproduciendo disco completo...\n";
            reproductor.reproducirDisco(&disco, 0);
            continue;
        }

        int idCancion = 0;
        if (!parsearEnteroPositivo(opcion, idCancion)) {
            std::cout << "Entrada no válida. Introduce un ID numérico, 'todo' o 'q'.\n";
            continue;
        }

        const Cancion* cancion = buscarCancionPorId(disco, idCancion);
        if (cancion == nullptr) {
            std::cout << "No se encontró ninguna canción con ID " << idCancion << " en este disco.\n";
            continue;
        }

        std::cout << "Reproduciendo: "
                  << (cancion->getTitulo() ? cancion->getTitulo() : "Sin título") << "\n";
        reproductor.reproducirCancion(cancion);
    }
}

void listarYSeleccionarDisco(const Coleccion& coleccion, Reproductor& reproductor) {
    while (true) {
        std::cout << "\n=== COLECCIÓN DE DISCOS ===\n";
        const Disco* discos = coleccion.getDiscos();
        int total = coleccion.getCantidadDiscos();

        if (discos == nullptr || total <= 0) {
            std::cout << "No hay discos cargados en la colección.\n";
            leerLineaTrim("Pulsa 'q' para volver al menú principal: ");
            return;
        }

        for (int i = 0; i < total; ++i) {
            std::cout << "  ID " << discos[i].getId() << ": "
                      << (discos[i].getTitulo() ? discos[i].getTitulo() : "Sin título")
                      << " - "
                      << (discos[i].getArtista() ? discos[i].getArtista() : "Artista desconocido")
                      << "\n";
        }

        std::cout << "\nIntroduce el ID del disco o 'q' para volver al menú:\n";
        std::string entrada = leerLineaTrim("> ");

        if (esComandoVolver(entrada)) {
            return;
        }

        int idDisco = 0;
        if (!parsearEnteroPositivo(entrada, idDisco)) {
            std::cout << "ID no válido. Introduce un número de ID o 'q'.\n";
            continue;
        }

        const Disco* disco = buscarDiscoPorId(coleccion, idDisco);
        if (disco == nullptr) {
            std::cout << "No existe un disco con ID " << idDisco << ".\n";
            continue;
        }

        menuDisco(*disco, reproductor);
    }
}

} // namespace

int main() {
    const char* rutaDb = "/home/abeltran/.mi_fonoteca/fonoteca.db";
    Repositorio repo(rutaDb);
    Coleccion coleccion;

    if (!repo.cargarColeccion(coleccion)) {
        std::cerr << "Error: no se pudo cargar la base de datos '" << rutaDb << "'.\n";
        return 1;
    }

    Reproductor reproductor;
    reproductor.inicializar();

    while (true) {
        std::cout << "\n==============================\n"
                  << "        FONOTECA C++\n"
                  << "==============================\n"
                  << "1 - Listar colección\n"
                  << "2 - Salir\n"
                  << "(También puedes usar 'q' para salir)\n";

        std::string opcion = leerLineaTrim("> ");

        if (opcion == "2" || esComandoVolver(opcion)) {
            break;
        }

        if (opcion == "1") {
            listarYSeleccionarDisco(coleccion, reproductor);
        } else {
            std::cout << "Opción no válida. Selecciona 1, 2 o 'q'.\n";
        }
    }

    reproductor.apagar();
    std::cout << "Hasta pronto.\n";
    return 0;
}