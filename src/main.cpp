#include "repositorio.h"
#include <iostream>

int main() {
    Repositorio repo("./.mi_fonoteca/fonoteca.db");
    Coleccion coleccion;

    if (!repo.cargarColeccion(coleccion)) {
        std::cerr << "No se pudo cargar la colección.\n";
        return 1;
    }

    std::cout << "Discos cargados: " << coleccion.getCantidadDiscos() << "\n";
    return 0;
}