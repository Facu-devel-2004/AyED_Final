# Cuestionario Tipo Examen — Estilo FCEFyN Virtual
## Algoritmos y Estructuras de Datos — Módulo 5: Estructuras No Lineales Jerárquicas (Árboles)

> **Instrucciones:** Marcá la única opción correcta en cada pregunta colocando una `x` dentro de la casilla correspondiente (`[x]`) y redactá una justificación técnica breve debajo de cada inciso. Podés verificar tu puntaje y la revisión detallada compilando y ejecutando `simulador_examen_m5.cpp`.

---

### Pregunta 1 (Modelo Parcial 2 FCEFyN — Recorridos en ABB)
¿Qué recorrido de un Árbol Binario de Búsqueda (ABB / BST) garantiza que todos los nodos se visiten en orden estrictamente ascendente?

- [ ] **a)** Pre-orden (`Raíz → Izquierdo → Derecho`).
- [ ] **b)** In-orden (`Izquierdo → Raíz → Derecho`).
- [ ] **c)** Post-orden (`Izquierdo → Derecho → Raíz`).
- [ ] **d)** Recorrido por niveles (BFS, mediante cola).

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 2 (Modelo Parcial 2 FCEFyN — Eliminación en ABB)
Al eliminar un nodo que tiene **dos hijos** en un Árbol Binario de Búsqueda (ABB), ¿cuál es la estrategia correcta para mantener la propiedad del árbol?

- [ ] **a)** Reemplazar el nodo eliminado directamente por su hijo izquierdo y enlazar el subárbol derecho como hijo de la raíz principal.
- [ ] **b)** Liberar ambos subárboles hijos en posorden y reinsertar todas sus claves desde cero en el árbol.
- [ ] **c)** Reemplazar su valor por su sucesor inorden (menor del subárbol derecho) o predecesor inorden (mayor del subárbol izquierdo) y eliminar ese nodo reemplazante, que tendrá a lo sumo 1 hijo.
- [ ] **d)** Intercambiar el nodo a eliminar con una hoja cualquiera del último nivel y liberar posteriormente esa hoja.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 3 (Modelo Parcial 2 FCEFyN — Complejidad en Árbol AVL)
¿Cuál es la complejidad temporal de las operaciones de buscar, insertar y eliminar en un **Árbol AVL** con $N$ nodos en el peor caso?

- [ ] **a)** $\mathcal{O}(\log N)$, porque el invariante del factor de balance mantiene la altura acotada logarítmicamente en todo momento.
- [ ] **b)** $\mathcal{O}(N)$, porque al recibir claves en orden creciente el árbol degenera en una lista enlazada lineal.
- [ ] **c)** $\mathcal{O}(N \log N)$, porque cada actualización obliga a recorrer y reordenar por completo todos los subárboles.
- [ ] **d)** $\mathcal{O}(1)$, porque las rotaciones permiten acceder directamente a cualquier clave sin descender desde la raíz.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 4 (Modelo Examen Final ARK-Systems — Max-Heap y Prioridad)
En el sistema de despacho de **ARK-Systems**, si se requiere extraer siempre el paquete de mayor prioridad en tiempo $\mathcal{O}(\log n)$, ¿por qué un **Max-Heap** es la estructura más adecuada?

- [ ] **a)** Porque mantiene todos los paquetes completamente ordenados en un arreglo contiguo permitiendo acceso binario en $\mathcal{O}(1)$.
- [ ] **b)** Porque ubica los paquetes de mayor prioridad en las hojas extremas derechas evitando reorganizar el árbol al extraer.
- [ ] **c)** Porque aplica rotaciones dobles en cada inserción para conservar factores de balance iguales a cero en todos los nodos.
- [ ] **d)** Porque mantiene siempre el máximo en la raíz permitiendo acceso en $\mathcal{O}(1)$ y reestructuración tras la extracción en $\mathcal{O}(\log n)$ sin búsquedas adicionales.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 5 (Modelo Examen Final ARK-Systems — Árbol vs. Grafo)
En la arquitectura de **ARK-Systems**, ¿cuál es la razón estructural fundamental por la cual se utiliza un **árbol** para clasificar la prioridad histórica y un **grafo** para representar rutas entre depósitos?

- [ ] **a)** Porque un árbol solo admite claves enteras sin duplicados, mientras que un grafo permite pesos decimales y nombres textuales.
- [ ] **b)** Porque un árbol exige obligatoriamente que todo nodo interno tenga exactamente dos hijos, mientras que un grafo solo permite conexiones unidireccionales.
- [ ] **c)** Porque un árbol impone una jerarquía donde cada nodo (salvo la raíz) tiene un único padre evitando ciclos, mientras que un grafo permite múltiples rutas y ciclos naturales.
- [ ] **d)** Porque en un árbol no existen caminos entre nodos de distintos niveles, mientras que un grafo conecta todos los vértices desde una única raíz obligatoria.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 6 (Modelo Simulacro Parcial 2 — Agenda Quirúrgica)
¿Qué estructura de datos es la más adecuada para representar la agenda de operaciones quirúrgicas de un hospital donde siempre debe accederse rápidamente a la intervención más urgente o cercana en el tiempo?

