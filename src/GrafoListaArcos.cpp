#include "GrafoListaArcos.h"

GrafoListaArcos::GrafoListaArcos(int cantidadNodos) : Grafo(cantidadNodos) {}

void GrafoListaArcos::agregarArco(int origen,int destino){
    arcos.push_back(std::make_pair(origen,destino));
}

void GrafoListaArcos::vecinos(int nodo, std::vector<int>& salida) const
{
    salida.clear();
    for(size_t i=0;i<arcos.size();i++){
        if(arcos[i].first==nodo) salida.push_back(arcos[i].second);
    }
}

std::string GrafoListaArcos::nombre() const { return "Lista de arcos"; }
