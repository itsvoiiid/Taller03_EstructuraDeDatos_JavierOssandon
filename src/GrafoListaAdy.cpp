#include "GrafoListaAdy.h"

GrafoListaAdy::GrafoListaAdy(int cantidadNodos) : Grafo(cantidadNodos)
{
    lista.assign(cantidadNodos, std::vector<int>());
}

void GrafoListaAdy::agregarArco(int origen,int destino){
    lista[origen].push_back(destino);
}

void GrafoListaAdy::vecinos(int nodo, std::vector<int>& salida) const
{
    salida = lista[nodo];
}

std::string GrafoListaAdy::nombre() const { return "Lista de adyacencia"; }
