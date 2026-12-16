#include "Datos.h"
#include <fstream>
#include <sstream>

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

bool Datos::cargarEnlaces(const std::string& ruta)
{
    std::ifstream archivo(ruta);
    if(!archivo.is_open()) return false;
    enlaces.clear();
    std::string linea;
    while(std::getline(archivo,linea)){
        if(!linea.empty() && linea.back()=='\r') linea.pop_back();
        if(linea.empty()) continue;
        std::istringstream ss(linea);
        std::string a,b;
        ss>>a>>b;
        int origen=indiceDe(a);
        int destino=indiceDe(b);
        if(origen<0 || destino<0)  continue;
        enlaces.push_back(std::make_pair(origen,destino));
    }
    return true;
}

int Datos::cantidad() const { return (int)nombres.size(); }

int Datos::cantidadEnlaces() const { return (int)enlaces.size(); }

int Datos::indiceDe(const std::string &nombre) const{
    auto it=indices.find(nombre);
    if (it==indices.end()) return -1;
    return it->second;
}

const std::string& Datos::nombreDe(int indice) const {
  return nombres[indice];
}

const std::vector<std::pair<int,int> >& Datos::obtenerEnlaces() const{
    return enlaces;
}
