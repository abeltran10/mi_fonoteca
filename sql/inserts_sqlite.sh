#!/usr/bin/env bash
set -euo pipefail

BASE_DIR="${1:-$HOME/Música/coleccion}"
OUT_SQL="${2:-inserts.sql}"

if [ ! -d "$BASE_DIR" ]; then
    echo "Error: no existe el directorio '$BASE_DIR'" >&2
    exit 1
fi

# Resuelve la ruta absoluta completa de BASE_DIR
BASE_DIR_ABS=$(cd "$BASE_DIR" && pwd)

sql_escape() {
    printf '%s' "$1" | sed "s/'/''/g"
}

: > "$OUT_SQL"

disco_id=1
cancion_id=1

shopt -s nullglob

for dir_disco in "$BASE_DIR_ABS"/*/; do
    nombre_carpeta=$(basename "$dir_disco")

    # Separa "<titulo> - <artista>" en la última ocurrencia de " - "
    if [[ "$nombre_carpeta" == *" - "* ]]; then
        titulo_disco="${nombre_carpeta% - *}"
        artista_disco="${nombre_carpeta##* - }"
    else
        titulo_disco="$nombre_carpeta"
        artista_disco="Desconocido"
    fi

    t_disco_esc=$(sql_escape "$titulo_disco")
    a_disco_esc=$(sql_escape "$artista_disco")

    printf "INSERT INTO discos (id, titulo, artista) VALUES (%d, '%s', '%s');\n" \
        "$disco_id" "$t_disco_esc" "$a_disco_esc" >> "$OUT_SQL"

    for mp3 in "$dir_disco"*.mp3 "$dir_disco"*.MP3; do
        [ -e "$mp3" ] || continue

        nombre_archivo=$(basename "$mp3")
        titulo_cancion="${nombre_archivo%.*}"
        ruta_completa="$mp3"

        t_cancion_esc=$(sql_escape "$titulo_cancion")
        r_mp3_esc=$(sql_escape "$ruta_completa")

        printf "INSERT INTO canciones (id, disco, titulo, ruta_mp3) VALUES (%d, %d, '%s', '%s');\n" \
            "$cancion_id" "$disco_id" "$t_cancion_esc" "$r_mp3_esc" >> "$OUT_SQL"

        cancion_id=$((cancion_id + 1))
    done

    disco_id=$((disco_id + 1))
done

echo "Generado '$OUT_SQL' desde '$BASE_DIR_ABS' con éxito."