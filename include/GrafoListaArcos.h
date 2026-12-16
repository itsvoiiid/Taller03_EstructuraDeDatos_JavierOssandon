#ifndef GRAFOLISTAARCOS_H
#define GRAFOLISTAARCOS_H
#include <utility>
#include "Grafo.h"

class GrafoListaArcos : public Grafo{
public:
    GrafoListaArcos(int cantidadNodos);
    void agregarArco(int origen,int destino);
    void vecinos(int nodo, std::vector<int>& salida) const;
    std::string nombre() const;
private:
    std::vector<std::pair<int,int> > arcos;
};
#endif
