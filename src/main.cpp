#include <iostream>
#include "Datos.h"

int main(){
    Datos datos;
    if(!datos.cargarArticulos("data/articulos.txt")){
        std::cout<<"No se pudo abrir data/articulos.txt"<<std::endl;
        return 1;
    }
    std::cout << "Articulos cargados: " << datos.cantidad() << std::endl;
    return 0;
}
