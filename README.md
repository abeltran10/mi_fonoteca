# MI FONOTECA

Aplicación desarrollada con C++ para reproducir mp3 desde tu propia fonoteca. Utiliza la librería [miniaudio.h](https://github.com/mackron/miniaudio) para gestionar el reproductor y la librería sqlite3-dev para la base de datos SQLite.

## Compile & Run

To compile
bash```
make 
```

To clean directory
bash```
make clean
```
To run
bash```
./fonoteca
```
- Crea un archivo fonoteca.db en $HOME/.mi_fonoteca/ y arranca la aplicación para crear las tablas. 
- Hay dos scripts, inserts_sqlite.sh lee en tu HOME la carpeta Coleccion y crea los inserts para la base de datos SQLite.
- Una vez creados los inserts ejecuta el script ejecutar_inserts.sh 

## Estructura Coleccion

La jerarquía debe ser así:

```
Coleccion
|
|- Disco - Nombre grupo
    |
    |- Titulo cancion.mp3
```


### Demo



https://github.com/user-attachments/assets/53233b49-0dbc-4ae8-be7b-a1252710c15f


