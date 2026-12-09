# DAGs y Ordenamiento Topologico

Un Grafo Dirigido Aciclico (DAG) es un digrafo que no posee ningun ciclo dirigido; se utiliza para modelar dependencias de tareas, correlatividades de materias o compilacion de modulos.

Un Ordenamiento Topologico es una secuencia lineal de todos los vertices de un DAG tal que, para toda arista dirigida u -> v, el vertice u aparece estrictamente antes que v.

- _Condicion necesaria y suficiente:_
  Existe unicamente si el grafo es un DAG (si hay un ciclo, no existe orden topologico).

- _No unicidad:_
  Un mismo DAG puede admitir multiples ordenamientos topologicos validos.

### Algoritmo de Kahn (Basado en Grados de Entrada y Cola) -- O(|V| + |E|)

1. Calcular el grado de entrada inG[v] de cada vertice.

2. Encolar todos los vertices con inG[v] == 0 (sin prerequisitos pendientes).

3. Mientras la cola no este vacia; extraer u, añadirlo al resultado, restar 1 al inG[v] de cada vecino saliente v de u, y si inG[v] llega a 0, encolar v.

4. _Deteccion de ciclos:_
   Si al vaciarce la cola el resultado contiene menos de |V| vertices, el digrafo posee un ciclo dirigido.
