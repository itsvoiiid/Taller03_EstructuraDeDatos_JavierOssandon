#ifndef GRAFOLISTAADY_H
#define GRAFOLISTAADY_H
#include "Grafo.h"

class GrafoListaAdy : public Grafo{
public:
    GrafoListaAdy(int cantidadNodos);
    void agregarArco(int origen,int destino);
    void vecinos(int nodo, std::vector<int>& salida) const;
    std::string nombre() const;
private:
    std::vector<std::vector<int> > lista;
};
#endif
