#include "cancion.h"
#include "coleccion.h"
#include "disco.h"
#include "repositorio.h"
#include "reproductor.h"

#include <termios.h>
#include <unistd.h>
#include <iostream>
#include <limits>
#include <string>

namespace {

void limpiarEntrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

char leerTeclaSinBloqueo() {
    struct termios viejo{};
    struct termios nuevo{};
    if (tcgetattr(STDIN_FILENO, &viejo) != 0) {
        return '\0';
    }

    nuevo = viejo;
    nuevo.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
    tcsetattr(STDIN_FILENO, TCSANOW, &nuevo);

    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    struct timeval tv{};
    tv.tv_sec = 0;
    tv.tv_usec = 50000;

    char tecla = '\0';
    if (select(STDIN_FILENO + 1, &set, nullptr, nullptr, &tv) > 0) {
        if (read(STDIN_FILENO, &tecla, 1) <= 0) {
            tecla = '\0';
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &viejo);
    return tecla;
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
                  << "  - ID de canción para reproducirla\n"
                  << "  - 'todo' para reproducir el disco\n"
                  << "  - 'p' pausar | 'r' reanudar | 's' parar\n"
                  << "  - 'q' volver a la colección\n> ";

        std::string entrada;
        if (!(std::cin >> entrada)) {
            limpiarEntrada();
            continue;
        }

        if (entrada == "q" || entrada == "Q") {
            reproductor.detener();
            return;
        }
        if (entrada == "s" || entrada == "S") {
            reproductor.detener();
            std::cout << "Reproducción detenida.\n";
            continue;
        }
        if (entrada == "p" || entrada == "P") {
            reproductor.pausar();
            std::cout << "En pausa.\n";
            continue;
        }
        if (entrada == "r" || entrada == "R") {
            reproductor.reanudar();
            std::cout << "Reanudando.\n";
            continue;
        }
        if (entrada == "todo" || entrada == "TODO") {
            reproductor.reproducirDisco(&disco, 0);
            continue;
        }

        int idCancion = std::stoi(entrada);
        const Cancion* cancion = buscarCancionPorId(disco, idCancion);
        if (cancion == nullptr) {
            std::cout << "No se encontró ninguna canción con ID " << idCancion << ".\n";
            continue;
        }

        std::cout << "Controles: [p] Pausar/Reanudar | [s/q] Parar y volver al menú\n" << std::flush;

        std::cout << "Reproduciendo: "
                  << (cancion->getTitulo() ? cancion->getTitulo() : "Sin título") << "\n";
        if (!reproductor.reproducirCancion(cancion)) {
            continue;
        }

        while (reproductor.estaReproduciendo() || reproductor.estaEnPausa()) {
            char tecla = leerTeclaSinBloqueo();
            if (tecla == 's' || tecla == 'S' || tecla == 'q' || tecla == 'Q') {
                reproductor.detener();
                std::cout << "\nReproducción detenida.\n";
                break;
            }
            if (tecla == 'p' || tecla == 'P') {
                if (reproductor.estaEnPausa()) {
                    reproductor.reanudar();
                    std::cout << "\nReanudado.\n" << std::flush;
                } else {
                    reproductor.pausar();
                    std::cout << "\nPausado.\n" << std::flush;
                }
            }
        }
    }
}

void listarYSeleccionarDisco(const Coleccion& coleccion, Reproductor& reproductor) {
    while (true) {
        std::cout << "\n=== COLECCIÓN DE DISCOS ===\n";
        const Disco* discos = coleccion.getDiscos();
        int total = coleccion.getCantidadDiscos();

        if (discos == nullptr || total <= 0) {
            std::cout << "No hay discos cargados en la colección.\n";
            return;
        }

        for (int i = 0; i < total; ++i) {
            std::cout << "  ID " << discos[i].getId() << ": "
                      << (discos[i].getTitulo() ? discos[i].getTitulo() : "Sin título")
                      << " - "
                      << (discos[i].getArtista() ? discos[i].getArtista() : "Artista desconocido")
                      << "\n";
        }

        std::cout << "\nIntroduce el ID del disco o 'q' para volver al menú:\n> ";
        std::string entrada;
        if (!(std::cin >> entrada)) {
            limpiarEntrada();
            continue;
        }

        if (entrada == "q" || entrada == "Q") {
            return;
        }

        int idDisco = std::stoi(entrada);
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
                  << "1-Listar coleccion\n"
                  << "2-Salir\n> ";

        std::string opcion;
        if (!(std::cin >> opcion)) {
            limpiarEntrada();
            continue;
        }

        if (opcion == "2" || opcion == "q" || opcion == "Q") {
            break;
        }

        if (opcion == "1") {
            listarYSeleccionarDisco(coleccion, reproductor);
        } else {
            std::cout << "Opción no válida.\n";
        }
    }

    reproductor.apagar();
    return 0;
}