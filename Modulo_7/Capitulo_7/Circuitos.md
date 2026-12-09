# Circuitos Eulerianos, Ciclos Hamiltonianos y TSP

Es crucial distinguir los dos problemas clasicos de recorridos completos:

- _Problema Euleriano:_
  - Elemento a visitar 1 vez:
    Cada arista exactamente una vez.

  - Naturaleza del criterio:
    Condicion local simple (grados de vertice).

  - Complejidad:
    O(||E||).

- _Problema Hamiltoniano:_
  - Elemento a visitar 1 vez:
    Cada vertice exactamente una vez.

  - Naturaleza del criterio:
    Propiedad global (sin caracterizacion simple).

  - Complejidad:
    O(n!).

## Caminos/Circuitos Eulerianos y Algoritmo de Hierholzer

- Grafo No Dirigido Conexo:
  - Circuito Euleriano (cerrado):
    Existe si y solo si todos los vertices tienen grado par.

  - Camino Euleriano (abierto):
    Existe si y solo si exactamente 2 vertices tienen grado impar (inicio y fin) y el resto tiene grado par.

- Grafo Dirigido Fuertemente Conexo:
  - Circuito Euleriano:
    Existe si y solo si inG(v) == outG(v) para todo vertice v.

  - Camino Euleriano:
    A lo sumo un nodo tiene outG - inG = 1 (inicio), a loo sumo uno tiene inG - outG = 1 (fin) y el resto cumple inG == outG.

- Algoritmo de Hierholzer (O(|E|)):
  Usa una pila de vertices; avanza consumiendo aristas no visitadas y, cuando el nodo del tope se queda sin aristas disponibles, lo desapila y lo agrega al circuito final (que luego se invierte).

## Ciclos Hamiltonianos y el Problema del Viajante (TSP)

- Ciclo Hamiltoniano:
  Visita cada vertice una sola vez y vuelve al inicio; se resuelve de forma exacta mediante Backtracking en O(n!).

- TSP:
  Busca el ciclo hamiltoniano de peso minimo en un grafo completo de n ciudades, cuyo espacio de busqueda es (n - 1)! / 2 rutas.
