#ifndef DATOS_H
#define DATOS_H
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Datos{
public:
    bool cargarArticulos(const std::string& ruta);
    bool cargarEnlaces(const std::string& ruta);
    int cantidad() const;
    int cantidadEnlaces() const;
    int indiceDe(const std::string &nombre) const;
    const std::string& nombreDe(int indice) const;
    const std::vector<std::pair<int,int> >& obtenerEnlaces() const;
private:
    std::vector<std::string> nombres;
    std::unordered_map<std::string,int> indices;
    std::vector<std::pair<int,int> > enlaces;

};
#endif
