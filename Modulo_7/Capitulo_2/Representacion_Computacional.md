# Representacion Computacional de Grafos

Existen dos estucturas canonicas para almacenar un grafo G = (V, E) en memoria:

## Matriz de Adyacencia

Es una matriz cuadrada M de dimensiones |V| X |V|:

- En grador no ponderados, M[i][j] = 1 si existe la arista (i, j) y 0 en caso contrario.

- En grafos ponderados (matriz de pesos), M[i][j] = w(i, j) si existe la arista y 0 o inf. si no existe.

- _Simetria:_
  En grafos no dirigidos, la matriz es siempre simetrica respecto de la diagonal principal (M[i][j] = M[j][i]).

## Lista de Adyacencia

Consiste en un arreglo o vector de tamaño |V| `vector<vector<int>> adj(N)` o `map<string, vector<string>>` donde cada posicion u almacena unicamente los vertices adyacentes a u.

- _Regla para Examen:_
  En un grafo dirigido, la lista de adyacencia de un vertice u almacena los vertices v tales que existe una arista desde u hacia v (aristas salientes).
