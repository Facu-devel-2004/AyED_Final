# Evaluación Teórica — Módulo 7: Teoría y Algoritmos de Grafos

**Asignatura:** Algoritmos y Estructuras de Datos (AyED)  
**Institución:** Facultad de Ciencias Exactas, Físicas y Naturales (FCEFyN) — Universidad Nacional de Córdoba (UNC)  
**Modalidad:** Preparación para Examen Final Libre — Desarrollo Conceptual y Trazas Manuales

---

> **Instrucciones:** Completá cada consigna en los bloques marcados con `> [TODO: Tu respuesta y justificación]` y rellená todas las tablas comparativas y de traza paso a paso. Fundamentá cada respuesta con rigor formal y notación asintótica cuando corresponda.

---

## Consigna 1: Terminología, Conectividad y Representación (Matriz vs. Lista de Adyacencia)

### 1.1 Definición formal y conceptos estructurales
Define formalmente un grafo `G = (V, E)` y explica con precisión las diferencias entre:
- **(a)** Grafo no dirigido vs. grafo dirigido (incluyendo los conceptos de grado, grado de entrada `inG` y grado de salida `outG`).
- **(b)** Grafo fuertemente conexo vs. grafo débilmente conexo.
- **(c)** Qué es un **punto de articulación**.

> [TODO: Tu respuesta y justificación]

### 1.2 Propiedades de las representaciones en memoria
- En un grafo **dirigido**, ¿qué vértices almacena exactamente la lista de adyacencia del nodo `u`?
- ¿Qué propiedad geométrica tiene la **Matriz de Adyacencia** en un grafo **no dirigido**?

> [TODO: Tu respuesta y justificación]

### 1.3 Tabla comparativa: Matriz de Adyacencia vs. Lista de Adyacencia
Completa la siguiente tabla comparativa expresando los costos en función de `|V|` y `|E|` (o del grado del vértice `u` cuando corresponda):

| Criterio | Matriz de Adyacencia | Lista de Adyacencia |
| --- | --- | --- |
| Consumo de memoria | | |
| Costo de consultar si existe la arista `(u, v)` | | |
| Costo de iterar los vecinos de `u` | | |
| Costo de insertar / eliminar una arista | | |
| Densidad de grafo en la que conviene | | |

> [TODO: Tu respuesta y justificación]

---

## Consigna 2: Recorridos (BFS vs. DFS), Detección de Ciclos y Ordenamiento Topológico (Kahn)

### 2.1 Comparación entre BFS y DFS
Compara **BFS** (Búsqueda en Anchura) y **DFS** (Búsqueda en Profundidad) completando la tabla (asumiendo representación mediante listas de adyacencia) y enumerando **3 escenarios concretos** donde conviene BFS y **3 escenarios concretos** donde conviene DFS.

| Aspecto | BFS | DFS |
| --- | --- | --- |
| Estructura de datos auxiliar | | |
| Complejidad temporal | | |
| Complejidad espacial | | |

> [TODO: Tu respuesta y justificación]

### 2.2 Detección de ciclos con DFS en grafos no dirigidos
Explica los **2 errores críticos** que deben evitarse al implementar `tieneCiclo()` con DFS en un grafo **no dirigido** posiblemente disconexo:
1. El control de `v != padre`.
2. El recorrido sobre todas las componentes conexas.

Detalla exactamente qué falla ocurre en cada caso si se omite dicho control.

> [TODO: Tu respuesta y justificación]

### 2.3 DAGs y Ordenamiento Topológico
Define qué es un **DAG** y justifica por qué el **Ordenamiento Topológico** solo existe en DAGs.

> [TODO: Tu respuesta y justificación]

### 2.4 Traza de cátedra: Algoritmo de Kahn
Dado el dígrafo sobre el conjunto de vértices `V = {A, B, C, D, E}` con las siguientes aristas dirigidas:

```text
A -> B    A -> C    A -> D
B -> C    B -> D
C -> D
D -> E
```

1. Calcula los grados de entrada iniciales `inG[v]` para cada vértice:

