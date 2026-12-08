# Cuestionario Tipo Examen — Estilo FCEFyN Virtual
## Algoritmos y Estructuras de Datos — Módulo 6: Búsqueda, Tablas Hash, Conjuntos, Diccionarios y Bitsets

> **Instrucciones:** Marcá la única opción correcta en cada pregunta colocando una `x` dentro de la casilla correspondiente (`[x]`) y redactá una justificación técnica breve debajo de cada inciso. Podés verificar tu puntaje y la revisión detallada compilando y ejecutando `simulador_examen_m6.cpp`.

---

### Pregunta 1 (Modelo Examen FCEFyN — Función Hash)
¿Cuál de las siguientes afirmaciones describe mejor el concepto de **"función hash"** en el contexto de una tabla hash?

- [ ] **a)** Un algoritmo de ordenamiento que reorganiza las claves de un arreglo antes de buscarlas.
- [ ] **b)** Una función que convierte una clave de entrada en un índice o posición dentro del arreglo de la tabla hash.
- [ ] **c)** Una regla matemática que garantiza la inexistencia total de colisiones para cualquier conjunto posible de claves.
- [ ] **d)** Un método de compresión sin pérdida que reduce el tamaño en bytes de cada registro almacenado.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 2 (Modelo Examen FCEFyN — Ventaja Principal de Tabla Hash)
¿Cuál es la principal ventaja de utilizar una **Tabla Hash** para operaciones de búsqueda, inserción y borrado?

- [ ] **a)** Permite recuperar todos los elementos almacenados en orden estrictamente ascendente sin costo adicional.
- [ ] **b)** Es la estructura óptima para hallar el elemento mínimo y el máximo en tiempo $\mathcal{O}(1)$.
- [ ] **c)** Ofrece una complejidad temporal promedio de $\mathcal{O}(1)$ para las operaciones de búsqueda, inserción y borrado.
- [ ] **d)** Utiliza siempre menos memoria que un arreglo contiguo al prescindir de espacio libre entre claves.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 3 (Búsqueda Binaria — Prerrequisitos Estructurales)
¿Qué prerrequisitos estructurales exige obligatoriamente la **Búsqueda Binaria** para garantizar un tiempo de ejecución $\mathcal{O}(\log n)$?

- [ ] **a)** Datos ordenados y acceso aleatorio en tiempo $\mathcal{O}(1)$ (como en un arreglo contiguo o `vector`).
- [ ] **b)** Una lista simplemente enlazada con sus nodos ordenados, sin necesidad de acceso directo por índice.
- [ ] **c)** Una tabla hash con factor de carga estrictamente menor a `0.5` y función de dispersión uniforme.
- [ ] **d)** Que los valores numéricos almacenados sigan una distribución uniforme en todo el rango de claves.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 4 (Búsqueda por Interpolación — Complejidad Temporal)
¿Cuál es la complejidad temporal en **caso promedio** y en el **peor caso** de la **Búsqueda por Interpolación**?

- [ ] **a)** $\mathcal{O}(\log n)$ en caso promedio y $\mathcal{O}(\log n)$ en el peor caso, independientemente de la distribución.
- [ ] **b)** $\mathcal{O}(1)$ en caso promedio y $\mathcal{O}(\log n)$ en el peor caso cuando la clave está en un extremo.
- [ ] **c)** $\mathcal{O}(\log n)$ en caso promedio y $\mathcal{O}(n \log n)$ en el peor caso por el cálculo de la fórmula.
- [ ] **d)** $\mathcal{O}(\log(\log n))$ en caso promedio con datos uniformemente distribuidos, y $\mathcal{O}(n)$ en el peor caso con distribución muy asimétrica.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 5 (Diseño de Tabla Hash — Factor de Carga en Dispersión Cerrada)
En una tabla hash con **dispersión cerrada (direccionamiento abierto)**, ¿cuál es el límite crítico recomendado para el factor de carga $\lambda = N / M$ y por qué?

