# Examen Final Libre — Algoritmos y Estructuras de Datos (FCEFyN - UNC)
## Módulo 5: Estructuras No Lineales Jerárquicas — Árboles (ABB, AVL, Rojo-Negro, Splay, Heaps y Árboles Multicamino)
### Guía de Desarrollo Teórico y Trazas Manuales

> **Instrucciones:** Completá cada consigna desarrollando tus argumentos técnicos, diagramas y trazas manualmente antes de consultar cualquier material de referencia. Reemplazá cada bloque `[TODO: ...]` con tu respuesta y completá las tablas vacías.

---

## Consigna 1: Terminología, Tipos de Árboles y Aplicaciones Clásicas (Expresión y Huffman)

### 1.a. Árbol vs. Grafo y Convenciones de Altura
Explica la diferencia estructural fundamental entre un **Árbol** y un **Grafo** (en cuanto a cantidad de padres por nodo, existencia de ciclos y rutas posibles entre dos nodos). Luego, contrasta las dos convenciones utilizadas para medir la **altura** de un árbol (**por aristas** vs. **por nodos**) completando la tabla comparativa:

| Convención | Árbol vacío | Árbol de 1 nodo (raíz) | Definición general |
| :--- | :--- | :--- | :--- |
| **Por aristas** | | | |
| **Por nodos** | | | |

> [TODO: Tu respuesta y justificación]

### 1.b. Árbol Binario Lleno (Full) vs. Completo (Complete) y Heap en arreglo
Define con precisión qué es un **Árbol Binario Lleno (*Full*)** y qué es un **Árbol Binario Completo (*Complete*)**. Dibuja en ASCII un ejemplo concreto de un árbol binario que sea **lleno** pero que **NO sea completo**. Por último, explica por qué la propiedad de *completo* permite implementar un Heap sobre un arreglo contiguo sin necesidad de punteros.

> [TODO: Tu respuesta y justificación]

### 1.c. Árbol de Expresión y Recorridos
Considera el siguiente árbol de expresión correspondiente a `(x + y) * ((a + b) / c)` (raíz `*`, subárbol izquierdo `+ (x, y)` y subárbol derecho `/ (+ (a, b), c)`):

```text
        *
      /   \
     +     /
    / \   / \
   x   y +   c
        / \
       a   b
```

Escribe el resultado exacto de sus recorridos **Preorden**, **Inorden** y **Posorden**, e indica qué notación algebraica produce cada uno completando la tabla:

| Recorrido | Secuencia exacta resultante | Notación algebraica producida |
| :--- | :--- | :--- |
| **Preorden** | | |
| **Inorden** | | |
| **Posorden** | | |

> [TODO: Tu respuesta y justificación]

### 1.d. Árbol de Huffman
En un **Árbol de Huffman** utilizado para compresión de texto:
1. ¿Por qué los caracteres residen únicamente en las hojas y no en los nodos internos?
2. ¿Qué propiedad fundamental garantiza que los códigos binarios puedan decodificarse sin ambigüedad ni delimitadores?
3. ¿Qué relación existe entre la frecuencia de aparición de un carácter y su profundidad en el árbol?

> [TODO: Tu respuesta y justificación]

---

## Consigna 2: Árbol Binario de Búsqueda (ABB): Propiedad Global, Borrado y TDA

### 2.a. Propiedad global vs. chequeo local y validación por cotas
Explica por qué validar si un árbol binario es un ABB verificando únicamente las condiciones locales `p->izq->dato < p->dato` y `p->der->dato > p->dato` en cada nodo es **INCORRECTO**. Construye en ASCII un **contraejemplo mínimo de 4 nodos** que supere el chequeo local pero viole la propiedad de ABB, y explica cómo resuelve este problema la validación recursiva mediante cotas `[minVal, maxVal]`.

> [TODO: Tu respuesta y justificación]

### 2.b. Casos de eliminación en ABB y traza paso a paso
Describe los **3 casos de eliminación** de un nodo en un ABB. Luego, partiendo del siguiente ABB inicial `10(5(3, 8), 15(13, 18))`, realiza la traza paso a paso al eliminar sucesivamente las claves `13`, `15`, `5` y `10` (utilizando el criterio de **predecesor inorden** cuando corresponda):

```text
        10
      /    \
     5      15
    / \    /  \
   3   8  13  18
```

| Paso | Clave a eliminar | Caso aplicado | Nodo reemplazante (si aplica) | Estructura / Preorden resultante |
| :---: | :---: | :--- | :--- | :--- |
| 1 | `13` | | | |
| 2 | `15` | | | |
| 3 | `5` | | | |
| 4 | `10` | | | |

> [TODO: Tu respuesta y justificación]

### 2.c. Destructor `~ABB()` y orden de liberación
Explica por qué el destructor `~ABB()` debe recorrer y liberar la memoria dinámica de los nodos en **posorden**, y qué problema ocurriría si intentara hacerlo en **preorden** o en **inorden**.

> [TODO: Tu respuesta y justificación]

### 2.d. Especificación algebraica del TDA ABB
Escribe los **5 axiomas** de la especificación algebraica del TDA ABB vistos en cátedra (definiendo previamente las operaciones constructoras, observadoras y modificadoras involucradas).

> [TODO: Tu respuesta y justificación]

---

## Consigna 3: Árboles Auto-Balanceados: AVL, Rojo-Negro y Splay

### 3.a. Degeneración de un ABB y condición de equilibrio AVL
Explica qué escenario de inserción provoca que un ABB clásico degenere a complejidad $\mathcal{O}(n)$ y define formalmente la condición de equilibrio de un **Árbol AVL** utilizando la convención de cátedra para el factor de balance: `FB = H(Td) - H(Ti)`.