| Vértice `v` | `A` | `B` | `C` | `D` | `E` |
| --- | :---: | :---: | :---: | :---: | :---: |
| `inG[v]` inicial | | | | | |

2. Simula paso a paso la cola y el vector de salida:

| Paso | Nodo extraído de la cola | Estado de la cola (tras actualizar) | Vector `inG` actualizado `(A, B, C, D, E)` | Vector de salida |
| :---: | :---: | --- | --- | --- |
| Inicial | | | | |
| 1 | | | | |
| 2 | | | | |
| 3 | | | | |
| 4 | | | | |
| 5 | | | | |

3. Explica cómo detecta el algoritmo de Kahn la presencia de un ciclo dirigido.

> [TODO: Tu respuesta y justificación]

---

## Consigna 3: Árboles de Expansión Mínima (MST): Prim vs. Kruskal

### 3.1 Propiedades del MST, unicidad y pesos negativos
- Enumera las **4 propiedades** que definen un Árbol de Expansión Mínima (MST).
- Enuncia el **teorema de unicidad** respecto a los pesos de las aristas.
- ¿Funcionan los algoritmos de **Prim** y **Kruskal** si existen aristas con peso negativo? Justifica tu respuesta.

> [TODO: Tu respuesta y justificación]

### 3.2 Paradigma voraz y complejidades: Prim vs. Kruskal
Contrasta el paradigma voraz de **Prim** (centrado en vértices) frente al de **Kruskal** (centrado en aristas + estructura *Union-Find*), indicando las complejidades temporales de ambos algoritmos.

> [TODO: Tu respuesta y justificación]

### 3.3 Traza de Prim (grafo de clase)
Considere el grafo **no dirigido** ponderado con vértices `V = {0, 1, 2, 3, 4, 5}` y aristas:

```text
(0, 1): 6    (0, 2): 1    (0, 3): 5
(1, 2): 5    (1, 4): 3
(2, 3): 5    (2, 4): 6    (2, 5): 4
(3, 5): 2
(4, 5): 5
```

Partiendo del vértice `0`, completa paso a paso qué arista se agrega al MST, cómo crece el conjunto `S` y el costo acumulado:

| Paso | Arista agregada `(u, v)` | Peso | Conjunto `S` | Costo acumulado |
| :---: | :---: | :---: | --- | :---: |
| Inicial | | | | |
| 1 | | | | |
| 2 | | | | |
| 3 | | | | |
| 4 | | | | |
| 5 | | | | |

Indica el conjunto final de aristas del MST y el costo total final.

> [TODO: Tu respuesta y justificación]

### 3.4 Traza de Kruskal (grafo de clase)
Considere el grafo **no dirigido** ponderado con vértices `V = {A, B, C, D}` y aristas:

```text
(A - B): 1
(B - C): 2
(A - C): 3
(B - D): 4
(C - D): 5
```

Muestra arista por arista cuáles se aceptan, cuál se descarta por formar ciclo, las componentes conexas y el costo acumulado:

| Paso | Arista evaluada | Peso | Decisión (Aceptada / Descartada y motivo) | Componentes conexas | Costo acumulado |
| :---: | :---: | :---: | --- | --- | :---: |
| 1 | | | | | |
| 2 | | | | | |
| 3 | | | | | |
| 4 | | | | | |
| 5 | | | | | |

Indica las aristas finales del MST y el costo total.

> [TODO: Tu respuesta y justificación]

---

## Consigna 4: Caminos Más Cortos (Dijkstra, Bellman-Ford, Floyd-Warshall), Warshall y Redes de Flujo

### 4.1 Relajación de aristas, Dijkstra y Bellman-Ford
- Explica la operación de **relajación de aristas**.
- Justifica rigurosamente por qué **Dijkstra** falla si existen pesos negativos.
- Explica por qué **Bellman-Ford** admite pesos negativos y cómo detecta ciclos negativos (indica cuántas pasadas hace Bellman-Ford y por qué).

> [TODO: Tu respuesta y justificación]

### 4.2 Traza de Dijkstra (grafo de clase)
Considere el grafo **dirigido** ponderado con vértices `V = {0, 1, 2, 3, 4}`, vértice de origen `s = 0` y aristas dirigidas:

