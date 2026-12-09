# Fundamentos, Definicioin Formal y Terminologia

Un grafo se define formalmente como un par ordenado G = (V, E) donde:

- V(Vertices o Nodos): Conjunto finito y no vacio de entidades.

- E(Aristas o Arcos): Conjunto finito de conexiones entre pares de vertices.

### Clasificacion y propiedades fundamentales

- _Grafo No Dirigido:_
  Las aristas son pares no ordenados {u, v} (relacion simetrica o bidireccional). El grado G(v) es la cantidad de aristas incidentes en v.

- _Grafo Dirigido:_
  Las aristas son pares ordenados (u, v) con direccion desde el origen u hacia el destino v. Se distinguen el grado de entrada inG(v) (arcos que llegan a v), el grado de salida outG(v) (arcos que salen de v) y el grado total G(v) = inG(v) + outG(v).

- _Grafo Ponderado:_
  Cada arista tiene asociado un peso numerico w(u, v) que modela costo, distancia, energia o capacidad.

- _Vertices Adyacentes:_
  Par de nodos unidos directamente por una arista.

- _Camino (Path) y Ciclo:_
  Un camino es una secuencia de vertices donde cada par consecutivo es adyacente; un ciclo es un camino simple cerrado (v0 = vk, con almenos 3 aristas en grafos no dirigidos simples).

- _Grafo Completo:_
  Posee una arista entre absolutamente todo par de vertices.

- _Conectividad:_
  - Conexo:
    Existe al menos un camino entre cualquier par de verticces.

  - Fuertemente Conexo:
    Existe camino dirigido de u a v y de v a u para todo par de vertices.

  - Debilmente Conexo:
    Al ignorar las direcciones de sus arcos, el grafo no dirigido resultante es conexo.

- _Puntos de Articulacion:_
  Es un grafo conexo, son los vertices cua eliminacion divide al grafo en dos o mas componentes conexas.
