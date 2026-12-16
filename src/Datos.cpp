#include "Datos.h"
#include <fstream>

bool Datos::cargarArticulos(const std::string& ruta)
{
    std::ifstream archivo(ruta);
    if(!archivo.is_open()) return false;
    nombres.clear();  indices.clear();
    std::string linea;
    while(std::getline(archivo,linea)){
        if(!linea.empty() && linea.back()=='\r')  linea.pop_back();
        if(linea.empty())   continue;
        indices[linea]=(int)nombres.size();
        nombres.push_back(linea);
    }
    return true;
}

int Datos::cantidad() const { return (int)nombres.size(); }

int Datos::indiceDe(const std::string &nombre) const{
    auto it=indices.find(nombre);
    if (it==indices.end()) return -1;
    return it->second;
}

const std::string& Datos::nombreDe(int indice) const {
  return nombres[indice];
}
