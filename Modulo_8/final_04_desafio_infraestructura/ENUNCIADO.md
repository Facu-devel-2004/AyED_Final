# Examen Final Libre — Simulacro 04: Desafío Infraestructura

- **Materia:** Algoritmos y Estructuras de Datos (FCEFyN - UNC)
- **Lenguaje:** C++11 (`g++ -std=c++11 -Wall -Wextra`)
- **Duración máxima:** 120 minutos
- **Puntaje total:** 100 puntos (70 pts Práctica + 30 pts Teoría) — **Aprobación mínima: 60 puntos**

---

## Reglas generales de evaluación

1. No modifiques las firmas públicas ni las estructuras base provistas.
2. No modifiques la función `main()` de los archivos de práctica.
3. Todo archivo `.cpp` debe usar `using namespace std;` (sin prefijo `std::`) y compilar sin advertencias con `-std=c++11 -Wall -Wextra`.

---

## Ejercicio 1 — Controlador Ferroviario (`p1_lineales.cpp`, 20 pts)

### Parte A: `ColaCircular` sobre arreglo estático
Implementa una cola circular sobre el arreglo `int Q[MAX_C]` con `#define MAX_C 6` utilizando únicamente los índices `pi` y `pf` (**sin agregar variable contadora auxiliar**, capacidad útil real = 5 elementos):
- `ColaCircular()`
- `bool vacia()`
- `bool llena()`
- `bool encolar(int x)` (retorna `false` si está llena)
- `bool desencolar()` (retorna `false` si está vacía)
- `int frente()` (retorna `-1` si está vacía)

### Parte B: Clasificación estable con Merge Sort
Implementa `void ordenarEstable(Paquete arr[], int n)` mediante **Merge Sort** ordenando por `prioridad` ascendente y preservando estrictamente el orden original de `idLlegada` ante empates.

### Ejemplo de prueba
- Entrada: `[(30,1), (10,2), (30,3), (20,4), (10,5)]`
- Salida esperada: `[(10,2), (10,5), (20,4), (30,1), (30,3)]`.

---

## Ejercicio 2 — Índice Temporal `TelemetriaABB` (`p2_arboles.cpp`, 25 pts)

### Consigna
Implementa en `class TelemetriaABB`:
- `void borrar(int k)`: eliminación completa en ABB cubriendo los 3 casos (hoja, un hijo, dos hijos).
- `vector<int> buscarEnRango(int a, int b)`: retorna en orden ascendente todas las claves `k` tales que `a <= k <= b` (aplicando poda en las ramas fuera de rango).
- `int ancestroComun(int v1, int v2)`: retorna la clave del Ancestro Común Más Bajo (LCA) asumiendo que `v1` y `v2` existen en el ABB (o `-1` si el árbol está vacío).

### Ejemplo de prueba
- Árbol con `{60, 30, 90, 15, 45, 75, 105, 10, 22, 38, 82}`:
  - `buscarEnRango(22, 82)` -> `[22, 30, 38, 45, 60, 75, 82]`
  - `ancestroComun(10, 38)` -> `30`

---

## Ejercicio 3 — Planificación y Despacho Eléctrico (`p3_grafos.cpp`, 25 pts)

### Parte A: `PlanificadorDAG` (Kahn)
Implementa `vector<int> ordenTopologicoKahn()` sobre un grafo dirigido (`adj`), retornando una secuencia válida de `V` nodos, o vector vacío `{}` si existe algún ciclo dirigido.

### Parte B: `RedElectrica` (Dijkstra con parada obligatoria)
Implementa `int rutaMinimaConParada(int origen, int parada, int destino)` sobre un grafo dirigido ponderado con pesos no negativos usando **Dijkstra**. Retorna el costo mínimo de ir desde `origen` hasta `destino` pasando obligatoriamente por `parada` (o `-1` si algún tramo es inalcanzable).

### Ejemplo de prueba
- En `RedElectrica`, si `0 -> 4` directo cuesta `4` pero pasando por `parada = 2` cuesta `8 + 6 = 14`, `rutaMinimaConParada(0, 2, 4)` debe retornar `14`.

---

## Ejercicio 4 — Evaluación Teórica (`p4_teoria.cpp`, 30 pts)

Cuestionario de 5 preguntas (6 puntos cada una) sobre Quick Sort (mediana de tres e hibridación), Hash con dispersión cerrada (`lambda` y borrado lógico), rotaciones AVL, límites de Dijkstra vs. Bellman-Ford y complejidad temporal/espacial de Hanói en el Call Stack.

Compila y ejecuta con:
```bash
make teoria && ./p4_teoria
```
