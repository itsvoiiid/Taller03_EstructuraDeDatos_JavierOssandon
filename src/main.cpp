#include <iostream>
#include "Datos.h"
#include "GrafoListaAdy.h"

int main(){
    Datos datos;
    if(!datos.cargarArticulos("data/articulos.txt")){
        std::cout<<"No se pudo abrir data/articulos.txt"<<std::endl;
        return 1;
    }
    if(!datos.cargarEnlaces("data/enlaces.txt")){
        std::cout<<"No se pudo abrir data/enlaces.txt"<<std::endl;
        return 1;
    }

    GrafoListaAdy grafo(datos.cantidad());
    for(const auto& e : datos.obtenerEnlaces()){
        grafo.agregarArco(e.first,e.second);
    }

    std::vector<int> v;
    int t=datos.indiceDe("Tyrannosaurus");
    grafo.vecinos(t,v);
    std::cout << grafo.nombre() << std::endl;
    std::cout << "Vecinos de Tyrannosaurus: " << v.size() << std::endl;
    return 0;
}
