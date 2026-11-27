# Examen Final Libre — Algoritmos y Estructuras de Datos (FCEFyN - UNC)
## Módulo 2: Recursividad y Pila de Ejecución (*Call Stack*)
### Guía de Desarrollo Teórico y Trazas Manuales

> **Instrucciones:** Completá cada consigna desarrollando tus argumentos técnicos y completando las tablas de traza manualmente antes de consultar cualquier material de referencia. Reemplazá cada bloque `[TODO: ...]` con tu respuesta.

---

## Consigna 1: Anatomía de la Recursividad y la Pila de Ejecución (*Call Stack*)

### 1.a. Definición, componentes y reglas de terminación
Define qué es una función recursiva, cuáles son sus dos componentes obligatorios y enumera las 3 reglas formales para asegurar que terminará correctamente.

> [TODO: Tu respuesta y justificación]

### 1.b. Registros de Activación (*Stack Frames*)
Explica qué es un Registro de Activación (*Stack Frame*), qué 3 elementos almacena en memoria y bajo qué principio (LIFO o FIFO) se gestionan.

> [TODO: Tu respuesta y justificación]

### 1.c. Comportamiento de la memoria: iteración infinita vs. recursión infinita
¿Qué diferencia existe entre un bucle infinito en iteración y una recursión infinita respecto al comportamiento de la memoria? Explica el concepto de *Stack Overflow*.

> [TODO: Tu respuesta y justificación]

### 1.d. Clasificación según la forma de invocación
Diferencia recursión directa de recursión indirecta (mutua).

> [TODO: Tu respuesta y justificación]

---

## Consigna 2: Camino de Ida (Apilado) vs. Camino de Retorno (Desapilado)

### Parte A: Análisis de `impre(int v[], int n)`
Dado el vector `int v[6] = {17, 15, -8, 30, 5, -2};` y la invocación `impre(v, 5);` con el siguiente código:

```cpp
void impre(int v[], int n) {
    if (n == 0) cout << v[n] << " ";
    else {
        // Línea A: cout << v[n] << " ";
        impre(v, n - 1);
        // Línea B: cout << v[n] << " ";
    }
}
```

#### Tabla de traza de `impre(v, 5)`

| Nivel | Invocación | `v[n]` | Salida si Línea A activa | Salida si Línea B activa |
| :---: | :--- | :---: | :--- | :--- |
| 1 | | | | |
| 2 | | | | |
| 3 | | | | |
| 4 | | | | |
| 5 | | | | |
| 6 | | | | |

### 2.a. Salidas exactas de `impre(v, 5)`
Completa la tabla de traza anterior y escribe la salida exacta por pantalla si solo está activa la Línea A y si solo está activa la Línea B.

> [TODO: Tu respuesta y justificación]

---

### Parte B: Análisis de `impreD(char *p)`
Ahora contrasta con `impreD(char *p)` sobre `char nom[] = "SOL";` mediante la invocación `impreD(nom);`:

```cpp
void impreD(char *p) {
    if (*p != '\0') {
        // Línea X: cout << *p;
        impreD(p + 1);
        // Línea Y: cout << *p;
    }
}
```

#### Tabla de traza de `impreD(nom)`

| Nivel | Carácter apuntado (`*p`) | `¿*p != '\0'?` | Salida si Línea X activa | Salida si Línea Y activa |
| :---: | :---: | :---: | :--- | :--- |
| 1 | | | | |
| 2 | | | | |
| 3 | | | | |
| 4 | | | | |

### 2.b. Contraste entre `impre` e `impreD` y caso base implícito
Explica por qué en `impre` imprimir en el retorno muestra los elementos al derecho, mientras que en `impreD` imprimir en el retorno invierte la cadena. ¿Cuál es el caso base implícito de `impreD`?

> [TODO: Tu respuesta y justificación]

---

## Consigna 3: Trampas de Rendimiento y Efectos Secundarios (`mayor` y `--n`)

Analiza las dos implementaciones siguientes para hallar el máximo de un vector:

