# Cuestionario Tipo Examen — Estilo FCEFyN Virtual
## Algoritmos y Estructuras de Datos — Módulo 4: Análisis de Algoritmos ($\mathcal{O}, \Omega, \Theta$) y Métodos de Ordenamiento (Sorting)

> **Instrucciones:** Marcá la única opción correcta en cada pregunta colocando una `x` dentro de la casilla correspondiente y redactá una justificación técnica breve debajo de cada inciso. Podés verificar tu puntaje y la revisión detallada compilando y ejecutando `simulador_examen_m4.cpp`.

---

### Pregunta 1 (Notaciones Asintóticas)
Si un algoritmo ejecuta exactamente $n^3$ operaciones en absolutamente todas las entradas de tamaño $n$ (como la multiplicación clásica de matrices cuadradas $N \times N$), ¿cuál es la notación asintótica más precisa y rigurosa para describir su complejidad temporal?

- [ ] **a)** $\mathcal{O}(n^2)$, porque la cota superior descarta un grado polinomial cuando los tres ciclos están anidados.
- [ ] **b)** $\Omega(n^4)$, porque establece un piso mínimo estricto por encima del crecimiento cúbico observado.
- [ ] **c)** $\Theta(n^3)$, porque sus cotas asintóticas superior e inferior coinciden exactamente en orden cúbico.
- [ ] **d)** $\mathcal{O}(5n^3)$, porque debe conservar el coeficiente constante multiplicativo para distinguirla del caso lineal.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 2 (Errores Comunes de Análisis)
¿Cuál de las siguientes expresiones o afirmaciones representa un uso **CORRECTO** de la notación asintótica?

- [ ] **a)** "Este algoritmo de búsqueda tiene complejidad $\mathcal{O}(1)$ en el mejor caso, garantizando un techo mínimo".
- [ ] **b)** "El algoritmo requiere exactamente $\mathcal{O}(5n^2)$ operaciones, manteniendo el coeficiente dominante para mayor precisión".
- [ ] **c)** "Un algoritmo $\mathcal{O}(n \log n)$ siempre es más rápido en tiempo de ejecución que uno $\mathcal{O}(n^2)$ para $n = 5$".
- [ ] **d)** "En el análisis asintótico se descartan constantes multiplicativas y términos de menor orden, empleando $\Theta$ cuando coinciden las cotas".

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 3 (Conteo de Bucles)
¿Cuál es la complejidad temporal del siguiente fragmento de código en C++?

```cpp
for (int i = 0; i < n; i++) {
    for (int j = 0; j < i; j++) {
        sum++;
    }
}
```

- [ ] **a)** $\Theta(n)$, porque el índice interno `j` depende directamente de `i` y solo avanza en una pasada lineal.
- [ ] **b)** $\Theta(n^2)$, porque la suma triangular de iteraciones internas es $\frac{n(n - 1)}{2}$, de orden cuadrático.
- [ ] **c)** $\Theta(n \log n)$, porque en cada iteración del ciclo externo el límite del ciclo interno se reduce a la mitad.
- [ ] **d)** $\Theta(n^3)$, porque al combinarse dos ciclos anidados dependientes el término dominante se eleva al cubo.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 4 (Cuadráticos y Costo de Swaps)
Si se necesita ordenar un arreglo pequeño de estructuras muy pesadas en bytes, donde copiar o intercambiar elementos en memoria resulta extremadamente costoso frente a comparar sus claves, ¿qué algoritmo cuadrático garantiza a lo sumo $\mathcal{O}(n)$ intercambios incluso en el peor caso?

- [ ] **a)** *Selection Sort*, porque busca la posición del mínimo en cada pasada y efectúa como máximo un intercambio por iteración externa.
- [ ] **b)** *Bubble Sort* (con bandera), porque al detectar elementos adyacentes desordenados reduce a un único intercambio las inversiones totales.
- [ ] **c)** *Insertion Sort*, porque desplaza elementos de a una posición evitando completamente las escrituras cuando la entrada está invertida.
- [ ] **d)** *Shell Sort*, porque al utilizar incrementos decrecientes ejecuta siempre menos de $n$ movimientos totales en cualquier arreglo.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 5 (Shell Sort y Secuencias de Gap)
¿Por qué *Shell Sort* implementado con la secuencia de incrementos `gap = n/2, n/4, ..., 1` (potencias de 2) puede degradarse a $\mathcal{O}(n^2)$ en el peor caso?

- [ ] **a)** Porque cada pasada de inserción reserva un arreglo auxiliar de tamaño $\mathcal{O}(n)$ que duplica el trabajo de copiado.
- [ ] **b)** Porque la división entera por `2` impide que la brecha alcance el valor `gap = 1` en arreglos de tamaño impar.
- [ ] **c)** Porque los elementos en posiciones pares e impares no se comparan ni se mezclan entre sí hasta la pasada final `gap = 1`.
- [ ] **d)** Porque al elegir siempre el primer elemento como pivote el árbol de llamadas recursivas degenera en una cadena lineal.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 6 (Estabilidad y Espacio en Merge Sort)
Respecto a *Merge Sort*, ¿cuál de las siguientes afirmaciones es **VERDADERA**?

