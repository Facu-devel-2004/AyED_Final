# Examen Final Libre — Algoritmos y Estructuras de Datos (FCEFyN - UNC)
## Módulo 6: Algoritmos de Búsqueda, Tablas de Dispersión (Hash), Conjuntos, Diccionarios y Conjuntos de Bits (Bitsets)
### Guía de Desarrollo Teórico y Trazas Manuales

> **Instrucciones:** Completá cada consigna desarrollando tus argumentos técnicos, fórmulas y trazas manualmente antes de consultar cualquier material de referencia. Reemplazá cada bloque `[TODO: ...]` con tu respuesta y completá las tablas vacías.

---

## Consigna 1: Restricciones de Búsqueda, Búsqueda Binaria y Búsqueda por Interpolación

### 1.a. Búsqueda Binaria sobre listas enlazadas
Explica por qué la **Búsqueda Binaria** NO puede ejecutarse en tiempo $\mathcal{O}(\log n)$ sobre una lista simplemente enlazada (`list` o nodos con punteros), aunque los elementos se encuentren estrictamente ordenados.

> [TODO: Tu respuesta y justificación]

### 1.b. Complejidad espacial y prevención de desbordamiento (*overflow*)
Contrasta la complejidad espacial de la **Búsqueda Binaria** en su versión **iterativa** vs. su versión **recursiva**, y justifica por qué conviene calcular el índice central como `inicio + (fin - inicio) / 2` en lugar de `(inicio + fin) / 2`.

> [TODO: Tu respuesta y justificación]

### 1.c. Búsqueda por Interpolación: fórmula y traza comparativa
Para la **Búsqueda por Interpolación**:
Escribe la fórmula de estimación de posición `pos` y realiza la traza paso a paso buscando `objetivo = 70` en el arreglo `A = [10, 20, 30, 40, 50, 60, 70, 80, 90]` (índices `0..8`), comparando cuántas comparaciones realiza frente a la Búsqueda Binaria clásica.

**Traza — Búsqueda por Interpolación (`objetivo = 70`):**

| Paso | `inicio` | `fin` | Cálculo de `pos` | `A[pos]` | Comparación / Acción |
| :---: | :---: | :---: | :--- | :---: | :--- |
| 1 | | | | | |
| 2 | | | | | |
| 3 | | | | | |

**Traza — Búsqueda Binaria (`objetivo = 70`):**

| Paso | `inicio` | `fin` | `medio` | `A[medio]` | Comparación / Acción |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | | | | | |
| 2 | | | | | |
| 3 | | | | | |
| 4 | | | | | |

> [TODO: Tu respuesta y justificación]

### 1.d. Complejidad y distribución de datos en Búsqueda por Interpolación
Indica la complejidad temporal de la **Búsqueda por Interpolación** en **caso promedio** (especificando qué distribución de datos exige) y en qué tipo de entrada se degrada a su **peor caso** $\mathcal{O}(n)$.

> [TODO: Tu respuesta y justificación]

---

## Consigna 2: Tablas de Dispersión (Hash): Funciones Hash y Factor de Carga

### 2.a. Propiedades de una buena función de dispersión
Enumera y explica las **3 propiedades** deseables de una buena función de dispersión `h(clave)`.

> [TODO: Tu respuesta y justificación]

### 2.b. Método de división `h(k) = k % M` y elección del tamaño `M`
En el método de división `h(k) = k % M`, explica con un ejemplo concreto por qué **NO** es recomendable elegir `M` como potencia de 2 ni como múltiplo de 10 (por ejemplo, `M = 100`), y qué característica matemática debe tener `M`.

> [TODO: Tu respuesta y justificación]

### 2.c. Dispersión de cadenas (*strings*) y hash polinomial
En claves de texto (*strings*), explica qué problema grave tiene sumar simplemente los códigos ASCII módulo `M` (dando un ejemplo concreto con **anagramas**) y cómo lo resuelve el **hash polinomial** con base prima (`p = 31`).

> [TODO: Tu respuesta y justificación]

### 2.d. Factor de Carga ($\lambda = N / M$) en dispersión abierta vs. cerrada
Define el **Factor de Carga ($\lambda = N / M$)** y explica por qué en dispersión abierta puede superar `1.0`, mientras que en dispersión cerrada debe mantenerse estrictamente **`λ < 0.5`**. Apoya tu análisis completando la tabla con la fórmula aproximada de intentos `1 / (1 - λ)`:

| Factor de carga ($\lambda$) | `1 / (1 - λ)` (intentos aprox.) | Interpretación del rendimiento |
| :---: | :---: | :--- |
| `0.50` | | |
| `0.80` | | |
| `0.90` | | |
| `0.95` | | |

> [TODO: Tu respuesta y justificación]

---

## Consigna 3: Manejo de Colisiones y Borrado Lógico (Tumba) en Tablas Hash

### 3.a. Dispersión Abierta vs. Dispersión Cerrada
Compara **Dispersión Abierta (Encadenamiento / *Separate Chaining*)** vs. **Dispersión Cerrada (Direccionamiento Abierto / *Open Addressing*)** completando la siguiente tabla:

