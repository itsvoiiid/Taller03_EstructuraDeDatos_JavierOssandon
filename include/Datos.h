#ifndef DATOS_H
#define DATOS_H
#include <string>
#include <unordered_map>
#include <vector>

class Datos{
public:
    bool cargarArticulos(const std::string& ruta);
    int cantidad() const;
    int indiceDe(const std::string &nombre) const;
    const std::string& nombreDe(int indice) const;
private:
    std::vector<std::string> nombres;
    std::unordered_map<std::string,int> indices;

};
#endif
