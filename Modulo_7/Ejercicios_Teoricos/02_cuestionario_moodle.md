# Cuestionario Tipo Moodle — Módulo 7: Teoría y Algoritmos de Grafos

**Asignatura:** Algoritmos y Estructuras de Datos (AyED)  
**Institución:** FCEFyN — UNC (Estilo FCEFyN Virtual)  
**Modalidad:** 10 preguntas de opción múltiple (4 incisos `a, b, c, d`)

---

> **Instrucciones:** Marcá con una `x` la casilla `[ ]` correspondiente a la única opción correcta en cada pregunta y escribí una justificación breve debajo. Para corregir tu intento y consultar la retroalimentación técnica, compilá y ejecutá `simulador_examen_m7.cpp`.

---

### Pregunta 1 (Modelo Parcial 2 FCEFyN)
¿Cuáles son los dos componentes fundamentales que definen formalmente una estructura de grafo `G = (V, E)`?

- [ ] a) Cabeza y Cola.
- [ ] b) Niveles y Hojas.
- [ ] c) Vértices (o Nodos) y Aristas (o Arcos).
- [ ] d) Claves y Valores.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 2 (Representación en Memoria)
Si se modela una red logística muy dispersa (`|E| << |V|^2`) con miles de depósitos y se necesita iterar frecuentemente sobre los vecinos de cada nodo, ¿qué representación es la más eficiente en memoria y recorrido, y cuál es su costo espacial?

- [ ] a) Lista de Adyacencia, con complejidad espacial `O(|V| + |E|)`.
- [ ] b) Matriz de Adyacencia, con complejidad espacial `O(|V|^2)`.
- [ ] c) Lista simplemente enlazada global de aristas, con complejidad espacial `O(|V|^2)`.
- [ ] d) Pila estática de vértices adyacentes, con complejidad espacial `O(|V|)`.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 3 (BFS — Camino Mínimo No Ponderado)
En un grafo no ponderado (todas las aristas tienen costo 1), ¿qué algoritmo garantiza encontrar el camino con la menor cantidad de aristas desde un origen `s` hacia cualquier otro nodo alcanzable y qué estructura auxiliar utiliza?

- [ ] a) DFS (Búsqueda en Profundidad) con una pila LIFO.
- [ ] b) Algoritmo de Prim con conjuntos disjuntos (Union-Find).
- [ ] c) Algoritmo de Kahn con vector de grados de entrada.
- [ ] d) BFS (Búsqueda en Anchura) con una cola FIFO.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 4 (Detección de Ciclos en No Dirigidos)
Al aplicar DFS recursivo para detectar si un grafo no dirigido tiene al menos un ciclo (`dfsCiclo(u, padre, vis)`), ¿qué condición exacta confirma la existencia de un ciclo al inspeccionar un vecino `v` de `u`?

- [ ] a) `vis[v] == true && v == padre`
- [ ] b) `vis[v] == true && v != padre`
- [ ] c) `adj[u].empty()`
- [ ] d) `grado(u) > 2`

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 5 (DAGs y Ordenamiento Topológico)
¿Cuál es la condición indispensable para que un grafo dirigido admita un Ordenamiento Topológico válido (por ejemplo, mediante el algoritmo de Kahn)?

- [ ] a) Debe ser no dirigido y conexo.
- [ ] b) Debe tener pesos no negativos en todas sus aristas.
- [ ] c) Debe ser un Grafo Dirigido Acíclico (DAG).
- [ ] d) Todos sus vértices deben tener grado par.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 6 (Árbol de Expansión Mínima — Kruskal)
¿Qué estructura de datos auxiliar utiliza el algoritmo de Kruskal para comprobar eficientemente en tiempo casi constante si agregar una arista `(u, v)` formaría un ciclo?

- [ ] a) Conjuntos Disjuntos (Union-Find).
- [ ] b) Cola FIFO.
- [ ] c) Tabla Hash abierta.
- [ ] d) Matriz de distancias.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 7 (Restricción de Dijkstra)
¿En cuál de las siguientes situaciones el algoritmo de Dijkstra NO garantiza encontrar el camino más corto correcto?

- [ ] a) Cuando el grafo es dirigido.
- [ ] b) Cuando el grafo contiene aristas con pesos negativos.
- [ ] c) Cuando el grafo tiene ciclos de peso positivo.
- [ ] d) Cuando el grafo se representa con listas de adyacencia.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 8 (Bellman-Ford vs. Floyd-Warshall)
¿Qué algoritmo resuelve el problema de caminos mínimos entre todos los pares de vértices mediante Programación Dinámica en `O(|V|^3)` tiempo y `O(|V|^2)` espacio?

- [ ] a) Dijkstra.
- [ ] b) Bellman-Ford.
- [ ] c) Prim.
- [ ] d) Floyd-Warshall.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 9 (Euler vs. Hamilton)
Respecto a un grafo no dirigido conexo, ¿cuál de las siguientes afirmaciones sobre circuitos eulerianos y ciclos hamiltonianos es VERDADERA?

- [ ] a) Un circuito euleriano recorre cada vértice exactamente una vez y determinar su existencia es NP-Completo; un ciclo hamiltoniano existe si y solo si todos los vértices tienen grado par.
- [ ] b) Un circuito euleriano existe únicamente en grafos completos, mientras que todo grafo conexo con todos sus vértices de grado par tiene necesariamente un ciclo hamiltoniano.
- [ ] c) Un circuito euleriano recorre cada arista exactamente una vez y existe si y solo si todos los vértices tienen grado par; determinar si existe un ciclo hamiltoniano es un problema NP-Completo.
- [ ] d) Tanto la existencia de un circuito euleriano como la de un ciclo hamiltoniano pueden decidirse en tiempo lineal `O(|V| + |E|)` verificando únicamente los grados de los vértices.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 10 (Aproximación del TSP)
Para que la heurística MST + DFS (2-aproximación) sobre el Problema del Viajante garantice una solución de costo a lo sumo el doble del óptimo en tiempo `O(n^2)`, ¿qué propiedad deben satisfacer las distancias entre ciudades?

- [ ] a) Pesos todos iguales en todas las aristas.
- [ ] b) Desigualdad triangular.
- [ ] c) Grafo bipartito.
- [ ] d) Ausencia de ciclos en el grafo de distancias.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]
