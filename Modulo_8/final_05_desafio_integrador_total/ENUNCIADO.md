# Examen Final Libre — Simulacro 05: Desafío Integrador Total

- **Materia:** Algoritmos y Estructuras de Datos (FCEFyN - UNC)
- **Lenguaje:** C++11 (`g++ -std=c++11 -Wall -Wextra`)
- **Duración máxima:** 120 minutos
- **Puntaje total:** 100 puntos (70 pts Práctica + 30 pts Teoría) — **Aprobación mínima: 60 puntos**

---

## Reglas generales de evaluación

1. No modifiques las firmas públicas ni las estructuras base provistas.
2. No modifiques la función `main()` de los archivos de práctica.
3. Todo archivo `.cpp` debe usar `using namespace std;` (sin prefijo `std::`) y compilar sin advertencias bajo `-std=c++11 -Wall -Wextra`.

---

## Ejercicio 1 — Polimorfismo, Balanceo y Lista por Posición (`p1_lineales.cpp`, 20 pts)

### Parte A: POO Polimórfica
Completa las clases derivadas de `Dispositivo` (`SensorTemp`, `SensorPresion`, `Actuador`) sobrescribiendo `tipo() const` para retornar `"TEMP"`, `"PRESION"` y `"ACTUADOR"` respectivamente.

### Parte B: Balanceo de delimitadores
Implementa `bool expresionBalanceada(const string& s)` utilizando `stack<char>` para validar delimitadores `()[]{}` ignorando el resto de los caracteres.

### Parte C: Inserción por posición en `ListaSimple`
Implementa `void ListaSimple::agregarEnPosicion(int valor, int pos)` sobre una lista simplemente enlazada sin centinela:
- Si `pos <= 0`, inserta al inicio.
- Si `pos >= longitud`, inserta al final.
- En otro caso, inserta en el índice `pos` (0-indexado).

### Ejemplo de prueba
- `expresionBalanceada("{[}]")` -> `false`
- Lista `[5, 10]` tras `agregarEnPosicion(7, 1)` -> `[5, 7, 10]`.

---

## Ejercicio 2 — Índice Auto-Balanceado `AVL` (`p2_arboles.cpp`, 25 pts)

### Consigna
Implementa en `class AVL` la inserción auto-balanceada completa (`void insertar(int x)`) junto con sus helpers privados:
- `int getAltura(NodoAVL* n)`
- `int getFB(NodoAVL* n)`
- `NodoAVL* rotarDerecha(NodoAVL* p)`
- `NodoAVL* rotarIzquierda(NodoAVL* p)`
- `NodoAVL* insertarRec(NodoAVL* p, int x)`

### Reglas y restricciones
- Debe manejar correctamente los **4 casos de desbalance (LL, RR, LR, RL)**.
- No insertar claves duplicadas.
- Mantener actualizadas las alturas en cada nodo tras inserciones y rotaciones.

### Ejemplo de prueba
- Inserciones `1..15` en orden estrictamente ascendente:
  - `alturaTotal()` esperado: `4` (no `15`).
  - `preorden()` esperado: `[8, 4, 2, 1, 3, 6, 5, 7, 12, 10, 9, 11, 14, 13, 15]`.

---

## Ejercicio 3 — Cableado Mínimo y Tablero 2D (`p3_grafos.cpp`, 25 pts)

### Parte A: `costoMSTKruskal(int V, vector<Arista> aristas)`
Implementa el algoritmo de **Kruskal con Union-Find** para retornar el costo mínimo de conectar todos los `V` vértices:
- Si `V <= 1`, retorna `0`.
- Si el grafo es disconexo (no se logra conectar con `V - 1` aristas), retorna `-1`.
- Debe soportar aristas con pesos negativos.

### Parte B: `saltosMinimosCaballo(int N, pair<int, int> inicio, pair<int, int> fin)`
Calcula mediante **BFS en grilla 2D** la menor cantidad de saltos de caballo en un tablero `N x N` (coordenadas `0..N-1`). Retorna `-1` si alguna coordenada está fuera de rango o el destino es inalcanzable.

### Ejemplo de prueba
- `saltosMinimosCaballo(8, {0, 0}, {7, 7})` -> `6`.

---

## Ejercicio 4 — Evaluación Teórica (`p4_teoria.cpp`, 30 pts)

Cuestionario de 5 preguntas (6 puntos cada una) sobre operaciones bitwise en `bitset`, Árbol B vs. B+, Splay vs. AVL vs. Rojo-Negro, Búsqueda por Interpolación y Euleriano vs. Hamiltoniano / TSP.

Compila y ejecuta con:
```bash
make teoria && ./p4_teoria
```
