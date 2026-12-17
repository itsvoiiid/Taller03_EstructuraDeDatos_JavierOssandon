#ifndef CONSULTA_H
#define CONSULTA_H
#include "Datos.h"
#include "Grafo.h"

class Consulta{
public:
    Consulta(const Datos& d, const Grafo* g) : datos(d), grafo(g) {}
    void ejecutar() const;
private:
    const Datos& datos;
    const Grafo* grafo;
    void mostrar(const std::string& algoritmo,bool hayCamino,const std::vector<int>& camino) const;
};
#endif
