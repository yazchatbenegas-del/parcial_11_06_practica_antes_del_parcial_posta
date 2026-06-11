#ifndef AEROGENERADOR_H
#define AEROGENERADOR_H

struct Muestra {
    double T;
    double VV;
    double V;
    double I;
    double P;
};

struct Nodo {
    Muestra muestra;
    Nodo* siguiente;
};

class Aerogenerador {
private:
    Nodo* inicio;
    Nodo* fin;
    int cantidad;

    void agregarMuestra(const Muestra& muestra);
    void liberarMemoria();
    double calcularDinero(double energia) const;

public:
    Aerogenerador();
    ~Aerogenerador();

    bool cargarDesdeArchivoBinario(const char* nombreArchivo);
    bool generarReporte(const char* nombreArchivoReporte) const;
};

#endif // AEROGENERADOR_H
