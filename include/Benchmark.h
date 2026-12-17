#ifndef BENCHMARK_H
#define BENCHMARK_H
#include <string>
#include <utility>
#include <vector>
#include "Datos.h"
#include "Grafo.h"

class Benchmark{
public:
    Benchmark(const Datos& d) : datos(d) {}
    void agregarPar(const std::string& origen,const std::string& destino);
    void ejecutar() const;
private:
    const Datos& datos;
    std::vector<std::pair<std::string,std::string> > pares;
    double medir(const Grafo& g,int o,int d,bool usarBfs,int repeticiones) const;
};
#endif
