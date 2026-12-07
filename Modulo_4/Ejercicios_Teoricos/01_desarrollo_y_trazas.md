# Examen Final Libre — Algoritmos y Estructuras de Datos (FCEFyN - UNC)
## Módulo 4: Análisis de Algoritmos ($\mathcal{O}, \Omega, \Theta$) y Métodos de Ordenamiento (Sorting)
### Guía de Desarrollo Teórico y Trazas Manuales

> **Instrucciones:** Completá cada consigna desarrollando tus argumentos técnicos y completando las tablas comparativas y de traza manualmente antes de consultar cualquier material de referencia. Reemplazá cada bloque `[TODO: ...]` con tu respuesta.

---

## Consigna 1: Análisis Asintótico, Demostración Formal y Errores Comunes

### 1.a. Limitaciones del análisis empírico y operación básica
Enumera las **4 razones** por las que el análisis empírico (medir tiempos de reloj ejecutando programas ya codificados) es insuficiente para comparar algoritmos. Luego, define qué es una **"operación básica"** dando **un ejemplo que sí lo sea** y **un ejemplo que NO lo sea**.

> [TODO: Tu respuesta y justificación]

### 1.b. Definición formal de las notaciones asintóticas ($\mathcal{O}, \Omega, \Theta$)
Escribe la definición matemática formal (utilizando explícitamente las constantes $c$ y $n_0$) de las tres notaciones asintóticas: Big O ($\mathcal{O}$), Big Omega ($\Omega$) y Big Theta ($\Theta$), y completa la tabla comparativa:

| Notación | Tipo de cota | Definición formal ($c, n_0$) | Interpretación |
| :--- | :--- | :--- | :--- |
| **Big O** ($\mathcal{O}$) | | | |
| **Big Omega** ($\Omega$) | | | |
| **Big Theta** ($\Theta$) | | | |

> [TODO: Tu respuesta y justificación]

### 1.c. Demostración formal de pertenencia a $\mathcal{O}(n^2)$
Demuestra formalmente que la función $f(n) = n^2 + 5n + 25$ pertenece a $\mathcal{O}(n^2)$ encontrando de manera explícita un par válido de constantes $c > 0$ y $n_0 > 0$ que satisfagan la desigualdad correspondiente para todo $n \ge n_0$.

> [TODO: Tu respuesta y justificación]

### 1.d. Errores frecuentes en el uso de notación asintótica
Explica los **4 errores frecuentes** en el uso de notación asintótica destacados por la cátedra:
1. Utilizar $\mathcal{O}$ para describir el mejor caso.
2. Utilizar $\mathcal{O}$ en lugar de $\Theta$.
3. Dejar constantes multiplicativas o términos dentro de la notación.
4. Olvidar el dominio asintótico para valores de $n$ muy pequeños.

> [TODO: Tu respuesta y justificación]

---

## Consigna 2: Conteo de Operaciones en Código C++

Para cada uno de los siguientes **5 fragmentos de código C++**, determina la complejidad asintótica más ajustada ($\Theta$, o bien $\Omega$ y $\mathcal{O}$ por separado si el mejor y el peor caso difieren), justificando tu respuesta con el conteo de iteraciones u operaciones básicas.

### 2.a. Fragmento A — Búsqueda lineal con retorno temprano

```cpp
int buscar(const int arr[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            return i;
        }
    }
    return -1;
}
```

> [TODO: Tu respuesta y justificación]

### 2.b. Fragmento B — Multiplicación de dos matrices cuadradas `N x N`

```cpp
void multiplicarMatrices(const int A[][MAX], const int B[][MAX], int C[][MAX], int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            C[i][j] = 0;
            for (int k = 0; k < N; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}
```

> [TODO: Tu respuesta y justificación]

### 2.c. Fragmento C — Bucle con actualización multiplicativa del índice

```cpp
int acumular(const int arr[], int n) {
    int suma = 0;
    int k = 1;
    while (k < n) {
        suma += arr[k];
        k *= 2;
    }
    return suma;
}
```

> [TODO: Tu respuesta y justificación]

### 2.d. Fragmento D — Ciclo doble con límite interno dependiente

```cpp
int contarPares(int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            sum++;
        }
    }
    return sum;
}
```

> [TODO: Tu respuesta y justificación]