> [TODO: Tu respuesta y justificación]

### 3.b. Los 4 casos de rotación AVL y trazas de inserción
Completa la siguiente tabla para los **4 casos de rotación AVL** (LL, RR, LR y RL), indicando el factor de balance del nodo padre desbalanceado, el factor de balance del hijo en la rama pesada, la rotación que debe aplicarse y el recorrido en **preorden** resultante tras insertar cada secuencia en un AVL inicialmente vacío:

| Caso | Secuencia de inserción | FB del padre | FB del hijo en la rama pesada | Rotación a aplicar | Preorden resultante |
| :---: | :--- | :---: | :---: | :--- | :--- |
| **LL** | `(a) 50, 25, 10` | | | | |
| **RR** | `(b) 50, 60, 70` | | | | |
| **LR** | `(c) 50, 25, 40` | | | | |
| **RL** | `(d) 50, 60, 55` | | | | |

> [TODO: Tu respuesta y justificación]

### 3.c. Árbol Rojo-Negro y contenedores de la STL
Enumera las **4 propiedades invariantes** de un **Árbol Rojo-Negro** y justifica técnicamente por qué contenedores estándar de C++ como `std::map` y `std::set` lo prefieren frente a un Árbol AVL cuando predominan las inserciones y borrados frecuentes.

> [TODO: Tu respuesta y justificación]

### 3.d. Árbol Splay
Explica cómo funciona un **Árbol Splay** detallando:
1. Qué principio de **localidad temporal** aprovecha.
2. Cuál es la diferencia estructural entre un paso ***zig-zig*** y un paso ***zig-zag***.
3. Qué diferencia existe entre su complejidad de **peor caso** $\mathcal{O}(n)$ y su complejidad **amortizada** $\mathcal{O}(\log n)$.

> [TODO: Tu respuesta y justificación]

---

## Consigna 4: Heaps (Montículos) y Colas de Prioridad

### 4.a. Propiedades del Heap y contraste con el ABB
Define con precisión las **2 propiedades** que caracterizan a un Heap (propiedad de **forma** y propiedad de **orden parcial**) y contrasta su propiedad de orden con la de un Árbol Binario de Búsqueda (ABB).

> [TODO: Tu respuesta y justificación]

### 4.b. Fórmulas de indexación en arreglo (base 0)
Para un **Max-Heap** almacenado implícitamente en un arreglo indexado desde `0`, completa la tabla con las fórmulas de índice relativas a un nodo ubicado en la posición `i`:

| Relación respecto al nodo `i` | Fórmula de índice (base 0) | Condición de existencia |
| :--- | :--- | :--- |
| **Padre** | | |
| **Hijo izquierdo** | | |
| **Hijo derecho** | | |

> [TODO: Tu respuesta y justificación]

### 4.c. Operaciones `insertar`, `extraerMax` y traza de inserción
Explica paso a paso cómo operan `insertar` (*flotar / sift-up*) y `extraerMax` (*hundir / sift-down*) junto con sus complejidades temporales. Luego, realiza la traza completa de insertar la clave `90` en el siguiente Max-Heap:

`[88, 85, 83, 72, 73, 42, 57, 6, 48, 60]`

| Paso | Índice actual | Índice del padre | Comparación | Arreglo resultante tras el paso |
| :---: | :---: | :---: | :--- | :--- |
| | | | | |
| | | | | |
| | | | | |
| | | | | |
| | | | | |

> [TODO: Tu respuesta y justificación]

---

## Consigna 5: Árboles Multicamino (2-3, 2-3-4, Árbol B y Árbol B+)

### 5.a. Balanceo sin rotaciones ("crecimiento hacia arriba")
Explica por qué los **Árboles 2-3** y los **Árboles B** se mantienen perfectamente balanceados sin necesidad de realizar rotaciones, detallando qué significa exactamente que *"crecen hacia arriba"*.

> [TODO: Tu respuesta y justificación]

### 5.b. Traza de inserción en Árbol 2-3 y cota de altura
Partiendo del siguiente **Árbol 2-3** inicial, realiza la traza de inserción paso a paso al insertar en orden las claves: `15, 17, 5, 10, 20, 13`.

```text
       [ 7 ]
      /     \
   [ 3 ]   [ 11 ]
```

| Paso | Clave insertada | ¿Desborde / División? | Clave promovida | Estructura resultante del Árbol 2-3 |
| :---: | :---: | :---: | :---: | :--- |
| 1 | `15` | | | |
| 2 | `17` | | | |
| 3 | `5` | | | |
| 4 | `10` | | | |
| 5 | `20` | | | |
| 6 | `13` | | | |

Al finalizar, indica la **altura final** alcanzada por el árbol y analiza la cota de altura teórica para $n = 100$ elementos comparando $\log_3 n$ frente a $\log_2 n$.

> [TODO: Tu respuesta y justificación]

### 5.c. Propiedades de un Árbol B de orden $m$ y uso en disco
Enumera las **5 propiedades** que definen a un **Árbol B de orden $m$** y justifica por qué es la estructura elegida para implementar índices en sistemas de archivos y bases de datos almacenadas en disco.

> [TODO: Tu respuesta y justificación]

### 5.d. Comparación entre Árbol B y Árbol B+
Completa la siguiente tabla comparativa entre un **Árbol B** clásico y un **Árbol B+**:

| Criterio | Árbol B | Árbol B+ |
| :--- | :--- | :--- |
| **Ubicación de los registros / datos** | | |
| **Enlace entre hojas** | | |
| **Nivel donde termina la búsqueda** | | |
| **Complejidad de inserción / borrado** | | |
| **Rendimiento en consultas de rango** | | |

> [TODO: Tu respuesta y justificación]
