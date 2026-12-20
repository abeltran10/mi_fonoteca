#include "cancion.h"
#include "coleccion.h"
#include "disco.h"
#include "playlist.h"
#include "repositorio.h"
#include "reproductor.h"

#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

namespace {

enum class ResultadoEspera {
    Terminado,
    Siguiente,
    Detenido
};

enum class ResultadoEntrada {
    Valor,
    Salir,
    Invalida
};

char leerTeclaSinBloqueo() {
    struct termios viejo{};
    if (tcgetattr(STDIN_FILENO, &viejo) != 0) {
        return '\0';
    }

    struct termios nuevo = viejo;
    nuevo.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
    tcsetattr(STDIN_FILENO, TCSANOW, &nuevo);

    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    struct timeval tv{};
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

void limpiarEntrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string resolverRutaBaseDatos() {
    const char* homeEnv = std::getenv("HOME");
    if (homeEnv != nullptr && homeEnv[0] != '\0') {
        return std::string(homeEnv) + "/.mi_fonoteca/fonoteca.db";
    }
    return "fonoteca.db";
}

ResultadoEntrada leerIdOSalir(const std::string& prompt, int& outId) {
    std::cout << prompt;
    std::string entrada;
    if (!(std::cin >> entrada)) {
        limpiarEntrada();
        return ResultadoEntrada::Invalida;
    }
    if (entrada == "q" || entrada == "Q") {
        return ResultadoEntrada::Salir;
    }
    try {
        std::size_t pos = 0;
        int valor = std::stoi(entrada, &pos);
        if (pos != entrada.size()) {
            return ResultadoEntrada::Invalida;
        }
        outId = valor;
        return ResultadoEntrada::Valor;
    } catch (...) {
        return ResultadoEntrada::Invalida;
    }
}

void mostrarListaDiscos(const Coleccion& coleccion) {
    std::cout << "\n=== COLECCIÓN DE DISCOS ===\n";
    const Disco* discos = coleccion.getDiscos();
    int total = coleccion.getCantidadDiscos();

    if (discos == nullptr || total <= 0) {
        std::cout << "No hay discos cargados en la colección.\n";
        return;
    }

    for (int i = 0; i < total; ++i) {
        const std::string& titulo = discos[i].getTitulo();
        const std::string& artista = discos[i].getArtista();
        std::cout << "  ID " << discos[i].getId() << ": "
                  << (titulo.empty() ? "Sin título" : titulo) << " - "
                  << (artista.empty() ? "Artista desconocido" : artista) << "\n";
    }
}

void mostrarCancionesDisco(const Disco& disco) {
    const std::string& titulo = disco.getTitulo();
    const std::string& artista = disco.getArtista();

    std::cout << "\n--- Disco [" << disco.getId() << "]: "
              << (titulo.empty() ? "Sin título" : titulo) << " - "
              << (artista.empty() ? "Artista desconocido" : artista) << " ---\n";

    const Cancion* canciones = disco.getCanciones();
    int total = disco.getCantidadCanciones();
    if (canciones == nullptr || total <= 0) {
        std::cout << "Este disco no tiene canciones.\n";
        return;
    }

    for (int i = 0; i < total; ++i) {
        const std::string& tituloCancion = canciones[i].getTitulo();
        std::cout << "  ID " << canciones[i].getId() << ": "
                  << (tituloCancion.empty() ? "Sin título" : tituloCancion) << "\n";
    }
}

ResultadoEspera esperarMientrasSuena(Reproductor& reproductor, bool permitirSiguiente) {
    while (reproductor.estaReproduciendo() || reproductor.estaEnPausa()) {
        char tecla = leerTeclaSinBloqueo();
        if (tecla == 's' || tecla == 'S' || tecla == 'q' || tecla == 'Q') {
            reproductor.detener();
            std::cout << "Reproducción detenida.\n";
            return ResultadoEspera::Detenido;
        }
        if (permitirSiguiente && (tecla == 'n' || tecla == 'N')) {
            reproductor.detener();
            return ResultadoEspera::Siguiente;
        }
        if (tecla == 'p' || tecla == 'P') {
            if (reproductor.estaEnPausa()) {
                reproductor.reanudar();
                std::cout << "Reanudado.\n" << std::flush;
            } else {
                reproductor.pausar();
                std::cout << "Pausado.\n" << std::flush;
            }
        }
    }
    return ResultadoEspera::Terminado;
}

void reproducirCancionConControles(const Cancion& cancion, Reproductor& reproductor) {
    std::cout << "Controles: [p] Pausar/Reanudar | [s/q] Parar\n" << std::flush;
    if (reproductor.reproducirCancion(cancion)) {
        esperarMientrasSuena(reproductor, false);
    }
}

template <typename ReproducirFn>
void reproducirSecuencia(int total, ReproducirFn&& reproducirIndice) {
    if (total <= 0) {
        return;
    }
    std::cout << "Controles: [p] Pausar/Reanudar | [n] Siguiente | [s/q] Parar\n" << std::flush;
    for (int i = 0; i < total; ++i) {
        if (!reproducirIndice(i)) {
            continue;
        }
        if (esperarMientrasSuena(reproducirIndice, true), false) {
        }
    }
}

void reproducirDiscoCompleto(const Disco& disco, Reproductor& reproductor) {
    int total = disco.getCantidadCanciones();
    if (disco.getCanciones() == nullptr || total <= 0) {
        return;
    }
    std::cout << "Controles: [p] Pausar/Reanudar | [n] Siguiente | [s/q] Parar\n" << std::flush;
    for (int i = 0; i < total; ++i) {
        if (!reproductor.reproducirDisco(disco, i)) {
            continue;
        }
        if (esperarMientrasSuena(reproductor, true) == ResultadoEspera::Detenido) {
            break;
        }
    }
}

void menuDisco(const Disco& disco, Reproductor& reproductor) {
    while (true) {
        mostrarCancionesDisco(disco);
        std::cout << "\nOpciones:\n"
                  << "  - ID de canción para reproducirla\n"
                  << "  - 'todo' o 't' para reproducir el disco\n"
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
        if (entrada == "todo" || entrada == "TODO" || entrada == "t" || entrada == "T") {
            reproducirDiscoCompleto(disco, reproductor);
            continue;
        }

        try {
            std::size_t pos = 0;
            int idCancion = std::stoi(entrada, &pos);
            if (pos != entrada.size()) {
                std::cout << "Entrada no válida.\n";
                continue;
            }
            const Cancion* cancion = disco.buscarCancionPorId(idCancion);
            if (cancion == nullptr) {
                std::cout << "No se encontró ninguna canción con ID " << idCancion << ".\n";
                continue;
            }
            reproducirCancionConControles(*cancion, reproductor);
        } catch (...) {
            std::cout << "Entrada no válida.\n";
        }
    }
}

void listarYSeleccionarDisco(const Coleccion& coleccion, Reproductor& reproductor) {
    while (true) {
        mostrarListaDiscos(coleccion);
        if (coleccion.getDiscos() == nullptr || coleccion.getCantidadDiscos() <= 0) {
            return;
        }

        int idDisco = 0;
        ResultadoEntrada res = leerIdOSalir("\nIntroduce el ID del disco o 'q' para volver al menú:\n> ", idDisco);
        if (res == ResultadoEntrada::Salir) {
            return;
        }
        if (res == ResultadoEntrada::Invalida) {
            std::cout << "Entrada no válida.\n";
            continue;
        }

        const Disco* disco = coleccion.buscarDiscoPorId(idDisco);
        if (disco == nullptr) {
            std::cout << "No existe un disco con ID " << idDisco << ".\n";
            continue;
        }
        menuDisco(*disco, reproductor);
    }
}

void menuPlaylistCanciones(Playlist& playlist, const Disco& disco) {
    while (true) {
        mostrarCancionesDisco(disco);
        int idCancion = 0;
        ResultadoEntrada res = leerIdOSalir(
            "\nOpciones:\n  - ID de canción para añadirla\n  - 'q' volver a atrás\n> ",
            idCancion);
        if (res == ResultadoEntrada::Salir) {
            return;
        }
        if (res == ResultadoEntrada::Invalida) {
            std::cout << "Entrada no válida.\n";
            continue;
        }

        const Cancion* cancion = disco.buscarCancionPorId(idCancion);
        if (cancion == nullptr) {
            std::cout << "No se encontró ninguna canción con ID " << idCancion << ".\n";
            continue;
        }
        playlist.agregarCancion(*cancion);
    }
}

void listarYReproducirPlaylist(const Playlist& playlist, Reproductor& reproductor) {
    const Cancion* canciones = playlist.getCanciones();
    int total = playlist.getCantidadCanciones();
    const std::string& titulo = playlist.getTitulo();

    std::cout << "\n--- Playlist [" << playlist.getId() << "]: "
              << (titulo.empty() ? "Sin título" : titulo) << " ---\n";

    if (canciones == nullptr || total <= 0) {
        std::cout << "Esta playlist no tiene canciones.\n";
        return;
    }

    for (int i = 0; i < total; ++i) {
        std::cout << "ID [" << canciones[i].getId() << "]: "
                  << (canciones[i].getTitulo().empty() ? "Sin título" : canciones[i].getTitulo()) << "\n";
    }

    std::cout << "Controles: [p] Pausar/Reanudar | [n] Siguiente | [s/q] Parar\n" << std::flush;
    for (int i = 0; i < total; ++i) {
        if (!reproductor.reproducirPlaylist(playlist, i)) {
            continue;
        }
        if (esperarMientrasSuena(reproductor, true) == ResultadoEspera::Detenido) {
            break;
        }
    }
}

void crearPlayList(Playlist& playlist, const Coleccion& coleccion) {
    std::cout << "\nIntroduce nombre para la playlist o 'q' para volver al menú:\n> ";
    std::string nombre;
    if (!(std::cin >> nombre)) {
        limpiarEntrada();
        return;
    }
    if (nombre == "q" || nombre == "Q") {
        return;
    }

    playlist.setTitulo(nombre);
    limpiarEntrada();

    while (true) {
        mostrarListaDiscos(coleccion);
        if (coleccion.getDiscos() == nullptr || coleccion.getCantidadDiscos() <= 0) {
            return;
        }

        int idDisco = 0;
        ResultadoEntrada res = leerIdOSalir("\nIntroduce el ID del disco o 'q' para volver al menú:\n> ", idDisco);
        if (res == ResultadoEntrada::Salir) {
            return;
        }
        if (res == ResultadoEntrada::Invalida) {
            std::cout << "Entrada no válida.\n";
            continue;
        }

        const Disco* disco = coleccion.buscarDiscoPorId(idDisco);
        if (disco == nullptr) {
            std::cout << "No existe un disco con ID " << idDisco << ".\n";
            continue;
        }
        menuPlaylistCanciones(playlist, *disco);
    }
}

void menuPlaylist(Playlist& playlist, const Coleccion& coleccion, Reproductor& reproductor) {
    while (true) {
        std::cout << "\n=== PLAYLISTS ===\n"
                  << "1-Reproducir playlist\n"
                  << "2-Crear playlist\n"
                  << "q-Volver atrás\n> ";

        std::string entrada;
        if (!(std::cin >> entrada)) {
            limpiarEntrada();
            continue;
        }
        if (entrada == "1") {
            listarYReproducirPlaylist(playlist, reproductor);
        } else if (entrada == "2") {
            crearPlayList(playlist, coleccion);
        } else if (entrada == "q" || entrada == "Q") {
            return;
        }
    }
}

} // namespace

int main() {
    std::string rutaDb = resolverRutaBaseDatos();
    Repositorio repo(rutaDb);

    Coleccion coleccion;
    Playlist playlist;

    if (!repo.cargarColeccion(coleccion)) {
        std::cerr << "Error: no se pudo cargar la base de datos '" << rutaDb << "'.\n";
        return 1;
    }

    Reproductor reproductor;
    if (!reproductor.inicializar()) {
        return 1;
    }

    while (true) {
        std::cout << "\n==============================\n"
                  << "        FONOTECA C++\n"
                  << "==============================\n"
                  << "1-Listar coleccion\n"
                  << "2-Menú playlist\n"
                  << "q-Salir\n> ";

        std::string opcion;
        if (!(std::cin >> opcion)) {
            limpiarEntrada();
            continue;
        }

        if (opcion == "q" || opcion == "Q") {
            break;
        }
        if (opcion == "1") {
            listarYSeleccionarDisco(coleccion, reproductor);
        } else if (opcion == "2") {
            menuPlaylist(playlist, coleccion, reproductor);
        } else {
            std::cout << "Opción no válida.\n";
        }
    }

    reproductor.apagar();
    return 0;
}