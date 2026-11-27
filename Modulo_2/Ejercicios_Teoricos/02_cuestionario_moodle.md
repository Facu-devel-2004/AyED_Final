# Cuestionario Tipo Examen — Estilo FCEFyN Virtual
## Algoritmos y Estructuras de Datos — Módulo 2: Recursividad y Pila de Ejecución (*Call Stack*)

> **Instrucciones:** Marcá la única opción correcta en cada pregunta colocando una `x` dentro de la casilla correspondiente y redactá una justificación técnica breve debajo de cada inciso. Podés verificar tu puntaje y la revisión detallada compilando y ejecutando `simulador_examen_m2.cpp`.

---

### Pregunta 1
¿Cuál es la condición indispensable para evitar un desbordamiento de pila (*Stack Overflow*) en una función recursiva?

- [ ] **a)** Declarar todas las variables locales como `static` para que no ocupen espacio en la pila de llamadas.
- [ ] **b)** Contar con al menos un caso base que detenga la recursión y asegurar que cada llamada recursiva converja hacia él reduciendo el problema.
- [ ] **c)** Utilizar exclusivamente recursión indirecta entre dos funciones para repartir los registros de activación.
- [ ] **d)** Reemplazar toda sentencia `if` por un ciclo `while` antes de invocar la llamada recursiva.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 2
¿Qué estructura de datos utiliza internamente el sistema para gestionar los registros de activación (*Stack Frames*) de las llamadas recursivas?

- [ ] **a)** Una cola con política FIFO (*First In, First Out*), liberando primero la llamada más antigua.
- [ ] **b)** Una lista circular que recorre los registros de activación de forma secuencial.
- [ ] **c)** Una pila con política LIFO (*Last In, First Out*), donde el último registro apilado es el primero en desapilarse al retornar.
- [ ] **d)** Un árbol binario ordenado según la dirección de retorno de cada invocación.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 3
Dada la función:

```cpp
void f(int n) {
    if (n > 0) {
        f(n - 1);
        cout << n << " ";
    }
}
```

Si se invoca `f(4);`, ¿cuál es la salida exacta por pantalla?

- [ ] **a)** `1 2 3 4`
- [ ] **b)** `4 3 2 1`
- [ ] **c)** `0 1 2 3 4`
- [ ] **d)** `4 3 2 1 0`

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 4
Dada la función:

```cpp
void f(char *p) {
    if (*p != '\0') {
        f(p + 1);
        cout << *p;
    }
}
```

Si se declara `char cad[] = "C++";` y se invoca `f(cad);`, ¿qué imprime y en qué fase de la pila se ejecuta el `cout`?

- [ ] **a)** Imprime `C++` en el camino de ida (apilado).
- [ ] **b)** Imprime `C++` en el camino de retorno (desapilado).
- [ ] **c)** Imprime `++C` en el camino de ida (apilado).
- [ ] **d)** Imprime `++C` en el camino de retorno (desapilado).

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 5
En la función recursiva `mayor(int v[], int n)`, ¿qué sucede con la complejidad temporal en el peor caso si se omite la variable auxiliar `int may` y se llama a `mayor(v, n - 1)` dos veces dentro de un operador ternario?

- [ ] **a)** Se mantiene en $O(n)$, porque el compilador almacena automáticamente en caché el resultado de la primera invocación.
- [ ] **b)** Se degrada de $O(n)$ a $O(n \log n)$ al dividir el vector en subproblemas independientes.
- [ ] **c)** Se degrada de $O(n)$ a $O(2^n)$, porque en el peor caso cada invocación dispara dos llamadas recursivas idénticas.
- [ ] **d)** Mejora de $O(n)$ a $O(\log n)$ al reducir el tamaño del *Stack Frame* eliminando una variable local.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 6
En las Torres de Hanói con $n = 6$ discos, ¿cuántos movimientos exactos se realizan según la fórmula $2^n - 1$?

- [ ] **a)** `31`
- [ ] **b)** `63`
- [ ] **c)** `64`
- [ ] **d)** `127`

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 7
¿Cuál es la complejidad temporal y cuál es la complejidad espacial (uso máximo simultáneo del *Call Stack*) del algoritmo recursivo de Torres de Hanói para $n$ discos?

- [ ] **a)** Temporal $O(2^n)$ y Espacial $O(n)$.
- [ ] **b)** Temporal $O(2^n)$ y Espacial $O(2^n)$.
- [ ] **c)** Temporal $O(n^2)$ y Espacial $O(n)$.
- [ ] **d)** Temporal $O(n \log n)$ y Espacial $O(\log n)$.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 8
Respecto a la recursividad en C++, ¿cuál de las siguientes afirmaciones es **VERDADERA**?

- [ ] **a)** Una función recursiva siempre es más rápida y consume menos memoria que su equivalente iterativa.
- [ ] **b)** La función `main()` debe ser obligatoriamente recursiva para poder utilizar el *Call Stack*.
- [ ] **c)** Una función recursiva no puede recibir punteros ni parámetros por referencia.
- [ ] **d)** Toda función recursiva puede reescribirse de forma iterativa, aunque en problemas como árboles o Torres de Hanói la recursión suele resultar más clara y directa.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 9
¿Cuál es el problema principal de calcular el $n$-ésimo término de Fibonacci con la implementación recursiva directa `return fib(n - 1) + fib(n - 2);`?

- [ ] **a)** Carece de casos base posibles, por lo que entra siempre en recursión infinita.
- [ ] **b)** Produce recomputación exponencial redundante de los mismos subproblemas, con complejidad temporal $O(2^n)$.
- [ ] **c)** Impide utilizar valores de retorno enteros al combinar dos llamadas recursivas en una misma suma.
- [ ] **d)** Consume memoria espacial $O(2^n)$ simultánea en el *Call Stack* durante su ejecución.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 10
En el patrón de diseño de clases recursivas evaluado en exámenes (como `ListaRecursiva` o `ColaDeTareasUrgentes`), ¿para qué se utiliza un método privado auxiliar (*helper*)?

- [ ] **a)** Para exponer directamente los punteros internos de los nodos al código cliente en `main()`.
- [ ] **b)** Para evitar la creación de registros de activación en el *Call Stack* durante las llamadas recursivas.
- [ ] **c)** Para mantener una interfaz pública limpia ocultando parámetros de estado interno (como punteros a nodos o estructuras temporales auxiliares) necesarios en cada llamada recursiva.
- [ ] **d)** Porque en C++ los métodos `public` de una clase no pueden invocarse recursivamente a sí mismos.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]
