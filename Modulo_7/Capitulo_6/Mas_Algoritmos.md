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