```text
(0 -> 1): 10    (0 -> 3): 30    (0 -> 4): 100
(1 -> 2): 50
(3 -> 2): 20    (3 -> 4): 60
(2 -> 4): 10
```

1. Completa paso a paso la tabla de distancias `d[v]`:

| Paso | Nodo `u` seleccionado | Conjunto visitado `S` | `d[0]` | `d[1]` | `d[2]` | `d[3]` | `d[4]` |
| :---: | :---: | --- | :---: | :---: | :---: | :---: | :---: |
| Inicial | | | | | | | |
| 1 | | | | | | | |
| 2 | | | | | | | |
| 3 | | | | | | | |
| 4 | | | | | | | |
| 5 | | | | | | | |

2. Completa paso a paso la tabla de predecesores `p[v]`:

| Paso | Nodo `u` seleccionado | `p[0]` | `p[1]` | `p[2]` | `p[3]` | `p[4]` |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| Inicial | | | | | | |
| 1 | | | | | | |
| 2 | | | | | | |
| 3 | | | | | | |
| 4 | | | | | | |
| 5 | | | | | | |

3. Reconstruye el camino más corto de `0` a `4` con su costo total.

> [TODO: Tu respuesta y justificación]

### 4.3 Warshall y Floyd-Warshall (Programación Dinámica)
- Escribe las ecuaciones de recurrencia de Programación Dinámica de **Warshall** (Clausura Transitiva) y de **Floyd-Warshall** (Caminos Mínimos Todos a Todos).
- Indica sus complejidades en tiempo y espacio.
- Explica por qué el índice `k` debe ir obligatoriamente en el ciclo más externo.

> [TODO: Tu respuesta y justificación]

### 4.4 Redes de Flujo
Describe brevemente los elementos que definen una **Red de Flujo** (capacidades, fuente, sumidero y conservación de flujo).

> [TODO: Tu respuesta y justificación]

---

## Consigna 5: Eulerianos, Hamiltonianos, TSP y Matriz Integral

### 5.1 Problema Euleriano vs. Problema Hamiltoniano
Contrasta el problema **Euleriano** (aristas) frente al **Hamiltoniano** (vértices) en cuanto a:
- Definición.
- Existencia de criterio local.
- Complejidad computacional.

> [TODO: Tu respuesta y justificación]

### 5.2 Condiciones Eulerianas y Algoritmo de Hierholzer
Completa la tabla con las condiciones necesarias y suficientes para la existencia de un **Circuito Euleriano** y un **Camino Euleriano**, y resume cómo opera el **Algoritmo de Hierholzer** en `O(E)`.

| Tipo de grafo | Circuito Euleriano | Camino Euleriano |
| --- | --- | --- |
| Grafo no dirigido conexo | | |
| Dígrafo fuertemente conexo | | |

> [TODO: Tu respuesta y justificación]

### 5.3 Problema del Viajante (TSP)
Para el **Problema del Viajante (TSP)**:
- Indica la cantidad de rutas en un grafo completo de `n` ciudades.
- Compara los enfoques exactos (**Backtracking** `O(n!)`, **Held-Karp** `O(n^2 2^n)`, **Branch & Bound**) frente a las heurísticas polinomiales (**Vecino Más Cercano** y **2-Aproximación por MST + DFS**).
- Señala qué propiedad métrica exige la 2-Aproximación por MST + DFS para garantizar `Costo <= 2 * Óptimo`.

> [TODO: Tu respuesta y justificación]

### 5.4 Matriz Integral de Algoritmos del Módulo 7
Completa la matriz resumen integradora del módulo:

| Algoritmo | Problema que resuelve | Requisitos / Restricciones del grafo | Complejidad temporal | Estructura / Paradigma |
| --- | --- | --- | --- | --- |
| BFS | | | | |
| DFS | | | | |
| Kahn | | | | |
| Prim | | | | |
| Kruskal | | | | |
| Dijkstra | | | | |
| Bellman-Ford | | | | |
| Floyd-Warshall | | | | |
| Warshall | | | | |
| Hierholzer | | | | |

> [TODO: Tu respuesta y justificación]
