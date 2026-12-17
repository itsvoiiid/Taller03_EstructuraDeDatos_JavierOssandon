#include "Consulta.h"
#include "Buscador.h"
#include <iostream>

void Consulta::mostrar(const std::string& algoritmo,bool hayCamino,const std::vector<int>& camino) const
{
    if(!hayCamino){
        std::cout << algoritmo << ": no existe un camino" << std::endl;
        return;
    }
    std::cout << algoritmo << " (" << camino.size()-1 << " clics): ";
    for(size_t i=0;i<camino.size();i++){
        if(i>0) std::cout << " -> ";
        std::cout << datos.nombreDe(camino[i]);
    }
    std::cout << std::endl;
}

void Consulta::ejecutar() const
{
    std::string origen,destino;
    while(true){
        std::cout << std::endl << "Origen (vacio para salir): ";
        if(!std::getline(std::cin,origen) || origen.empty()) break;
        std::cout << "Destino: ";
        if(!std::getline(std::cin,destino) || destino.empty()) break;

        int o=datos.indiceDe(origen);
        int d=datos.indiceDe(destino);
        if(o<0){
            std::cout << "El articulo '" << origen << "' no existe" << std::endl;
            continue;
        }
        if(d<0){
            std::cout << "El articulo '" << destino << "' no existe" << std::endl;
            continue;
        }
        if(grafo==NULL){
            std::cout << "No hay ningun grafo cargado" << std::endl;
            continue;
        }

        Buscador b(*grafo);
        std::vector<int> camino;
        bool ok=b.bfs(o,d,camino);
        mostrar("BFS",ok,camino);
        ok=b.dfs(o,d,camino);
        mostrar("DFS",ok,camino);
    }
}