```cpp
// Versión 1
int mayorV1(int v[], int n) {
    if (n == 0) return v[0];
    int may = mayorV1(v, n - 1);
    return (v[n] > may) ? v[n] : may;
}

// Versión 2
int mayorV2(int v[], int n) {
    if (n == 0) return v[0];
    return (v[n] > mayorV2(v, n - 1)) ? v[n] : mayorV2(v, n - 1);
}
```

#### Tabla comparativa de llamadas en el peor caso (vector ordenado descendentemente)

| `n` | Llamadas en `mayorV1` | Llamadas en `mayorV2` |
| :---: | :---: | :---: |
| 0 | | |
| 1 | | |
| 2 | | |
| 3 | | |
| 4 | | |

### 3.a. Análisis de llamadas y complejidad temporal en el peor caso
Explica qué ocurre con la cantidad de llamadas recursivas y la complejidad temporal en `mayorV2` frente a `mayorV1` cuando el vector está ordenado descendentemente (peor caso).

> [TODO: Tu respuesta y justificación]

### 3.b. Efecto secundario de `--n` en llamadas recursivas
¿Por qué escribir `return n * factorial(--n);` en lugar de `return n * factorial(n - 1);` constituye un error grave en C++?

> [TODO: Tu respuesta y justificación]

---

## Consigna 4: Recursión Múltiple — Torres de Hanói y Fibonacci

Dada la firma de cátedra:

```cpp
void hanoi(char a, char c, char b, int n)
```

donde `a` = Origen, `c` = Destino y `b` = Auxiliar.

### 4.a. Árbol de llamadas y orden cronológico para `hanoi('a', 'c', 'b', 3)`
Dibuja (en texto/ASCII) el árbol de llamadas recursivas para `hanoi('a', 'c', 'b', 3)` y enumera los 7 movimientos en orden cronológico de ejecución. ¿Con qué recorrido clásico de árboles coincide ese orden?

```text
[Dibuja aquí el árbol ASCII de llamadas para hanoi('a', 'c', 'b', 3)]
```

#### Tabla de movimientos en orden cronológico

| Paso | Llamada activa | Disco | Origen -> Destino |
| :---: | :--- | :---: | :---: |
| 1 | | | |
| 2 | | | |
| 3 | | | |
| 4 | | | |
| 5 | | | |
| 6 | | | |
| 7 | | | |

> [TODO: Tu respuesta y justificación]

### 4.b. Relación de recurrencia y cálculo exacto
Escribe la relación de recurrencia $M(n)$ de movimientos, su fórmula cerrada y calcula cuántos movimientos exactos ejecuta `hanoi('a', 'c', 'b', 5)`.

> [TODO: Tu respuesta y justificación]

### 4.c. Complejidad temporal vs. complejidad espacial en el *Call Stack*
Justifica rigurosamente por qué la **complejidad temporal** de Hanói es $O(2^n)$ mientras que su **complejidad espacial en el *Call Stack*** es únicamente $O(n)$.

> [TODO: Tu respuesta y justificación]

### 4.d. Fibonacci recursivo ingenuo vs. versión iterativa
¿Por qué Fibonacci recursivo ingenuo es un mal uso de la recursividad frente a su versión iterativa?

> [TODO: Tu respuesta y justificación]

---

## Consigna 5: Recursividad vs. Iteración y Patrón Helper en Exámenes

### 5.a. Cuadro comparativo: Iteración vs. Recursividad
Completa la tabla comparativa entre Iteración y Recursividad evaluando los criterios indicados y justifica tu síntesis:

| Criterio | Iteración | Recursividad |
| :--- | :--- | :--- |
| Estructura de control | | |
| Condición de parada | | |
| Costo en tiempo (overhead) | | |
| Costo en memoria | | |
| Riesgo ante condición de parada errónea | | |
| Casos donde conviene usarla | | |

> [TODO: Tu respuesta y justificación]

### 5.b. Patrón Helper y preservación de estado en `ColaDeTareasUrgentes`
En el ejercicio de parcial `ColaDeTareasUrgentes : public queue<Tarea>`, explica por qué el método público `int contarUrgentesRecursivo(int nivelUrgencia)` necesita delegar en un método privado auxiliar (*helper*) y usar una cola temporal para restaurar el estado original.

> [TODO: Tu respuesta y justificación]