| Criterio | Dispersión Abierta (*Separate Chaining*) | Dispersión Cerrada (*Open Addressing*) |
| :--- | :--- | :--- |
| **Memoria** | | |
| **Localidad de caché** | | |
| **Tolerancia a $\lambda$** | | |
| **Complejidad de eliminación** | | |

> [TODO: Tu respuesta y justificación]

### 3.b. Estrategias de sondeo en Dispersión Cerrada
Describe las **3 estrategias de sondeo** en dispersión cerrada:
1. **Exploración Lineal** (definiendo qué es el *agrupamiento primario*).
2. **Exploración Cuadrática** (enunciando las **dos condiciones** del teorema que garantiza encontrar hueco libre).
3. **Doble Dispersión**.

> [TODO: Tu respuesta y justificación]

### 3.c. Problema crítico de examen: borrado lógico mediante estado `BORRADO` (tumba / *tombstone*)
En dispersión cerrada, explica con un **ejemplo paso a paso** qué falla si al eliminar un elemento simplemente se marca su celda como `VACIO` (`NULL`), y cómo resuelve este problema el **borrado lógico mediante estado `BORRADO` (tumba / *tombstone*)** tanto durante las **búsquedas** como durante las **futuras inserciones**.

> [TODO: Tu respuesta y justificación]

---

## Consigna 4: Comparativa de Algoritmos de Búsqueda, Conjuntos y Contenedores Asociativos STL

### 4.a. Tabla comparativa de algoritmos y estructuras de búsqueda
Completa la siguiente tabla comparativa para los 6 métodos de búsqueda:

| Método / Estructura | Mejor Caso | Caso Promedio | Peor Caso | Espacio Auxiliar | Prerrequisitos |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Búsqueda Lineal** | | | | | |
| **Búsqueda Binaria** | | | | | |
| **Búsqueda por Interpolación** | | | | | |
| **Tabla Hash** | | | | | |
| **ABB simple** | | | | | |
| **Árbol Balanceado** | | | | | |

> [TODO: Tu respuesta y justificación]

### 4.b. Complejidad de operaciones del TAD Conjunto
Compara las complejidades temporales de las operaciones del TAD **Conjunto** completando la tabla:

| Operación del TAD Conjunto | Lista no ordenada | `unordered_set` (Tabla Hash) | `set` (Árbol Rojo-Negro) |
| :--- | :---: | :---: | :---: |
| **Pertenencia** | | | |
| **Inserción** | | | |
| **Eliminación** | | | |
| **Unión** | | | |
| **Intersección** | | | |
| **Recorrido Ordenado** | | | |

> [TODO: Tu respuesta y justificación]

### 4.c. Criterios de selección en la STL: `map`/`set` vs. `unordered_map`/`unordered_set` y `multiset`
Indica en qué **escenarios concretos de ingeniería** elegirías un `map`/`set` frente a un `unordered_map`/`unordered_set`, y explica además la diferencia entre `set` y `multiset`.

> [TODO: Tu respuesta y justificación]

---

## Consigna 5: Conjuntos de Bits (Bitsets) y Operaciones Bitwise

### 5.a. Representación, ventajas y limitaciones de un `Bitset`
Explica cómo representa un `Bitset` la pertenencia de elementos a un conjunto, cuáles son sus **2 principales ventajas** (en memoria y velocidad) y cuáles son sus **2 limitaciones estructurales**.

> [TODO: Tu respuesta y justificación]

### 5.b. Operaciones de conjuntos a nivel de bit en C/C++
Escribe la expresión equivalente a nivel de bit en C/C++ (usando `&`, `|`, `~`, `<<`) sobre máscaras enteras `A` y `B` y un elemento `k`:

| Operación sobre conjuntos | Expresión bitwise en C/C++ |
| :--- | :--- |
| **Pertenencia (`k ∈ A`)** | |
| **Inserción de `k` en `A`** | |
| **Eliminación de `k` en `A`** | |
| **Unión (`A ∪ B`)** | |
| **Intersección (`A ∩ B`)** | |
| **Diferencia (`A - B`)** | |

> [TODO: Tu respuesta y justificación]

### 5.c. Traza de cátedra con bits sobre `U = {0, 1, 2, 3, 4, 5, 6, 7}`
Sobre el universo `U = {0, 1, 2, 3, 4, 5, 6, 7}`, representa en binario de 8 bits (índices `0` a `7`) los conjuntos `A = {1, 3, 5}` y `B = {3, 6}`, y calcula bit a bit el resultado binario y el conjunto resultante de: **(a)** `A | B`, **(b)** `A & B` y **(c)** `A & (~B)`.

| Expresión / Conjunto | Bit 7 | Bit 6 | Bit 5 | Bit 4 | Bit 3 | Bit 2 | Bit 1 | Bit 0 | Conjunto resultante |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| `A = {1, 3, 5}` | | | | | | | | | |
| `B = {3, 6}` | | | | | | | | | |
| `~B` | | | | | | | | | |
| **(a)** `A \| B` | | | | | | | | | |
| **(b)** `A & B` | | | | | | | | | |
| **(c)** `A & (~B)` | | | | | | | | | |

> [TODO: Tu respuesta y justificación]