### 2.e. Fragmento E — Ciclo doble con límite interno `n * n`

```cpp
int contarBloques(int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n * n; j++) {
            sum++;
        }
    }
    return sum;
}
```

> [TODO: Tu respuesta y justificación]

---

## Consigna 3: Ordenamientos Cuadráticos, Costo Comparación vs. Intercambio y Shell Sort

### 3.a. Propiedades fundamentales de los algoritmos de ordenamiento
Define formalmente qué significa que un algoritmo de ordenamiento sea:
- **(a) Estable** (*Stable*)
- **(b) In-Place**
- **(c) Adaptativo**

> [TODO: Tu respuesta y justificación]

### 3.b. Comparación entre métodos cuadráticos (comparaciones vs. intercambios)
Completa la tabla comparando **Bubble Sort (con bandera)**, **Selection Sort** e **Insertion Sort** respecto al número de **comparaciones** e **intercambios/movimientos** en mejor y peor caso. Luego responde: ¿en qué escenario práctico el costo de un intercambio supera ampliamente al de una comparación y cuál de los tres algoritmos conviene utilizar allí?

| Algoritmo | Comparaciones (Mejor Caso) | Comparaciones (Peor Caso) | Intercambios / Movimientos (Mejor Caso) | Intercambios / Movimientos (Peor Caso) |
| :--- | :--- | :--- | :--- | :--- |
| **Bubble Sort (con bandera)** | | | | |
| **Selection Sort** | | | | |
| **Insertion Sort** | | | | |

> [TODO: Tu respuesta y justificación]

### 3.c. Traza de identificación (estilo Joyanes)
Dada la lista inicial `[47, 3, 21, 32, 56, 92]`, tras ejecutar exactamente **dos pasadas** de un algoritmo de ordenamiento (en sentido ascendente), el arreglo queda `[3, 21, 47, 32, 56, 92]`. Indica qué algoritmo se utilizó (**Selección**, **Burbuja** o **Inserción**) y justifica paso a paso por qué no pueden ser los otros dos.

| Algoritmo candidato | Estado inicial | Tras Pasada 1 | Tras Pasada 2 | ¿Coincide? |
| :--- | :--- | :--- | :--- | :---: |
| **Bubble Sort** | `[47, 3, 21, 32, 56, 92]` | | | |
| **Selection Sort** | `[47, 3, 21, 32, 56, 92]` | | | |
| **Insertion Sort** | `[47, 3, 21, 32, 56, 92]` | | | |

> [TODO: Tu respuesta y justificación]

### 3.d. Shell Sort y secuencias de incrementos (`gap`)
Explica cuál es el cuello de botella de *Insertion Sort* que resuelve **Shell Sort**, por qué la secuencia de incrementos `gap = n / 2^k` (potencias de 2) presenta peor caso $\mathcal{O}(n^2)$, y qué mejora logran la secuencia de **Hibbard** ($2^k - 1$) y la división empírica por `2.2`.

> [TODO: Tu respuesta y justificación]

---

## Consigna 4: Divide y Vencerás (Merge Sort vs. Quick Sort) y Heap Sort

### 4.a. Merge Sort vs. Quick Sort: dónde ocurre el trabajo pesado
Contrasta dónde ocurre el "trabajo pesado" en **Merge Sort** frente a **Quick Sort** (etapa de ida/división frente a etapa de retorno/combinación).

> [TODO: Tu respuesta y justificación]

### 4.b. Estabilidad y memoria en Merge Sort
En **Merge Sort**, ¿qué operador relacional exacto dentro de la función `merge()` garantiza la estabilidad del algoritmo y cuál es su principal desventaja en términos de memoria?

> [TODO: Tu respuesta y justificación]

### 4.c. Heap Sort: aritmética de índices y traza de extracciones
Dado un nodo en el índice `i` de un arreglo `A` (indexado desde `0`), escribe las fórmulas de su **Padre**, **Hijo Izquierdo** e **Hijo Derecho**.

Además, realiza la traza manual de las primeras **2 extracciones** (pasos `Remove 88` y `Remove 85`) a partir del Max-Heap inicial `[88, 85, 83, 72, 73, 42, 57, 6, 48, 60]`:

