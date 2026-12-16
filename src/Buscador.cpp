#include "Buscador.h"
#include <algorithm>
#include <queue>
#include <stack>
#include <utility>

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

bool Buscador::dfs(int origen,int destino,std::vector<int>& camino) const
{
    int n=grafo.cantidadNodos();
    std::vector<int> padre(n,-1);
    std::vector<char> visitado(n,0);
    std::stack<std::pair<int,int> > pila;
    std::vector<int> vec;

    pila.push(std::make_pair(origen,-1));
    while(!pila.empty()){
        std::pair<int,int> actual=pila.top(); pila.pop();
        int u=actual.first;
        if(visitado[u]) continue;
        visitado[u]=1;
        padre[u]=actual.second;
        if(u==destino){
            reconstruir(padre,origen,destino,camino);
            return true;
        }
        grafo.vecinos(u,vec);
        for(int i=(int)vec.size()-1;i>=0;i--){
            if(!visitado[vec[i]]) pila.push(std::make_pair(vec[i],u));
        }
    }
    camino.clear();
    return false;
}