- [ ] **a)** Cola de prioridad (*Priority Queue*), porque garantiza acceso rápido al elemento de mayor urgencia y reorganización eficiente ante nuevas inserciones o atenciones.
- [ ] **b)** Pila (*Stack*), porque atiende siempre la última cirugía cargada bajo política LIFO independientemente de su urgencia.
- [ ] **c)** Lista simplemente enlazada desordenada, porque localiza y extrae la cirugía más urgente en $\mathcal{O}(1)$ consultando únicamente la cabeza.
- [ ] **d)** Cola circular (*Queue* FIFO), porque despacha las cirugías estrictamente por orden de llegada sin reordenar emergencias.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 7 (Tipos de Árboles Binarios — Almacenamiento en Arreglo)
¿Qué propiedad estructural debe cumplir un árbol binario para poder almacenarse de forma compacta en un arreglo sin desperdiciar celdas vacías ni utilizar punteros (como hace un Heap)?

- [ ] **a)** Ser un árbol binario **lleno** (*Full*): cada nodo tiene exactamente 0 o 2 hijos, aunque sus ramas alcancen profundidades muy distintas.
- [ ] **b)** Ser un árbol binario **degenerado**: cada nodo interno posee un único hijo formando una cadena secuencial sin ramificaciones.
- [ ] **c)** Ser un árbol binario de búsqueda **estricto**: todo valor del subárbol izquierdo es menor y todo valor del derecho es mayor que la raíz.
- [ ] **d)** Ser un árbol binario **completo** (*Complete*): todos los niveles llenos salvo quizá el último, con nodos cargados lo más a la izquierda posible.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 8 (Rotaciones AVL — Secuencia `50, 60, 55`)
Al insertar las claves `50`, `60` y `55` (en ese orden) en un **Árbol AVL** inicialmente vacío, ¿qué tipo de desbalance se produce y qué nodo queda finalmente en la raíz?

- [ ] **a)** Caso Izq-Izq (LL); se aplica una rotación simple a la derecha y la nueva raíz pasa a ser `50`.
- [ ] **b)** Caso Der-Izq (RL); se aplica una rotación doble Der-Izq y la nueva raíz pasa a ser `55`.
- [ ] **c)** Caso Der-Der (RR); se aplica una rotación simple a la izquierda y la nueva raíz pasa a ser `60`.
- [ ] **d)** Caso Izq-Der (LR); se aplica una rotación doble Izq-Der y la nueva raíz pasa a ser `50`.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 9 (Comparación de Árboles Balanceados — Localidad Temporal)
¿Qué árbol binario de búsqueda **NO** almacena factores de balance ni bits de color en sus nodos, tiene un peor caso de $\mathcal{O}(n)$ para una operación individual pero complejidad **amortizada** $\mathcal{O}(\log n)$, y destaca por aprovechar la **localidad temporal**?

- [ ] **a)** Árbol AVL, porque prescinde de factores de balance reequilibrando aleatoriamente solo en consultas repetidas.
- [ ] **b)** Árbol Rojo-Negro, porque emplea únicamente bits de color y mueve el nodo buscado a la raíz en $\mathcal{O}(1)$ tras cada consulta.
- [ ] **c)** Árbol Splay, porque tras cada acceso lleva el nodo consultado hacia la raíz mediante pasos *zig*, *zig-zig* y *zig-zag*.
- [ ] **d)** Árbol B+, porque mantiene sus claves únicamente en las hojas y reconstruye la raíz en $\mathcal{O}(n)$ luego de cada búsqueda.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 10 (Árboles B vs. B+ — Consultas de Rango)
¿Por qué los motores de bases de datos utilizan **Árboles B+** en lugar de Árboles B clásicos para índices que responden consultas de rango (por ejemplo, `WHERE edad BETWEEN 20 AND 30`)?

- [ ] **a)** Porque en un Árbol B+ todos los datos residen en las hojas y estas están enlazadas secuencialmente formando una lista enlazada.
- [ ] **b)** Porque en un Árbol B+ cada nodo tiene como máximo dos hijos, evitando las divisiones de nodos al insertar en disco.
- [ ] **c)** Porque un Árbol B+ guarda los registros completos en la raíz y nodos internos para resolver cualquier rango en nivel 0.
- [ ] **d)** Porque un Árbol B+ reemplaza el orden de las claves por direccionamiento hash directo dentro de cada hoja.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]