| Etapa | Operación | Tamaño activo del Heap | Intercambios realizados | Estado del arreglo `A[0..9]` |
| :---: | :--- | :---: | :--- | :--- |
| `0` | Estado inicial (Max-Heap) | `10` | `—` | `[88, 85, 83, 72, 73, 42, 57, 6, 48, 60]` |
| `1a` | `Remove 88`: intercambio raíz con último activo | | | |
| `1b` | `Remove 88`: hundimiento (`heapify`) | | | |
| `2a` | `Remove 85`: intercambio raíz con último activo | | | |
| `2b` | `Remove 85`: hundimiento (`heapify`) | | | |

> [TODO: Tu respuesta y justificación]

### 4.d. Quick Sort: traza de partición clásica, degeneración y 5 mejoras
Realiza la traza de la **primera partición** sobre el arreglo `[30, 45, 130, 70, 100, 150, 49, 140, 18, 110]` utilizando el esquema clásico de cátedra (`pivote = A[ultimo] = 110`, con índices iniciales `i = primero = 0` y `j = ultimo - 1 = 8`):

| Paso | `i` | `j` | Acción / Intercambio | Estado del arreglo `A[0..9]` |
| :---: | :---: | :---: | :--- | :--- |
| `0` | `0` | `8` | Inicialización (`pivote = A[9] = 110`) | `[30, 45, 130, 70, 100, 150, 49, 140, 18, 110]` |
| `1` | | | | |
| `2` | | | | |
| `3` | | | | |
| `4` | | | | |
| `5` | | | | |

Luego responde: ¿en qué casos exactos Quick Sort degenera a $\mathcal{O}(n^2)$ en tiempo y profundidad de pila $\mathcal{O}(n)$? Enumera las **5 mejoras de ingeniería** vistas en clase.

> [TODO: Tu respuesta y justificación]

---

## Consigna 5: Guía de Decisión de Ingeniería (Tablas 1 a 7 de Cátedra)

### 5.a. Tabla maestra comparativa de los 7 algoritmos
Completa la siguiente tabla comparativa incluyendo los 7 algoritmos de ordenamiento estudiados:

| Algoritmo | Mejor Caso | Caso Promedio | Peor Caso | Espacio Extra | ¿Estable? | ¿In-Place? |
| :--- | :--- | :--- | :--- | :--- | :---: | :---: |
| **Bubble Sort (con bandera)** | | | | | | |
| **Selection Sort** | | | | | | |
| **Insertion Sort** | | | | | | |
| **Shell Sort** | | | | | | |
| **Merge Sort** | | | | | | |
| **Heap Sort** | | | | | | |
| **Quick Sort** | | | | | | |

> [TODO: Tu respuesta y justificación]

### 5.b. Selección de algoritmos por escenario de ingeniería
Completa la tabla resumen y justifica brevemente cada uno de los **5 escenarios**, indicando el **algoritmo recomendado**, un **algoritmo a evitar** y los motivos técnicos de tu elección:

| Escenario | Algoritmo recomendado | Algoritmo a evitar |
| :--- | :--- | :--- |
| **a)** Embebido en tiempo real, RAM muy limitada, $n = 200{,}000$ | | |
| **b)** Base de datos, múltiples claves (apellido, luego comisión) | | |
| **c)** Juego en tiempo real, $n = 15$ casi ordenados por fotograma | | |
| **d)** Ordenamiento genérico en memoria, $n = 50{,}000$ enteros aleatorios | | |
| **e)** Arreglo de $n = 100{,}000$ registros ordenados de forma inversa | | |

**a)** Sistema crítico embebido en tiempo real con memoria RAM muy limitada y $n = 200{,}000$ registros.

> [TODO: Tu respuesta y justificación]

**b)** Base de datos que ordena millones de registros por múltiples claves (por ejemplo, primero apellido y luego comisión) donde importa conservar el orden relativo.

> [TODO: Tu respuesta y justificación]

**c)** Juego en tiempo real que ordena $n = 15$ elementos casi ordenados en cada fotograma.

> [TODO: Tu respuesta y justificación]

**d)** Ordenamiento genérico en memoria de $n = 50{,}000$ enteros aleatorios sin restricciones estrictas de peor caso ni estabilidad.

> [TODO: Tu respuesta y justificación]

**e)** Arreglo de $n = 100{,}000$ registros ordenados de forma inversa.

> [TODO: Tu respuesta y justificación]