- [ ] **a)** Ordena *in-place* usando $\mathcal{O}(1)$ de memoria auxiliar, aunque su peor caso puede degradarse a $\mathcal{O}(n^2)$.
- [ ] **b)** Garantiza complejidad $\Theta(n \log n)$ en todos los casos y es estable, pero **no** es *in-place* porque requiere $\mathcal{O}(n)$ de memoria adicional.
- [ ] **c)** Es un algoritmo inestable por defecto cuyo mejor caso desciende a $\mathcal{O}(n)$ cuando el arreglo ya viene ordenado.
- [ ] **d)** Concentra su trabajo pesado al dividir mediante un pivote durante la ida y omite la etapa de combinación en el retorno.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 7 (Heap Sort — Modelo Examen ARK)
En un *Max-Heap* implementado de forma implícita dentro de un arreglo (indexado desde `0`), ¿cuál es la complejidad temporal de construir el heap inicial (Fase 1), la complejidad total del algoritmo (Fase 1 + Fase 2 de extracciones) y cuánta memoria auxiliar requiere *Heap Sort*?

- [ ] **a)** Construcción en $\mathcal{O}(n^2)$, ordenamiento total en $\mathcal{O}(n^2)$ en el peor caso y espacio auxiliar $\mathcal{O}(n)$.
- [ ] **b)** Construcción en $\mathcal{O}(\log n)$, ordenamiento total garantizado en $\Theta(n)$ y espacio auxiliar $\mathcal{O}(n)$.
- [ ] **c)** Construcción en $\mathcal{O}(n \log n)$, ordenamiento total con peor caso $\mathcal{O}(n^2)$ y espacio auxiliar $\mathcal{O}(\log n)$.
- [ ] **d)** Construcción en $\mathcal{O}(n)$, ordenamiento total garantizado en $\Theta(n \log n)$ y espacio auxiliar $\mathcal{O}(1)$ (*in-place*).

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 8 (Peor Caso y Mejoras de Quick Sort)
¿Cuál de las siguientes situaciones provoca el peor caso $\mathcal{O}(n^2)$ en *Quick Sort* clásico (eligiendo siempre el último elemento como pivote) y qué optimización lo previene?

- [ ] **a)** Un arreglo ya ordenado o ordenado de forma inversa, lo cual se mitiga eligiendo el pivote mediante **Mediana de Tres**.
- [ ] **b)** Un arreglo con valores aleatorios uniformemente distribuidos, lo cual se mitiga reemplazando la partición por búsqueda lineal.
- [ ] **c)** Un arreglo cuya longitud es potencia exacta de dos, lo cual se mitiga tomando siempre el primer elemento como pivote fijo.
- [ ] **d)** Un arreglo desordenado de menos de 20 elementos, lo cual se mitiga seleccionando el máximo absoluto como pivote.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 9 (Comparación de Algoritmos Adaptativos)
Dado un arreglo que ya se encuentra completamente ordenado de menor a mayor, ¿qué par de algoritmos presenta un mejor caso lineal $\mathcal{O}(n)$ gracias a su comportamiento adaptativo?

- [ ] **a)** *Selection Sort* y *Heap Sort*.
- [ ] **b)** *Insertion Sort* y *Bubble Sort* (con bandera de corte temprano).
- [ ] **c)** *Merge Sort* y *Quick Sort* clásico.
- [ ] **d)** *Selection Sort* y *Merge Sort*.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 10 (Selección por Parámetros — Tabla 7)
Un sistema embebido crítico de tiempo real cuenta con memoria RAM muy restringida y debe ordenar grandes volúmenes de datos ($n \ge 100{,}000$) garantizando un tiempo acotado sin riesgo de peor caso cuadrático ni desbordamiento de pila. ¿Qué algoritmo de ordenamiento es el más adecuado?

- [ ] **a)** *Quick Sort* recursivo clásico (tomando el último elemento como pivote), por garantizar $\mathcal{O}(n \log n)$ en el peor caso.
- [ ] **b)** *Merge Sort* estándar, por ejecutarse completamente *in-place* con espacio extra $\mathcal{O}(1)$ en arreglos contiguos.
- [ ] **c)** *Heap Sort*, porque garantiza $\Theta(n \log n)$ en todos los casos usando solo $\mathcal{O}(1)$ de memoria adicional (*in-place*).
- [ ] **d)** *Bubble Sort* con bandera de corte temprano, por ofrecer cota asintótica inferior y superior $\Theta(n)$ para cualquier entrada grande.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]