- [ ] **a)** $\lambda \le 1.0$, porque mientras exista al menos una celda libre la cantidad de sondeos permanece constante en $\mathcal{O}(1)$.
- [ ] **b)** $\lambda < 0.5$, porque el número esperado de intentos crece aproximadamente como $1 / (1 - \lambda)$ y se dispara al acercarse a `1`.
- [ ] **c)** $\lambda > 1.5$, porque al almacenar múltiples claves por cubeta se aprovecha mejor la localidad de caché.
- [ ] **d)** $\lambda = 0.95$, ya que es el umbral en el que el doble hashing elimina por completo el agrupamiento primario y secundario.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 6 (Resolución de Colisiones — Exploración Lineal)
¿Qué fenómeno patológico degrada el rendimiento de la **Exploración Lineal** (`(h(k) + i) % M`) cuando la tabla comienza a poblarse?

- [ ] **a)** Desbordamiento de la pila de llamadas (*stack overflow*) al encadenar punteros recursivamente.
- [ ] **b)** Incapacidad de visitar todas las celdas de la tabla cuando el tamaño `M` es un número primo.
- [ ] **c)** Agrupamiento primario (*Primary Clustering*), formando bloques contiguos de celdas ocupadas que alargan las cadenas de sondeo.
- [ ] **d)** Sobrescritura automática del valor `h(k)` de las claves ya insertadas en caso de colisión.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 7 (Borrado en Dispersión Cerrada — Marca Lógica / Tumba)
¿Por qué al eliminar una clave en una tabla hash con **direccionamiento abierto** se utiliza una marca lógica de borrado (*tumba* / `DELETED`) en lugar de marcar la celda como `VACIO`?

- [ ] **a)** Para no cortar prematuramente las cadenas de sondeo de otras claves que colisionaron previamente y se almacenaron más adelante.
- [ ] **b)** Para impedir de forma definitiva que futuras inserciones vuelvan a reutilizar esa posición de memoria.
- [ ] **c)** Para evitar una doble liberación de memoria dinámica (`double free`) en las listas enlazadas de cada cubeta.
- [ ] **d)** Para conservar el orden alfabético de las claves en la tabla sin necesidad de ejecutar un *rehashing*.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 8 (Contenedores Asociativos STL — Consultas por Rango y Orden)
Si necesitas almacenar claves únicas realizando búsquedas rápidas, inserciones frecuentes y además necesitas realizar **consultas por rango** (`[k1, k2]`) o recorrer las claves en **orden ascendente**, ¿qué estructura es la más adecuada?

- [ ] **a)** `unordered_set` (implementado sobre Tabla Hash).
- [ ] **b)** Lista simplemente enlazada no ordenada.
- [ ] **c)** `stack` (pila LIFO sobre `deque`).
- [ ] **d)** `set` (implementado sobre Árbol Rojo-Negro balanceado).

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 9 (Bitsets — Operaciones Bitwise)
Dados dos `bitset<8>` que representan conjuntos `A` y `B`, ¿qué expresión calcula la **diferencia de conjuntos** `A - B` (elementos que pertenecen a `A` pero NO a `B`)?

- [ ] **a)** `A | (~B)`
- [ ] **b)** `A & (~B)`
- [ ] **c)** `A ^ B`
- [ ] **d)** `~(A & B)`

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 10 (Métodos de `bitset<N>` en C++)
¿Qué método de la clase `bitset<N>` devuelve la **cardinalidad** del conjunto (cantidad de bits encendidos en `1`) y cuál verifica si un bit está encendido realizando **comprobación de rango** (`out_of_range`)?

- [ ] **a)** `size()` para la cardinalidad y `operator[]` para verificación con comprobación de rango (`out_of_range`).
- [ ] **b)** `all()` para la cardinalidad y `flip(k)` para verificación con comprobación de rango (`out_of_range`).
- [ ] **c)** `count()` para la cardinalidad y `test(k)` para verificación con comprobación de rango (`out_of_range`).
- [ ] **d)** `any()` para la cardinalidad y `reset(k)` para verificación con comprobación de rango (`out_of_range`).

**Justificación breve:**
> [TODO: Tu respuesta y justificación]
