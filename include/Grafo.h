#ifndef GRAFO_H
#define GRAFO_H
#include <string>
#include <vector>

class Grafo{
public:
    Grafo(int cantidadNodos) : n(cantidadNodos) {}
    virtual ~Grafo() {}

    virtual void agregarArco(int origen,int destino) = 0;
    virtual void vecinos(int nodo, std::vector<int>& salida) const = 0;
    virtual std::string nombre() const = 0;

    int cantidadNodos() const { return n; }
protected:
    int n;
};
#endif
