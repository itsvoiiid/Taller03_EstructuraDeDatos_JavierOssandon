#include "Benchmark.h"
#include "Buscador.h"
#include "GrafoListaAdy.h"
#include "GrafoMatriz.h"
#include "GrafoListaArcos.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <memory>

void Benchmark::agregarPar(const std::string& origen,const std::string& destino){
    pares.push_back(std::make_pair(origen,destino));
}

double Benchmark::medir(const Grafo& g,int o,int d,bool usarBfs,int repeticiones) const
{
    Buscador b(g);
    std::vector<int> camino;
    double total=0;
    for(int r=0;r<repeticiones;r++){
        auto t0=std::chrono::steady_clock::now();
        if(usarBfs) b.bfs(o,d,camino);
        else b.dfs(o,d,camino);
        auto t1=std::chrono::steady_clock::now();
        total+=std::chrono::duration<double,std::milli>(t1-t0).count();
    }
    return total/repeticiones;
}

void Benchmark::ejecutar() const
{
    const int REP=10;
    std::vector<std::unique_ptr<Grafo> > grafos;
    grafos.emplace_back(new GrafoListaAdy(datos.cantidad()));
    grafos.emplace_back(new GrafoMatriz(datos.cantidad()));
    grafos.emplace_back(new GrafoListaArcos(datos.cantidad()));
    for(size_t k=0;k<grafos.size();k++){
        for(const auto& e : datos.obtenerEnlaces()) grafos[k]->agregarArco(e.first,e.second);
    }

    std::cout << std::fixed << std::setprecision(4);

    std::cout << std::endl << "TABLA 1: clics por par" << std::endl;
    std::cout << "N | Origen -> Destino | BFS | DFS" << std::endl;
    for(size_t i=0;i<pares.size();i++){
        int o=datos.indiceDe(pares[i].first);
        int d=datos.indiceDe(pares[i].second);
        if(o<0 || d<0){
            std::cout << i+1 << " | " << pares[i].first << " -> " << pares[i].second << " | articulo inexistente" << std::endl;
            continue;
        }
        Buscador b(*grafos[0]);
        std::vector<int> c1,c2;
        bool ok1=b.bfs(o,d,c1);
        bool ok2=b.dfs(o,d,c2);
        std::cout << i+1 << " | " << pares[i].first << " -> " << pares[i].second << " | ";
        if(ok1) std::cout << c1.size()-1; else std::cout << "sin camino";
        std::cout << " | ";
        if(ok2) std::cout << c2.size()-1; else std::cout << "sin camino";
        std::cout << std::endl;
    }

    std::cout << std::endl << "TABLA 2: tiempo promedio en ms (" << REP << " repeticiones por par)" << std::endl;
    std::cout << "Representacion | BFS | DFS" << std::endl;
    std::vector<std::vector<double> > detBfs(grafos.size()),detDfs(grafos.size());
    for(size_t k=0;k<grafos.size();k++){
        double sumaBfs=0,sumaDfs=0;
        int validos=0;
        for(size_t i=0;i<pares.size();i++){
            int o=datos.indiceDe(pares[i].first);
            int d=datos.indiceDe(pares[i].second);
            if(o<0 || d<0){ detBfs[k].push_back(-1); detDfs[k].push_back(-1); continue; }
            double tb=medir(*grafos[k],o,d,true,REP);
            double td=medir(*grafos[k],o,d,false,REP);
            detBfs[k].push_back(tb);
            detDfs[k].push_back(td);
            sumaBfs+=tb; sumaDfs+=td; validos++;
        }
        std::cout << grafos[k]->nombre() << " | " << sumaBfs/validos << " | " << sumaDfs/validos << std::endl;
    }

    std::cout << std::endl << "DETALLE: tiempo promedio en ms por par (BFS / DFS)" << std::endl;
    std::cout << "N | Lista de adyacencia | Matriz de adyacencia | Lista de arcos" << std::endl;
    for(size_t i=0;i<pares.size();i++){
        std::cout << i+1;
        for(size_t k=0;k<grafos.size();k++){
            std::cout << " | " << detBfs[k][i] << " / " << detDfs[k][i];
        }
        std::cout << std::endl;
    }
}
