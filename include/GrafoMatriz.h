#ifndef GRAFOMATRIZ_H
#define GRAFOMATRIZ_H
#include "Grafo.h"

class GrafoMatriz : public Grafo{
public:
    GrafoMatriz(int cantidadNodos);
    void agregarArco(int origen,int destino);
    void vecinos(int nodo, std::vector<int>& salida) const;
    std::string nombre() const;
private:
    std::vector<char> matriz;
};
#endif
