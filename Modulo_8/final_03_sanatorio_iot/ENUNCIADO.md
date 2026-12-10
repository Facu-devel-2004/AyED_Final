# Examen Final Libre — Simulacro 03: Sanatorio IoT

- **Materia:** Algoritmos y Estructuras de Datos (FCEFyN - UNC)
- **Lenguaje:** C++11 (`g++ -std=c++11 -Wall -Wextra`)
- **Duración máxima:** 120 minutos
- **Puntaje total:** 100 puntos (70 pts Práctica + 30 pts Teoría) — **Aprobación mínima: 60 puntos**

---

## Reglas generales de evaluación

1. No modifiques los atributos ni las firmas públicas provistas.
2. No modifiques la función `main()` de los archivos de práctica.
3. Todo archivo `.cpp` debe usar `using namespace std;` (sin prefijo `std::`) y compilar sin warnings bajo `-std=c++11 -Wall -Wextra`.

---

## Ejercicio 1 — Gestión de Turnos y Alertas (`p1_lineales.cpp`, 20 pts)

### Parte A: `MiCola` con dos pilas
Implementa la clase `MiCola` simulando una cola FIFO utilizando **únicamente** los dos `stack<int>` privados provistos (`pilaEntrada`, `pilaSalida`):
- `void encolar(int x)`
- `int desencolar()` (retorna `-1` si está vacía)
- `int verFrente()` (retorna `-1` si está vacía)
- `bool estaVacia() const`

### Parte B: Deduplicación en pila
Implementa `void eliminarDuplicadosConsecutivos(stack<int>& miPila)` utilizando una pila auxiliar para eliminar elementos iguales adyacentes manteniendo intacto el orden original de los restantes elementos desde el tope hasta la base.

### Ejemplo de prueba
- Si `miPila` tiene tope `[5, 5, 2, 3, 3, 3, 4]` base, tras `eliminarDuplicadosConsecutivos(miPila)` debe quedar tope `[5, 2, 3, 4]` base.

---

## Ejercicio 2 — Diagnóstico Estructural `MonitorArbol` (`p2_arboles.cpp`, 25 pts)

Los sensores del sanatorio reportan jerarquías de datos que deben ser auditadas estructuralmente antes de procesarse.

### Consigna
Implementa en `class MonitorArbol`:
- `bool validarABB() const`: determina si el árbol cumple la **definición global de ABB estricto** (todo el subárbol izquierdo es estrictamente menor que el nodo y todo el subárbol derecho es estrictamente mayor; sin duplicados). Un árbol vacío retorna `true`.
- `bool esMaxHeap() const`: determina si **todo nodo** posee un valor mayor o igual al de sus hijos existentes. Un árbol vacío retorna `true`.

### Ejemplo de prueba
- Árbol con raíz `10`, hijo izquierdo `5` (con hijo derecho `12`) e hijo derecho `15`: `validarABB()` debe retornar `false`.

---

## Ejercicio 3 — Latencia de Red Hospitalaria `GrafoRed` (`p3_grafos.cpp`, 25 pts)

La red interna del sanatorio se representa mediante un grafo no dirigido con memoria dinámica (`int V; list<int>* adj;`).

### Consigna
Implementa `int GrafoRed::distanciaMinima(int origen, int destino)` usando **BFS** (`queue<int>`) para calcular la mínima cantidad de saltos entre `origen` y `destino`.

### Reglas y casos borde
- Si `origen` o `destino` están fuera de rango (`< 0` o `>= V`), retornar `-1`.
- Si `origen == destino` y el vértice es válido, retornar `0`.
- Si no existe camino entre ambos vértices, retornar `-1`.

### Ejemplo de prueba
- En un grafo donde existen rutas de longitud 2 y 4 entre `0` y `4`, `distanciaMinima(0, 4)` debe retornar `2`.

---

## Ejercicio 4 — Evaluación Teórica (`p4_teoria.cpp`, 30 pts)

Cuestionario de 5 preguntas (6 puntos cada una) sobre cálculos con colas/pilas IoT, borrado en ABB con dos hijos, polimorfismo y destructores virtuales en C++, algoritmos de ordenamiento y listas de adyacencia dirigidas.

Compila y ejecuta con:
```bash
make teoria && ./p4_teoria
```
