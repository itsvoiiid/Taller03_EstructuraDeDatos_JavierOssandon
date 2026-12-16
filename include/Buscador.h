#ifndef BUSCADOR_H
#define BUSCADOR_H
#include <vector>
#include "Grafo.h"

class Buscador{
public:
    Buscador(const Grafo& g) : grafo(g) {}
    bool bfs(int origen,int destino,std::vector<int>& camino) const;
    bool dfs(int origen,int destino,std::vector<int>& camino) const;
private:
    const Grafo& grafo;
    void reconstruir(const std::vector<int>& padre,int origen,int destino,std::vector<int>& camino) const;
};
#endif
