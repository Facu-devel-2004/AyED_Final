# Arboles de Expansion Minima (MST)

Dado un grafo conexo, no dirigido y ponderado G = (V, E), un Arbol de Expansion Minima es un subgrafo T = (V, E´) que cumple 4 propiedades:

1. Es conexo y aciclico (un arbol).

2. Contiene todos los |V| vertices de G.

3. Tiene exactamente |V| - 1 aristas.

4. Minimiza la suma total de todos los pesos de sus aristas.

- _Unicidad:_
  Si todos los pesos de las aristas son estrictamentes distintos, el MST es unico; si hay pesos repetidos, pueden existir varios MST con el mismi peso minimo total.

- _Pesos Negativos:_
  Tanto Prim como Kruskal funcionan correctamente incluso si existen aristas con peso negativo (a diferencia de Dijkstra).

## Algoritmo de Prim

Hace crecer un unico arbol conexo desde un vertice inicial arbitrario. Mantiene el conjunto S de nodos incorporados y V \ S de pendientes; en cada paso selecciona la arista de menor peso (u, v) que conecta un nodo de S con uno de V \ S e incorpora v a S.

- _Complejidad:_
  O(|E| . log |V|) usando Min-Heap (o O(|V|^2)) con matriz de adyacencia/arreglos.

## Algoritmo de Kruskal

Trabaja inicialmente con un bosque de |V| arboles individualmente y los va fusionando:

1. Ordena todas las aristas de E en orden ascendente de peso.

2. Recorre las aristas ordenadas; si los extremos pertenecen a componentes distintas, añade la arista al MST y une ambas componentes; si ya estan en la misma componente, la descarta para evitar ciclos.

3. Finaliza al seleccionar |V| - 1 aristas.

- _Estructura Clave:_
  Conjuntos Disjuntos con comprension de caminos y union por rango (O(a(V)) amortizando por consulta/union), logrando una complejidad total de O(|E| . log |E|) dominada por el ordenamiento inicial.
