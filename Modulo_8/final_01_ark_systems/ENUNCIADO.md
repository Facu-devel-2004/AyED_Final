# Examen Final Libre — Simulacro 01: ARK-Systems

- **Materia:** Algoritmos y Estructuras de Datos (FCEFyN - UNC)
- **Lenguaje:** C++11 (`g++ -std=c++11 -Wall -Wextra`)
- **Duración máxima:** 120 minutos
- **Puntaje total:** 100 puntos (70 pts Práctica + 30 pts Teoría) — **Aprobación mínima: 60 puntos**

---

## Reglas generales de evaluación

1. No modifiques las firmas de los métodos ni los atributos provistos en las clases.
2. No modifiques la función `main()` de los archivos de práctica.
3. Todo archivo `.cpp` debe usar `using namespace std;` (no utilizar el prefijo `std::`) y compilar sin errores ni advertencias con `-std=c++11 -Wall -Wextra`.
4. Gestiona correctamente la memoria dinámica (`new` / `delete`) para evitar fugas de memoria o accesos inválidos.

---

## Ejercicio 1 — Procesamiento de Flujo en `Robot` (`p1_lineales.cpp`, 20 pts)

El módulo de despacho de **ARK-Systems** recibe enteros en una cola de entrada (`colaEntrada`) y debe priorizar aquellos elementos que igualen o superen un `umbral` dado.

### Consigna
Implementa el método `int Robot::procesarFlujo()` (sin agregar `const` ni `static`) respetando estrictamente las siguientes reglas:

1. Recorrer una copia local de `colaEntrada` **sin modificar el atributo original `colaEntrada`**.
2. Apilar en `pilaUrgentes` todo elemento `x` tal que `x >= umbral`.
3. Si `pilaUrgentes` queda vacía, retornar `-1`.
4. Desapilar todos los elementos de `pilaUrgentes` construyendo explícitamente una lista simplemente enlazada con nodos dinámicos (`new Node(...)`).
5. Recorrer la lista enlazada para hallar el valor máximo, liberar todos sus nodos mediante `delete` y retornar ese máximo.

### Ejemplo de prueba
- Entrada: `colaEntrada = [14, 32, 7, 51, 25, 19]`, `umbral = 20`
- Salida esperada: `51` (y `getColaEntrada()` conserva `[14, 32, 7, 51, 25, 19]`).

---

## Ejercicio 2 — Verificación de Balanceo en `ABB` (`p2_arboles.cpp`, 25 pts)

El árbol histórico de prioridades de **ARK-Systems** se almacena en un Árbol Binario de Búsqueda (`ABB`). Para garantizar tiempos de respuesta aceptables, el sistema tolera un desbalance acotado de hasta 2 niveles entre subárboles.

### Consigna
Implementa en `class ABB` los métodos privados y públicos (sin agregar `const` ni `static`):
- `int altura(Node* t)`: calcula recursivamente la altura del subárbol con raíz `t` (`nullptr` tiene altura `0`).
- `bool check(Node* t)`: verifica recursivamente que **todo nodo** del subárbol cumpla `|altura(t->left) - altura(t->right)| <= 2`.
- `bool esBalanceado()`: retorna `check(root)`.

### Restricciones
- Debe detectar desbalances en cualquier nodo interno del árbol, no solo en la raíz.
- Un árbol vacío se considera balanceado (`true`).

### Ejemplo de prueba
- Inserciones: `{100, 80, 60, 40, 20, 120, 140, 160, 180}`
- Salida esperada: `NO` (`false`), ya que aunque la raíz tiene ambas ramas de altura 4, sus hijos violan la tolerancia máxima de diferencia `<= 2`.

---

## Ejercicio 3 — Red Logística entre Depósitos (`p3_grafos.cpp`, 25 pts)

La red logística entre depósitos se modela como un grafo no dirigido mediante listas de adyacencia (`Grafo`).

### Consigna
Implementa en `class Grafo`:
- `bool esConexo()`: determina si todos los vértices están conectados en una sola componente utilizando **BFS** con `queue<int>`.
- `bool tieneCiclo()`: determina si existe al menos un ciclo en cualquier componente del grafo utilizando **DFS recursivo**.
- `bool dfsCiclo(int u, int padre, vector<bool>& vis)`: helper recursivo de detección de ciclos.

### Restricciones y casos borde
- Si `N == 0`, el grafo se considera **conexo (`true`)** y **sin ciclo (`false`)**.
- Debe detectar ciclos aun cuando el grafo sea disconexo y el ciclo esté fuera de la componente del vértice `0`.

### Ejemplo de prueba
- Grafo con `N = 7` y aristas `(0,1), (1,2), (3,4), (4,5), (5,6), (6,3)`
- Salida esperada: `NC CIC` (`esConexo() == false`, `tieneCiclo() == true`).

---

## Ejercicio 4 — Evaluación Teórica (`p4_teoria.cpp`, 30 pts)

Cuestionario interactivo de 5 preguntas de opción múltiple (6 puntos cada una) sobre modelado estructural (árbol vs. grafo), Max-Heap, trazas de memoria sobre listas enlazadas, complejidad temporal de operaciones en listas y notación asintótica (`O`, `Omega`, `Theta`).

Compila y ejecuta con:
```bash
make teoria && ./p4_teoria
```
