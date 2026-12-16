#include <iostream>
#include "Datos.h"
#include "GrafoListaAdy.h"
#include "GrafoMatriz.h"
#include "GrafoListaArcos.h"
#include "Buscador.h"

static void probar(Grafo& grafo,const Datos& datos,int o,int d){
    for(const auto& e : datos.obtenerEnlaces()){
        grafo.agregarArco(e.first,e.second);
    }
    Buscador b(grafo);
    std::vector<int> camino;
    std::cout << grafo.nombre() << std::endl;
    if(b.bfs(o,d,camino)){
        std::cout << "BFS (" << camino.size()-1 << " clics): ";
        for(size_t i=0;i<camino.size();i++){
            if(i>0) std::cout << " -> ";
            std::cout << datos.nombreDe(camino[i]);
        }
        std::cout << std::endl;
    }else{
        std::cout << "BFS: sin camino" << std::endl;
    }
    if(b.dfs(o,d,camino)){
        std::cout << "DFS (" << camino.size()-1 << " clics)" << std::endl;
    }else{
        std::cout << "DFS: sin camino" << std::endl;
    }
}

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

    int o=datos.indiceDe("Tyrannosaurus");
    int d=datos.indiceDe("Batman");

    GrafoListaAdy a(datos.cantidad());
    GrafoMatriz m(datos.cantidad());
    GrafoListaArcos l(datos.cantidad());
    probar(a,datos,o,d);
    probar(m,datos,o,d);
    probar(l,datos,o,d);
    return 0;
}
