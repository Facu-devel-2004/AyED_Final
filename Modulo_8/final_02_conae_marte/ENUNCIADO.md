# Examen Final Libre — Simulacro 02: CONAE-Marte

- **Materia:** Algoritmos y Estructuras de Datos (FCEFyN - UNC)
- **Lenguaje:** C++11 (`g++ -std=c++11 -Wall -Wextra`)
- **Duración máxima:** 120 minutos
- **Puntaje total:** 100 puntos (70 pts Práctica + 30 pts Teoría) — **Aprobación mínima: 60 puntos**

---

## Reglas generales de evaluación

1. No modifiques las firmas públicas ni los atributos provistos en las clases.
2. No modifiques la función `main()` de los archivos de práctica.
3. Todo archivo `.cpp` debe usar `using namespace std;` (sin prefijo `std::`) y compilar limpio con `-std=c++11 -Wall -Wextra`.
4. Preserva la integridad de las estructuras cuando se requiera consulta no destructiva.

---

## Ejercicio 1 — Consola de Telemetría `ColaDeComandos` (`p1_lineales.cpp`, 20 pts)

La consola de telemetría de la misión **CONAE-Marte** hereda de `queue<Comando>` para administrar comandos con `id` y `prioridad`.

### Consigna
Implementa en `class ColaDeComandos`:
- `int contarCriticosRecursivo(int nivelMin)`: cuenta recursivamente (apoyándose en un helper privado) cuántos comandos tienen `prioridad >= nivelMin`, **sin destruir ni alterar el orden FIFO original de la cola**.
- `int obtenerPrimerCriticoIterativo(int nivelMin)`: recorre iterativamente la cola y retorna el `id` del primer comando con `prioridad >= nivelMin` (o `-1` si ninguno cumple), **preservando intacta la cola original**.

### Ejemplo de prueba
- Cola: `[(501, 2), (502, 7), (503, 4), (504, 9), (505, 6)]`, `nivelMin = 6`
- Salida esperada: `contarCriticosRecursivo(6) == 3`, `obtenerPrimerCriticoIterativo(6) == 502`, y la cola conserva el orden exacto `[501, 502, 503, 504, 505]`.

---

## Ejercicio 2 — Balanceo Estricto en `BST` (`p2_arboles.cpp`, 25 pts)

La computadora de descenso verifica si su árbol binario de decisiones (`BST`) cumple el criterio estricto de balanceo.

### Consigna
Implementa en `class BST`:
- Constructor `BST(Nodo* r)`: inicializa la raíz del árbol.
- Helper privado recursivo `int esBalanceadoRecursivo(Nodo* nodo)` y método público `bool esBalanceado()`.

### Reglas y restricciones
- Un árbol binario se considera balanceado si para **cada nodo** se cumple `|altura(izquierdo) - altura(derecho)| <= 1` y ambos subárboles están balanceados.
- Un árbol vacío (`nullptr`) se considera balanceado (`true`).

### Ejemplo de prueba
- Árbol `50(25(12(6,-), 38), 75(-, 88(-, 96)))`
- Salida esperada: `No` (`false`).

---

## Ejercicio 3 — Red de Buses CAN/I2C `RedDeSensores` (`p3_grafos.cpp`, 25 pts)

Los módulos y sensores de la nave se vinculan mediante una red representada en un mapa de adyacencia (`map<string, vector<string>> grafo`).

### Consigna
Implementa en `class RedDeSensores`:
- `void agregarConexion(const string& a, const string& b)`: registra una conexión no dirigida (bidireccional) entre ambos nodos.
- `bool estanConectados(const string& a, const string& b)`: indica si existe conexión directa entre `a` y `b`, **sin insertar claves inexistentes en el `map`**.
- `int alcanzablesDesde(const string& inicio)`: calcula la cantidad de módulos alcanzables desde `inicio` (incluyéndolo) usando **DFS recursivo** (`dfs`) y un `set<string>` de visitados.

### Ejemplo de prueba
- Conexiones en cadena `"OBC"-"Radar"`, `"Radar"-"Giroscopio"`, `"Giroscopio"-"Propulsor"`
- Salida esperada: `alcanzablesDesde("OBC") == 4`, `alcanzablesDesde("Desconocido") == 1`.

---

## Ejercicio 4 — Evaluación Teórica (`p4_teoria.cpp`, 30 pts)

Cuestionario interactivo de 5 preguntas (6 puntos cada una) sobre disciplina FIFO, inserción en lista enlazada con puntero local, desreferenciación de `nullptr`, recorridos en ABB y fundamentos de Tablas Hash.

Compila y ejecuta con:
```bash
make teoria && ./p4_teoria
```
