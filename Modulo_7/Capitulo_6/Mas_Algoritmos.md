# Caminos Mas Cortos, Clausura Transitiva y Redes de Flujo

## Algortimo de Dijkstra (Origen Unico, Pesos No Negativos)

Algoritmo voraz que calcula el camino de costo minimo desde un origen s hacia todos los demas vertices de un grafo ponderado.

_Restriccion Critica:_
Dijkstra exige que todos los pesos sean no negativos. Si hay aristas con peso negativo, un nodo ya marcado como definitivo podria ver reducida su distancia posteriormente, invalidando la hipotesis voraz.

- _Mecanismo (Operacion de Relajacion):_
  Mantiene d[v] (distancia minima conocida desde s) y p[v] (predecesor). En cada paso extrae el vertice no procesado u con menor d[u], lo fija como definitivo y relaja sus aristas salientes.

- _Complejidad:_
  O((|V| + |E|) . log |V|) con la lista de adyacencia y Min-Heap, o O(|V|^2) buscando linealmente el minimo.

## Algoritmo de Bellman-Ford (Admite Pesos Negativos)

Resuelve caminos minimos desde un origen unico permitiendo pesos sinapticos:

- Como un camino simple sin ciclos tiene a lo sumo |V| - 1 aristas, relaja todas las aristas del grafo |V| - 1 veces consecutivas.

- _Deteccion de ciclos negativos:_
  Realiza una iteracion adicional (la |V|-esima); si alguna arista admite relajacion existe un ciclo de peso negativo alcanzable desde el origen.

- _Complejidad:_
  O(|V| . |E|).

## Clausura Transitiva y Todos los Pares

Ambos emplean Programacion Dinamica sobre matrices de tamaño |V| x |V|.

- _Algoritmo de Warshall:_
  Determina si existe almenos un camino entre cada par de vertices i y j usando logica booleana.

- _Algoritmo de Floyd-Warshall:_
  Calcula la distancia minima entre todo par (i, j) (sin ciclos negativos).

## Problemas de Flujo (Redes de Flujo)

En el programa oficial y en Joyanes se introduce el modelado de redes de flujo; grafos dirigidos ponderados donde cada peso representa la capacidad maxima de un conducto, con un vertice fuente (solo genera flujo) y un vertice sumidero (recibe el flujo). El objetivo es maximizar el flujo total enviado desde la fuente hasta el sumidero sin violar las capacidades de las aristas ni la conservacion de flujo en nodos intermedios.
