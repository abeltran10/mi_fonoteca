#ifndef CANCION_H
#define CANCION_H

class Cancion {
    private:
        int id;
        char* titulo;
        char* rutaMp3;

    public:
        Cancion();
        ~Cancion();
        int getId() const;
        const char* getTitulo() const;
        const char* getrutaMp3() const;
};


#endif