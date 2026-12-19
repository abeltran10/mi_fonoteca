#include "cancion.h"
#include "coleccion.h"
#include "disco.h"
#include "repositorio.h"
#include "reproductor.h"
#include "playlist.h"

#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

namespace {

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

void mostrarCancionesDisco(const Disco& disco) {
    const std::string& tituloDisco = disco.getTitulo();
    const std::string& artistaDisco = disco.getArtista();

    std::cout << "\n--- Disco [" << disco.getId() << "]: "
              << (tituloDisco.empty() ? "Sin título" : tituloDisco)
              << " - "
              << (artistaDisco.empty() ? "Artista desconocido" : artistaDisco)
              << " ---\n";

    const Cancion* canciones = disco.getCanciones();
    int total = disco.getCantidadCanciones();

    if (canciones == nullptr || total <= 0) {
        std::cout << "Este disco no tiene canciones.\n";
        return;
    }

    for (int i = 0; i < total; ++i) {
        const std::string& tituloCancion = canciones[i].getTitulo();
        std::cout << "  ID " << canciones[i].getId() << ": "
                  << (tituloCancion.empty() ? "Sin título" : tituloCancion)
                  << "\n";
    }
}

// Devuelve: 0 = terminó normal, 1 = siguiente ('n'), -1 = parar ('s' o 'q')
int esperarMientrasSuenaDisco(Reproductor& reproductor) {
    while (reproductor.estaReproduciendo() || reproductor.estaEnPausa()) {
        char tecla = leerTeclaSinBloqueo();
        if (tecla == 's' || tecla == 'S' || tecla == 'q' || tecla == 'Q') {
            reproductor.detener();
            std::cout << "Reproducción detenida.\n";
            return -1;
        }
        if (tecla == 'n' || tecla == 'N') {
            reproductor.detener();
            return 1;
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
    return 0;
}

// Devuelve: 0 = terminó normal, -1 = parar ('s' o 'q')
int esperarMientrasSuenaCancion(Reproductor& reproductor) {
    while (reproductor.estaReproduciendo() || reproductor.estaEnPausa()) {
        char tecla = leerTeclaSinBloqueo();
        if (tecla == 's' || tecla == 'S' || tecla == 'q' || tecla == 'Q') {
            reproductor.detener();
            std::cout << "Reproducción detenida.\n";
            return -1;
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
    return 0;
}

void controlarReproduccionCancion(const Cancion& cancion, Reproductor& reproductor) {
    std::cout << "Controles: [p] Pausar/Reanudar | [s/q] Parar\n" << std::flush;

    if (!reproductor.reproducirCancion(cancion)) {
        return;
    }

    esperarMientrasSuenaCancion(reproductor);
}

void controlarReproduccionDisco(const Disco& disco, Reproductor& reproductor, int indiceInicio = 0) {
    const Cancion* pistas = disco.getCanciones();
    int total = disco.getCantidadCanciones();

    if (pistas == nullptr || total <= 0 || indiceInicio < 0 || indiceInicio >= total) {
        return;
    }

    std::cout << "Controles: [p] Pausar/Reanudar | [n] Siguiente | [s/q] Parar\n" << std::flush;

    for (int i = indiceInicio; i < total; ++i) {
        if (!reproductor.reproducirDisco(disco, i)) {
            continue;
        }

        int estado = esperarMientrasSuenaDisco(reproductor);
        if (estado == -1) {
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
        } else if (entrada == "todo" || entrada == "TODO" || entrada == "t" || entrada == "T") {
            controlarReproduccionDisco(disco, reproductor, 0);
            continue;
        }

        int idCancion = std::stoi(entrada);
        const Cancion* cancion = disco.buscarCancionPorId(idCancion);
        if (cancion == nullptr) {
            std::cout << "No se encontró ninguna canción con ID " << idCancion << ".\n";
            continue;
        }

        controlarReproduccionCancion(*cancion, reproductor);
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
            const std::string& tituloDisco = discos[i].getTitulo();
            const std::string& artistaDisco = discos[i].getArtista();
            std::cout << "  ID " << discos[i].getId() << ": "
                      << (tituloDisco.empty() ? "Sin título" : tituloDisco)
                      << " - "
                      << (artistaDisco.empty() ? "Artista desconocido" : artistaDisco)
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
        const Disco* disco = coleccion.buscarDiscoPorId(idDisco);
        if (disco == nullptr) {
            std::cout << "No existe un disco con ID " << idDisco << ".\n";
            continue;
        }

        menuDisco(*disco, reproductor);
    }
}

int esperarMientrasSuenaPlaylist(Reproductor& reproductor) {
    while (reproductor.estaReproduciendo() || reproductor.estaEnPausa()) {
        char tecla = leerTeclaSinBloqueo();
        if (tecla == 's' || tecla == 'S' || tecla == 'q' || tecla == 'Q') {
            reproductor.detener();
            std::cout << "Reproducción detenida.\n";
            return -1;
        }
        if (tecla == 'n' || tecla == 'N') {
            reproductor.detener();
            return 1;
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
    return 0;
}

void menuPlaylistCanciones(Playlist& playlist, const Disco& disco) {
    while (true) {
        mostrarCancionesDisco(disco);
        std::cout << "\nOpciones:\n"
                  << "  - ID de canción para añadirla\n"
                  << "  - 'q' volver a atrás\n> ";

        std::string entrada;
        if (!(std::cin >> entrada)) {
            limpiarEntrada();
            continue;
        }

        if (entrada == "q" || entrada == "Q") {
            return;
        }

        int idCancion = std::stoi(entrada);
        const Cancion* cancion = disco.buscarCancionPorId(idCancion);
        if (cancion == nullptr) {
            std::cout << "No se encontró ninguna canción con ID " << idCancion << ".\n";
            continue;
        } 
        
        playlist.agregarCancion(*cancion);
    }    
        
}

void listarYReproducirPlaylist(const Playlist& playlist, Reproductor& reproductor) {
    std::string entrada;
    int indiceInicio = 0;
    const std::string& tituloPlaylist = playlist.getTitulo();

    while (true) {      

        std::cout << "\n--- Playlist [" << playlist.getId() << "]: "
              << (tituloPlaylist.empty() ? "Sin título" : tituloPlaylist)
              << " ---\n";

        const Cancion* canciones = playlist.getCanciones();
        int total = playlist.getCantidadCanciones();

        if (canciones == nullptr || total <= 0) {
            std::cout << "Esta playlist no tiene canciones.\n";
            return;
        }

        if (canciones == nullptr || total <= 0 || indiceInicio >= total) {
            return;
        }

        for (int i = 0; i < total; ++i) {
            std::cout << "ID: [" << canciones[i].getId() << "]: "
                      << (canciones[i].getTitulo().empty() ? "Sin título" : canciones[i].getTitulo())
                      << "\n";
        }

        std::cout << "Controles: [p] Pausar/Reanudar | [n] Siguiente | [s/q] Parar\n>" << std::flush;

        bool detenido = false;
        for (int i = indiceInicio; i < total; ++i) {
            if (!reproductor.reproducirPlaylist(playlist, i)) {
                continue;
            }

            int estado = esperarMientrasSuenaPlaylist(reproductor);
            if (estado == -1) {
                detenido = true;
                break;
            }
        }

        if (detenido) {
            return;
        }

        return;
    }
    

}

void crearPlayList(Playlist& playlist, const Coleccion& coleccion) {
        std::string entrada;
        
        std::cout << "\nIntroduce nombre para la playlist o 'q' para volver al menú:\n> ";
        if (!(std::cin >> entrada)) {
            limpiarEntrada();
        }

        if (entrada == "q" || entrada == "Q") {
            return;
        }
        
        playlist.setTitulo(entrada);
        limpiarEntrada();
        
        while (true) {
            std::cout << "\n=== COLECCIÓN DE DISCOS ===\n";
            const Disco* discos = coleccion.getDiscos();
            int total = coleccion.getCantidadDiscos();

            if (discos == nullptr || total <= 0) {
                std::cout << "No hay discos cargados en la colección.\n";
                return;
            }

            for (int i = 0; i < total; ++i) {
                const std::string& tituloDisco = discos[i].getTitulo();
                const std::string& artistaDisco = discos[i].getArtista();
                std::cout << "  ID " << discos[i].getId() << ": "
                        << (tituloDisco.empty() ? "Sin título" : tituloDisco)
                        << " - "
                        << (artistaDisco.empty() ? "Artista desconocido" : artistaDisco)
                        << "\n";
            }

            std::cout << "\nIntroduce el ID del disco o 'q' para volver al menú:\n> ";
            if (!(std::cin >> entrada)) {
                limpiarEntrada();
                continue;
            }

            if (entrada == "q" || entrada == "Q") {
                return;
            }

            int idDisco = std::stoi(entrada);
            const Disco* disco = coleccion.buscarDiscoPorId(idDisco);
            if (disco == nullptr) {
                std::cout << "No existe un disco con ID " << idDisco << ".\n";
                continue;
            }

            menuPlaylistCanciones(playlist, *disco);
        }
        

}

void menuPlaylist(Playlist& playlist, const Coleccion& coleccion, Reproductor& reproductor) {
    while(true) {
        std::string entrada;

        std::cout << "\n=== PLAYLISTS ===\n"
                  << "1-Reproducir playlist\n"
                  << "2-Crear playlist\n"
                  << "q-Volver atrás\n>";
        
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

        if (entrada == "q" || entrada == "Q") {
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
    reproductor.inicializar();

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
        } else if (opcion == "1") {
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