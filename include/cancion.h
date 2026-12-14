#ifndef CANCION_H
#define CANCION_H

#include <string>

class Cancion {
    private:
        int id;
        std::string titulo;
        std::string rutaMp3;

    public:
        Cancion();
        Cancion(const Cancion& otra);
        Cancion& operator=(const Cancion& otra);
        ~Cancion();

        int getId() const;
        const std::string& getTitulo() const;
        const std::string& getRutaMp3() const;

        void setId(int id);
        void setTitulo(const std::string& titulo);
        void setRutaMp3(const std::string& rutaMp3);
};


#endif