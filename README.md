# Taller 3 - Red de articulos de Wikipedia

Taller 3 de Estructura de Datos (UCN). El programa lee una red de 4.604 articulos de Wikipedia con 119.882 enlaces dirigidos y busca caminos entre dos articulos usando BFS y DFS, implementados a mano sobre tres representaciones del grafo.

## Resumen

- Representaciones: matriz de adyacencia, lista de adyacencia y lista de arcos.
- Algoritmos: BFS (cola) y DFS iterativo (pila), con reconstruccion del camino mediante un arreglo de padres.
- Una clase base abstracta `Grafo` define la interfaz. Las tres representaciones heredan de ella, por lo que BFS y DFS se escriben una sola vez y funcionan con cualquiera.
- Solo se usa la biblioteca estandar de C++ (`vector`, `queue`, `stack`, `unordered_map`, `chrono`).

## Compilacion

```
g++ -O2 -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o taller3
```

## Ejecucion

El programa se ejecuta desde la carpeta del proyecto, porque lee `data/articulos.txt` y `data/enlaces.txt` con rutas relativas.

```
./taller3 [modo]
```

| Modo | Descripcion |
|---|---|
| `lista` (por defecto) | Construye solo la lista de adyacencia y abre la consulta por consola |
| `matriz` | Construye solo la matriz de adyacencia y abre la consulta por consola |
| `arcos` | Construye solo la lista de arcos y abre la consulta por consola |
| `ninguno` | No construye ningun grafo y queda esperando una consulta (medicion base de memoria) |
| `benchmark [origen destino]` | Genera las tablas de clics y de tiempos; el par opcional se agrega como par 11 |

En la consulta se escribe el origen y el destino (por ejemplo `Tyrannosaurus` y `Batman`). Se muestra para BFS y DFS el camino y su cantidad de clics, o un aviso si no existe camino. Una linea vacia termina el programa.

## Estructura

```
data/       articulos.txt, enlaces.txt
include/    cabeceras (.h)
src/        implementaciones (.cpp)
```

## Descripcion de las funciones

### Datos (`Datos.h`, `Datos.cpp`)
- `cargarArticulos(ruta)`: lee el archivo de articulos y asigna un indice a cada nombre. Devuelve falso si no puede abrir el archivo.
- `cargarEnlaces(ruta)`: lee el archivo de enlaces y guarda cada par origen-destino como indices.
- `cantidad()`: numero de articulos cargados.
- `cantidadEnlaces()`: numero de enlaces cargados.
- `indiceDe(nombre)`: indice de un articulo, o -1 si no existe.
- `nombreDe(indice)`: nombre del articulo en ese indice.
- `obtenerEnlaces()`: lista de pares (origen, destino).

### Grafo (`Grafo.h`)
Clase base abstracta.
- `agregarArco(origen, destino)`: agrega un arco dirigido.
- `vecinos(nodo, salida)`: llena `salida` con los vecinos de salida del nodo.
- `nombre()`: nombre de la representacion.
- `cantidadNodos()`: numero de nodos.

### GrafoListaAdy (`GrafoListaAdy.h`, `GrafoListaAdy.cpp`)
Guarda un `vector` de vecinos por cada nodo. `vecinos` copia la lista del nodo.

### GrafoMatriz (`GrafoMatriz.h`, `GrafoMatriz.cpp`)
Guarda una matriz de n x n en un solo `vector<char>`. `vecinos` recorre la fila del nodo.

### GrafoListaArcos (`GrafoListaArcos.h`, `GrafoListaArcos.cpp`)
Guarda todos los arcos como pares en un `vector`. `vecinos` recorre la lista completa de arcos.

### Buscador (`Buscador.h`, `Buscador.cpp`)
- `bfs(origen, destino, camino)`: busqueda en anchura con cola. Devuelve verdadero si hay camino y lo deja en `camino`.
- `dfs(origen, destino, camino)`: busqueda en profundidad iterativa con pila. Devuelve verdadero si hay camino y lo deja en `camino`.
- `reconstruir(padre, origen, destino, camino)`: arma el camino recorriendo el arreglo de padres desde el destino hasta el origen.

### Consulta (`Consulta.h`, `Consulta.cpp`)
- `ejecutar()`: pide origen y destino por consola, valida que existan y muestra el resultado de BFS y DFS.
- `mostrar(algoritmo, hayCamino, camino)`: imprime el camino y la cantidad de clics.

### Benchmark (`Benchmark.h`, `Benchmark.cpp`)
- `agregarPar(origen, destino)`: agrega un par a evaluar.
- `ejecutar()`: construye las tres representaciones y muestra la tabla de clics, la tabla de tiempos promedio y el detalle por par.
- `medir(grafo, o, d, usarBfs, repeticiones)`: mide con `chrono` solo la busqueda, repetida varias veces, y devuelve el promedio en milisegundos.

### main (`main.cpp`)
- `cargarArcos(grafo, datos)`: agrega al grafo todos los enlaces leidos.
- `main`: interpreta el modo de ejecucion, construye la representacion elegida y lanza la consulta o el benchmark.
