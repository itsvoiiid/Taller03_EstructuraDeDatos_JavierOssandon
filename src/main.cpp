#include <iostream>
#include <memory>
#include <string>
#include "Datos.h"
#include "GrafoListaAdy.h"
#include "GrafoMatriz.h"
#include "GrafoListaArcos.h"
#include "Consulta.h"
#include "Benchmark.h"

static void cargarArcos(Grafo& g,const Datos& datos){
    for(const auto& e : datos.obtenerEnlaces()){
        g.agregarArco(e.first,e.second);
    }
}

int main(int argc,char** argv){
    std::string modo="lista";
    if(argc>1) modo=argv[1];

    if(modo!="lista" && modo!="matriz" && modo!="arcos" && modo!="ninguno" && modo!="benchmark"){
        std::cout << "Uso: taller3 [lista|matriz|arcos|ninguno|benchmark [origen destino]]" << std::endl;
        return 1;
    }

    if(modo=="benchmark"){
        Datos datos;
        if(!datos.cargarArticulos("data/articulos.txt") || !datos.cargarEnlaces("data/enlaces.txt")){
            std::cout << "No se pudieron abrir los archivos de data/" << std::endl;
            return 1;
        }
        Benchmark bm(datos);
        bm.agregarPar("Isaac_Newton","The_Simpsons");
        bm.agregarPar("Easter_Island","Star_Wars");
        bm.agregarPar("Linux","Toy_Story");
        bm.agregarPar("Toy_Story","Linux");
        bm.agregarPar("Google","Vampire");
        bm.agregarPar("Vampire","Google");
        bm.agregarPar("Scheme_programming_language","Black_panther");
        bm.agregarPar("Guitar","AC_DC");
        bm.agregarPar("Color_Graphics_Adapter","Computer");
        bm.agregarPar("Chile","Chile");
        if(argc>3) bm.agregarPar(argv[2],argv[3]);
        bm.ejecutar();
        return 0;
    }

    Datos datos;
    std::unique_ptr<Grafo> grafo;

    if(modo!="ninguno"){
        if(!datos.cargarArticulos("data/articulos.txt")){
            std::cout<<"No se pudo abrir data/articulos.txt"<<std::endl;
            return 1;
        }
        if(!datos.cargarEnlaces("data/enlaces.txt")){
            std::cout<<"No se pudo abrir data/enlaces.txt"<<std::endl;
            return 1;
        }
        if(modo=="lista")  grafo.reset(new GrafoListaAdy(datos.cantidad()));
        if(modo=="matriz") grafo.reset(new GrafoMatriz(datos.cantidad()));
        if(modo=="arcos")  grafo.reset(new GrafoListaArcos(datos.cantidad()));
        cargarArcos(*grafo,datos);
        std::cout << "Representacion: " << grafo->nombre() << std::endl;
    }else{
        std::cout << "Modo base: sin grafo cargado" << std::endl;
    }

    Consulta c(datos,grafo.get());
    c.ejecutar();
    return 0;
}
