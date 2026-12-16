#include "Buscador.h"
#include <algorithm>
#include <queue>

void Buscador::reconstruir(const std::vector<int>& padre,int origen,int destino,std::vector<int>& camino) const
{
    camino.clear();
    int actual=destino;
    while(actual!=origen){
        camino.push_back(actual);
        actual=padre[actual];
    }
    camino.push_back(origen);
    std::reverse(camino.begin(),camino.end());
}

bool Buscador::bfs(int origen,int destino,std::vector<int>& camino) const
{
    int n=grafo.cantidadNodos();
    std::vector<int> padre(n,-1);
    std::vector<char> visitado(n,0);
    std::queue<int> cola;
    std::vector<int> vec;

    visitado[origen]=1;
    cola.push(origen);
    while(!cola.empty()){
        int u=cola.front(); cola.pop();
        if(u==destino){
            reconstruir(padre,origen,destino,camino);
            return true;
        }
        grafo.vecinos(u,vec);
        for(size_t i=0;i<vec.size();i++){
            int v=vec[i];
            if(!visitado[v]){
                visitado[v]=1;
                padre[v]=u;
                cola.push(v);
            }
        }
    }
    camino.clear();
    return false;
}
