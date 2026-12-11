#ifndef CANCION_H
#define CANCION_H

class Cancion {
    private:
        int id;
        char* titulo;
        char* rutaMp3;

        void copiarCadena(char*& destino, const char* origen);

    public:
        Cancion();
        Cancion(const Cancion& otra);
        Cancion& operator=(const Cancion& otra);
        ~Cancion();

        int getId() const;
        const char* getTitulo() const;
        const char* getRutaMp3() const;

        void setId(int id);
        void setTitulo(const char* titulo);
        void setRutaMp3(const char* rutaMp3);
};


#endif