#include "GrafoMatriz.h"

GrafoMatriz::GrafoMatriz(int cantidadNodos) : Grafo(cantidadNodos)
{
    matriz.assign((size_t)cantidadNodos*cantidadNodos, 0);
}

void GrafoMatriz::agregarArco(int origen,int destino){
    matriz[(size_t)origen*n+destino]=1;
}

void GrafoMatriz::vecinos(int nodo, std::vector<int>& salida) const
{
    salida.clear();
    for(int j=0;j<n;j++){
        if(matriz[(size_t)nodo*n+j]) salida.push_back(j);
    }
}

std::string GrafoMatriz::nombre() const { return "Matriz de adyacencia"; }
