# Módulo 8 — Simulacros de Examen Final Libre (AyED - FCEFyN UNC)

Entorno de entrenamiento y evaluación para el **Examen Final Libre de Algoritmos y Estructuras de Datos** en **C++11** (`g++ -std=c++11 -Wall -Wextra`). Cada simulacro replica la modalidad real de **FCEFyN Virtual (CodeRunner + Cuestionario Teórico)** bajo un límite estricto de **120 minutos**.

---

## Estructura de cada simulacro y grilla de puntuación

| Componente | Archivo | Contenidos principales | Puntaje |
| :--- | :--- | :--- | :---: |
| Hoja de Examen | `ENUNCIADO.md` | Consignas formales, firmas, restricciones y ejemplos | — |
| Problema 1 (Lineales / Fundamentos) | `p1_lineales.cpp` | Listas, Pilas, Colas, Recursión, STL, Ordenamiento / POO | **20 pts** |
| Problema 2 (Árboles) | `p2_arboles.cpp` | ABB, Balanceo, Validación Heap/ABB, Rango/LCA, AVL | **25 pts** |
| Problema 3 (Grafos) | `p3_grafos.cpp` | BFS, DFS, Componentes, Kahn, Dijkstra, Kruskal, Grilla 2D | **25 pts** |
| Evaluación Teórica | `p4_teoria.cpp` | 5 preguntas conceptuales y de trazas (6 pts c/u) | **30 pts** |
| **Total del Examen** | — | **70 pts Práctica + 30 pts Teoría** (aprobación mínima **60 / 100**) | **100 pts** |

---

## Resumen de los 5 exámenes disponibles

| # | Carpeta | Enfoque | Ejes evaluados |
| :---: | :--- | :--- | :--- |
| 1 | `final_01_ark_systems` | Fiel al Modelo Real ARK-Systems | `queue`/`stack` + lista enlazada manual con `new`/`delete`, ABB balanceado `|hI - hD| <= 2`, grafo no dirigido (BFS conexidad + DFS ciclos), trazas y complejidad |
| 2 | `final_02_conae_marte` | Fiel al Modelo Real CONAE-Marte + Parcial 1 | Herencia de `queue<T>` + recursión no destructiva, BST estricto `|hI - hD| <= 1`, grafo `map<string, vector<string>>` + `set` + DFS, hashing y punteros |
| 3 | `final_03_sanatorio_iot` | Fiel a Parciales 1 + 2 Integrados | Cola con dos `stack<int>`, deduplicación en pila, validación global ABB y Max-Heap, BFS distancia mínima sobre `list<int>*`, polimorfismo y sorting |
| 4 | `final_04_desafio_infraestructura` | Nivel Desafío I | Cola circular modular sin contador, Merge Sort estable sobre registros, ABB completo (borrado 3 casos, rango con poda, LCA), DAG Kahn y Dijkstra con parada |
| 5 | `final_05_desafio_integrador_total` | Nivel Desafío II (Integrador Total) | POO polimórfica, balanceo `()[]{}`, inserción por posición en lista, AVL con 4 rotaciones, MST Kruskal (Union-Find) y BFS en grilla 2D; bitsets, B+, Splay, interpolación, Euler/TSP |

---

## Uso del cronómetro y compilación

Ejecuta `./cronometro.sh` desde esta carpeta (`Modulo_8/`):

1. **Iniciar el simulacro** (arranca la cuenta regresiva de 120:00):
   ```bash
   ./cronometro.sh iniciar 1
   ```
2. **Consultar tiempo restante y compilar/testear progreso de `p1`, `p2` y `p3`**:
   ```bash
   ./cronometro.sh estado 1
   ```
3. **Compilar y probar un ejercicio individual** dentro de la carpeta del examen:
   ```bash
   cd final_01_ark_systems
   make p1 && ./p1_lineales
   make p2 && ./p2_arboles
   make p3 && ./p3_grafos
   make teoria && ./p4_teoria
   ```
4. **Evaluar el intento completo al terminar** (ejecuta `p1`, `p2` y `p3` con timeout de 3s y ofrece lanzar `p4_teoria`):
   ```bash
   ./cronometro.sh evaluar 1
   ```
5. **Reiniciar un simulacro** (borra timestamp y binarios compilados, conservando tu código):
   ```bash
   ./cronometro.sh reiniciar 1
   ```

> **Reglas de simulación:** No modifiques `main()` ni las firmas de los métodos provistos, mantené `using namespace std;` (sin usar `std::`), y verificá que tu código compile sin warnings bajo `g++ -std=c++11 -Wall -Wextra`.

---

## Registro personal de intentos

| Fecha | Examen (#) | Tiempo usado (MM:SS) | P1 (/20) | P2 (/25) | P3 (/25) | Teoría (/30) | Total (/100) | Estado | Errores a corregir / Notas |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| ____-__-__ | 1 | __:__ | __.__ | __.__ | __.__ | __ | __.__ | — | |
| ____-__-__ | 2 | __:__ | __.__ | __.__ | __.__ | __ | __.__ | — | |
| ____-__-__ | 3 | __:__ | __.__ | __.__ | __.__ | __ | __.__ | — | |
| ____-__-__ | 4 | __:__ | __.__ | __.__ | __.__ | __ | __.__ | — | |
| ____-__-__ | 5 | __:__ | __.__ | __.__ | __.__ | __ | __.__ | — | |
