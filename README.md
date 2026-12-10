# Algoritmos y Estructuras de Datos (AyED)

Repositorio de estudio de la materia **Algoritmos y Estructuras de Datos (AyED)**. Reúne apuntes teóricos en Markdown, ejemplos de código en C++, ejercicios prácticos y teóricos, y simulacros de examen final libre organizados por módulos.

## Estructura del repositorio

```text
AyED/
├── README.md
├── Modulo_1/
│   ├── Capitulo_1/
│   ├── Capitulo_2/
│   ├── Capitulo_3/
│   ├── Capitulo_4/
│   ├── Capitulo_5/
│   ├── Capitulo_6/
│   ├── Ejercicios_Practicos/
│   └── Ejercicios_Teoricos/
├── Modulo_2/
│   ├── Capitulo_1/
│   ├── Capitulo_2/
│   ├── Capitulo_3/
│   ├── Capitulo_4/
│   ├── Capitulo_5/
│   ├── Ejercicios_Practicos/
│   └── Ejercicios_Teoricos/
├── Modulo_3/
│   ├── Capitulo_1/
│   ├── Capitulo_2/
│   ├── Capitulo_3/
│   ├── Capitulo_4/
│   ├── Capitulo_5/
│   ├── Capitulo_6/
│   ├── Capitulo_7/
│   ├── Ejercicios_Practicos/
│   └── Ejercicios_Teoricos/
├── Modulo_4/
│   ├── Capitulo_1/
│   ├── Capitulo_2/
│   ├── Capitulo_3/
│   ├── Capitulo_4/
│   ├── Capitulo_5/
│   ├── Ejercicios_Practicos/
│   └── Ejercicios_Teoricos/
├── Modulo_5/
│   ├── Capitulo_1/
│   ├── Capitulo_2/
│   ├── Capitulo_3/
│   ├── Ejercicios_Practicos/
│   └── Ejercicios_Teoricos/
├── Modulo_6/
│   ├── Capitulo_1/
│   ├── Capitulo_2/
│   ├── Capitulo_3/
│   ├── Capitulo_4/
│   ├── Ejercicios_Practicos/
│   └── Ejercicios_Teoricos/
├── Modulo_7/
│   ├── Capitulo_1/
│   ├── Capitulo_2/
│   ├── Capitulo_3/
│   ├── Capitulo_4/
│   ├── Capitulo_5/
│   ├── Capitulo_6/
│   ├── Capitulo_7/
│   ├── Ejercicios_Practicos/
│   └── Ejercicios_Teoricos/
└── Modulo_8/
    ├── README_SIMULACROS.md
    ├── cronometro.sh
    ├── final_01_ark_systems/
    ├── final_02_conae_marte/
    ├── final_03_sanatorio_iot/
    ├── final_04_desafio_infraestructura/
    └── final_05_desafio_integrador_total/
```

## Módulos

### Módulo 1 — Fundamentos de C++, Gestión de Memoria y POO (`Modulo_1/`)

Introduce las bases del lenguaje C++, la organización de datos en memoria y la Programación Orientada a Objetos a lo largo de seis capítulos, ejercicios prácticos y evaluaciones teóricas:

- **Tipos de Datos y TAD**: diferencia entre tipos primitivos/compuestos, estructuras de datos y Tipos Abstractos de Datos (TAD).
- **Punteros y Aritmética de Punteros**: operadores `&`, `*`, `nullptr`, manejo de direcciones y recorrido de arreglos mediante aritmética de punteros.
- **Pasaje de Parámetros y Memoria**: comparación entre pasaje por valor, puntero y referencia, junto con el uso de memoria **Stack** y **Heap** (`new` / `delete` / `delete[]`).
- **Estructuras Anidadas**: definición de `struct` y reglas de acceso con `.` y `->` en Stack, Heap, arreglos dinámicos y funciones.
- **Punteros a Funciones**: uso de *callbacks* para parametrizar algoritmos (como criterios de ordenamiento).
- **Programación Orientada a Objetos (POO)**: encapsulamiento, constructores/destructores, composición de clases, herencia pública, polimorfismo y clases abstractas.
- **Ejercicios Prácticos (`Ejercicios_Practicos/`)**: prácticas en C++ que integran punteros y memoria dinámica, composición de clases, herencia y polimorfismo.
- **Ejercicios Teóricos (`Ejercicios_Teoricos/`)**: guía de desarrollo y trazas de memoria, cuestionario tipo examen, corrección con devolución y simulador interactivo en C++.

### Módulo 2 — Recursividad y Pila de Ejecución (`Modulo_2/`)

Desarrolla el pensamiento recursivo, el funcionamiento interno de la pila de llamadas y el análisis de complejidad a lo largo de cinco capítulos, ejercicios prácticos y evaluaciones teóricas:

- **Fundamentos de la Recursividad**: definición, componentes obligatorios (caso base y paso inductivo), reglas formales de corrección y diferencia entre recursión directa e indirecta (mutua).
- **Pila de Ejecución (*Call Stack*)**: gestión LIFO de llamadas, estructura de los registros de activación (*stack frames*) y causas del desbordamiento de pila (*Stack Overflow*).
- **Camino de Ida vs. Camino de Retorno**: impacto de la ubicación de instrucciones durante el apilado y desapilado en funciones `void` sobre arreglos y cadenas con punteros.
- **Recursión Lineal sobre Vectores y Enteros**: funciones con valor de retorno (`suma`, `mayor`, multiplicación por sumas sucesivas), degradación de complejidad por llamadas redundantes y el error clásico de `--n` frente a `n - 1`.
- **Recursión Múltiple y Complejidad**: árboles de llamadas, explosión exponencial por recomputación (Fibonacci), estrategia *Divide y Vencerás* en Torres de Hanói y contraste entre complejidad temporal (`O(2^n)`) y espacial (`O(n)`).
- **Ejercicios Prácticos (`Ejercicios_Practicos/`)**: prácticas en C++ sobre recursión lineal y manejo de pila, Torres de Hanói, Fibonacci recursivo vs. iterativo, recursión mutua y *helpers* privados recursivos sobre colas y listas enlazadas.
- **Ejercicios Teóricos (`Ejercicios_Teoricos/`)**: guía de desarrollo teórico y trazas manuales, cuestionario tipo examen y simulador interactivo en C++.

### Módulo 3 — Estructuras de Datos Lineales, Plantillas y STL (`Modulo_3/`)

Aborda la programación genérica con plantillas, las estructuras de datos lineales dinámicas y estáticas, y el uso de la Biblioteca Estándar de Plantillas (STL) a lo largo de siete capítulos, ejercicios prácticos y evaluaciones teóricas:

- **Programación Genérica y Plantillas (*Templates*)**: sintaxis básica (`template <class T>` y `template <typename T>`), instanciación de plantillas de clases y parámetros no-tipo en tiempo de compilación.
- **Arreglos vs. Listas Enlazadas**: comparación de estructuras lineales según disposición en memoria, tamaño dinámico, acceso aleatorio (`O(1)`) frente a secuencial (`O(n)`), inserción/borrado local y sobrecarga de punteros.
- **Listas Simplemente Enlazadas**: diseño de `Nodo<T>` y `Lista<T>` con nodo centinela, visión recursiva (`cabeza()` y `resto()`), recorridos, operaciones fundamentales (`add`, `size`, `last`, `borrar`, `borrar_last`, `concat`, `esta`), inserción ordenada (`addOrdenado`), eliminación por valor (`borrarDato`) e inserción en posición.
- **Variantes de Listas**: listas doblemente enlazadas (enlaces `adelante` y `atras`, inserción después de un nodo y casos de eliminación) y listas circulares (nodo de acceso `lc`, recorrido sin bucle infinito y casos borde de borrado).
- **Pilas (*Stacks*)**: disciplina LIFO, comparativa entre implementación estática sobre arreglo y dinámica por herencia de `Lista<T>`, y algoritmo de balanceo de delimitadores `{[()]}` con detección de los tres tipos de error.
- **Colas (*Queues*)**: disciplina FIFO, cola dinámica con un puntero (`czo`, `O(n)` al desencolar) frente a dos punteros (`inicio` y `final`, `O(1)`), y cola circular sobre arreglo con aritmética modular (`% MAX`) y celda libre de separación.
- **Biblioteca Estándar de Plantillas (STL)**: contenedores de secuencia (`vector`, `deque`, `list`, `forward_list`), iteradores, algoritmos genéricos y adaptadores de contenedores (`stack`, `queue`, `priority_queue`).
- **Ejercicios Prácticos (`Ejercicios_Practicos/`)**: prácticas en C++ sobre `Lista<T>` con nodo centinela y `ListaDoble`, pila sobre arreglo con balanceo de expresiones, cola circular y cola dinámica `O(1)`, patrones clásicos de parcial con adaptadores STL (`MiCola` con dos pilas, palíndromos y sistema *Undo/Redo*) y ejercicio integrador estilo examen final libre.
- **Ejercicios Teóricos (`Ejercicios_Teoricos/`)**: guía de desarrollo teórico y trazas manuales, cuestionario tipo examen y simulador interactivo en C++.

### Módulo 4 — Análisis de Algoritmos y Métodos de Ordenamiento (`Modulo_4/`)

Presenta las herramientas formales para analizar la complejidad asintótica y los principales algoritmos de ordenamiento internos, desde métodos cuadráticos hasta enfoques log-lineales, a lo largo de cinco capítulos, ejercicios prácticos y evaluaciones teóricas:

- **Análisis de Algoritmos y Complejidad Asintótica**: limitaciones del análisis empírico, concepto de operación básica, notaciones formales (`O`, `Ω`, `Θ`), propiedades algebraicas, patrones clásicos de conteo en bucles, jerarquía de tasas de crecimiento y errores frecuentes.
- **Fundamentos y Propiedades del Ordenamiento (*Sorting*)**: ordenamiento interno frente a externo y atributos clave de diseño: estabilidad (*Stable*), ejecución en el lugar (*In-Place*) y adaptatividad.
- **Ordenamientos Cuadráticos (`O(n^2)`)**: funcionamiento e implementación en C++ de *Bubble Sort* (con corte temprano por bandera), *Selection Sort* y *Insertion Sort*.
- **Ordenamiento de Shell (*Shell Sort*)**: método de incrementos decrecientes aplicando inserción sobre sublistas separadas por una brecha (*gap*) decreciente (`gap = int(gap / 2.2)`) hasta la pasada final con `gap = 1`.
- **Ordenamientos Log-Lineales (`O(n log n)`)**: *Merge Sort* (*Divide y Vencerás* con fusión en el retorno), *Heap Sort* (construcción de *Max-Heap* implícito en arreglo y extracciones iterativas con `heapify`) y *Quick Sort* (partición por pivote, análisis de complejidad promedio frente al peor caso `O(n^2)` y profundidad de pila).
- **Ejercicios Prácticos (`Ejercicios_Practicos/`)**: prácticas en C++ sobre instrumentación de métricas (comparaciones y movimientos) en algoritmos cuadráticos y *Shell Sort*, implementación de *Merge Sort* (con prueba de estabilidad sobre registros) y *Heap Sort*, y comparativa entre *Quick Sort* clásico y optimizado (mediana de tres e hibridación con *Insertion Sort*).
- **Ejercicios Teóricos (`Ejercicios_Teoricos/`)**: guía de desarrollo teórico y trazas manuales, cuestionario tipo examen y simulador interactivo en C++.

### Módulo 5 — Estructuras No Lineales Jerárquicas: Árboles (`Modulo_5/`)

Introduce las estructuras de datos jerárquicas y no lineales, sus clasificaciones, aplicaciones clásicas y el diseño de Árboles Binarios de Búsqueda a lo largo de tres capítulos, ejercicios prácticos y evaluaciones teóricas:

- **Fundamentos y Terminología de Árboles**: definición de árbol frente a estructuras lineales y grafos, jerarquía sin ciclos y conceptos esenciales (raíz, padre, hijos, hermanos, hojas, nodos internos, subárboles, caminos, profundidad/nivel y altura).
- **Tipos de Árboles y Aplicaciones Clásicas**: árboles generales, m-arios y binarios; diferencia entre árbol binario lleno (*Full*) y completo (*Complete*); y aplicaciones clásicas como árboles de expresión (notaciones prefija, infija y posfija) y árboles de Huffman (códigos libres de prefijos).
- **Árboles Binarios de Búsqueda (ABB / BST)**: definición recursiva y propiedad global de orden, ventajas frente a arreglos ordenados, riesgo de degeneración (`O(log n)` a `O(n)`), recorridos en profundidad (preorden, inorden y posorden) y por niveles (BFS con `queue`), y los tres casos de eliminación (hoja, un hijo y dos hijos mediante predecesor o sucesor inorden).
- **Ejercicios Prácticos (`Ejercicios_Practicos/`)**: prácticas en C++ sobre implementación completa de `ABB<T>`, árbol `AVL` con factor de balance y rotaciones simples/dobles (`LL`, `RR`, `LR`, `RL`), cola de prioridad (`Max-Heap` sobre arreglo) con validaciones de montículo y de ABB tipo parcial, y ejercicios integradores estilo examen final (verificación de balanceo con tolerancia `<= 2` y estricta `<= 1` en `O(n)`, conteo con poda y ancestro común más bajo `LCA`).
- **Ejercicios Teóricos (`Ejercicios_Teoricos/`)**: guía de desarrollo teórico y trazas manuales, cuestionario tipo examen y simulador interactivo en C++.

### Módulo 6 — Algoritmos de Búsqueda, Tablas Hash, Conjuntos y Diccionarios (`Modulo_6/`)

Aborda los criterios y algoritmos clásicos y avanzados de búsqueda, el diseño de tablas de dispersión con manejo de colisiones y las estructuras asociativas (conjuntos, bolsas y diccionarios) a lo largo de cuatro capítulos, ejercicios prácticos y evaluaciones teóricas:

- **Fundamentos y Restricciones de la Búsqueda**: criterios de evaluación (complejidad temporal, espacial y frecuencia de consultas frente al costo de preprocesamiento), restricciones de orden y tipo de acceso (aleatorio, secuencial y jerárquico) y árbol de decisión para elegir el método adecuado.
- **Algoritmos de Búsqueda Clásicos y Avanzados**: búsqueda lineal (`O(n)`), búsqueda binaria iterativa (`O(1)` en espacio) y recursiva (`O(log n)`), búsqueda en ABB y árboles balanceados, y búsqueda por interpolación (`O(log(log n))` en distribuciones uniformes frente a `O(n)` en el peor caso).
- **Tablas de Dispersión (*Hash Tables*)**: definición del TDA (`O(1)` promedio), factor de carga (`λ = N / M`), propiedades de una función hash, resolución de colisiones por dispersión abierta (encadenamiento) y dispersión cerrada (sondeo lineal, cuadrático y doble dispersión), y manejo del borrado lógico mediante estados `VACIO`, `OCUPADO` y `BORRADO`.
- **Conjuntos (*Set*), Bolsas (*Multiset*) y Diccionarios (*Map*)**: definición del TAD Conjunto (elementos únicos sin índice) frente a Bolsa (con duplicados) y sus seis operaciones fundamentales (pertenencia, unión, intersección, diferencia, subconjunto y cardinalidad).
- **Ejercicios Prácticos (`Ejercicios_Practicos/`)**: prácticas en C++ con comparativa de comparaciones entre búsqueda lineal, binaria (iterativa y recursiva) e interpolación; funciones hash para cadenas (suma ASCII vs. polinomial) con `HashAbierta` y `HashCerrada` de tres estados; y operaciones sobre `set`, `unordered_set`, diccionarios de frecuencias (`map`/`unordered_map`) y conjuntos de bits (`bitset<8>` y máscaras *bitwise*).
- **Ejercicios Teóricos (`Ejercicios_Teoricos/`)**: guía de desarrollo teórico y trazas manuales, cuestionario tipo examen y simulador interactivo en C++.

### Módulo 7 — Teoría y Algoritmos de Grafos (`Modulo_7/`)

Estudia el modelado con grafos, sus representaciones en memoria, los recorridos fundamentales y los algoritmos clásicos sobre redes y caminos a lo largo de siete capítulos, ejercicios prácticos y evaluaciones teóricas:

- **Fundamentos, Definición Formal y Terminología**: definición formal de grafo `G = (V, E)`, clasificación (no dirigido, dirigido y ponderado), grados (`inG`, `outG` y grado total), vértices adyacentes, caminos y ciclos, grafos completos, niveles de conectividad (conexo, fuertemente conexo y débilmente conexo) y puntos de articulación.
- **Representación Computacional de Grafos**: comparación entre matriz de adyacencia (`|V| x |V|`, matriz de pesos y simetría en grafos no dirigidos) y lista de adyacencia (`vector<vector<int>>` o `map<string, vector<string>>`, almacenando aristas salientes en grafos dirigidos).
- **Recorridos de Grafos (BFS y DFS)**: control de nodos visitados para evitar bucles infinitos; búsqueda en anchura (*BFS*, por niveles con cola FIFO en `O(|V| + |E|)` para distancias mínimas en grafos no ponderados), búsqueda en profundidad (*DFS*, con pila implícita o explícita y *backtracking* en `O(|V| + |E|)`) y criterios de elección entre ambos.
- **DAGs y Ordenamiento Topológico**: grafos dirigidos acíclicos (DAG) para modelar dependencias, condiciones de existencia y no unicidad del orden topológico, y algoritmo de Kahn basado en grados de entrada y cola (`O(|V| + |E|)`) con detección de ciclos dirigidos.
- **Árboles de Expansión Mínima (MST)**: propiedades del subgrafo de peso mínimo (`|V| - 1` aristas, unicidad y validez con pesos negativos), algoritmo de Prim (`O(|E| log |V|)` con *Min-Heap* o `O(|V|^2)`) y algoritmo de Kruskal (`O(|E| log |E|)`) apoyado en conjuntos disjuntos (*Union-Find* con compresión de caminos y unión por rango).
- **Caminos Más Cortos, Clausura Transitiva y Redes de Flujo**: algoritmo voraz de Dijkstra (`O((|V| + |E|) log |V|)` para pesos no negativos mediante relajación), Bellman-Ford (`O(|V| · |E|)` con pesos negativos y detección de ciclos negativos), programación dinámica matricial con Warshall (clausura transitiva) y Floyd-Warshall (todos los pares), e introducción al modelado de redes de flujo (capacidades, fuente y sumidero).
- **Circuitos Eulerianos, Ciclos Hamiltonianos y TSP**: contraste entre el problema euleriano (`O(|E|)`, basado en paridad de grados o `inG == outG`) y el hamiltoniano (`O(n!)`, propiedad global); algoritmo de Hierholzer con pila para circuitos eulerianos, búsqueda por *backtracking* para ciclos hamiltonianos y planteo del Problema del Viajante (*TSP*).
- **Ejercicios Prácticos (`Ejercicios_Practicos/`)**: prácticas en C++ con ejercicios estilo examen final sobre conectividad (`BFS`), detección de ciclos (`DFS`) y bipartición por bicoloración (`GrafoARK` y `GrafoBipartito`); red de sensores sobre `map<string, vector<string>>`, distancias mínimas con `BFS` y saltos mínimos de caballo en grilla 2D (`RedDeSensores`, `GrafoDistanciaBFS`); ordenamiento topológico de Kahn y MST con Kruskal (`UnionFind`) y Prim; y caminos mínimos con Dijkstra (reconstrucción de ruta y ruta óptima con dos paradas en cualquier orden) y Floyd-Warshall (`O(V^3)`).
- **Ejercicios Teóricos (`Ejercicios_Teoricos/`)**: guía de desarrollo teórico y trazas manuales, cuestionario tipo examen y simulador interactivo en C++.

### Módulo 8 — Simulacros de Examen Final Libre (`Modulo_8/`)

Ofrece un entorno de entrenamiento y autoevaluación en **C++11** que replica la modalidad del Examen Final Libre (FCEFyN - UNC) con límite estricto de 120 minutos. A diferencia de los módulos anteriores, se organiza en torno a una guía central, un script cronómetro/evaluador y cinco simulacros integradores completos:

- **Guía de Simulacros (`README_SIMULACROS.md`)**: detalla la grilla de puntuación (`100 pts`: `70 pts` de práctica distribuidos en `p1` 20 pts, `p2` 25 pts y `p3` 25 pts, más `30 pts` de teoría; aprobación mínima `60/100`), las reglas de simulación (`g++ -std=c++11 -Wall -Wextra`, `using namespace std;` sin modificar firmas ni `main()`) y una tabla para el registro personal de intentos.
- **Cronómetro y Evaluador (`cronometro.sh`)**: script en Bash con los comandos `iniciar`, `estado`, `evaluar` y `reiniciar` (para los exámenes `1..5`), cuenta regresiva de `120:00`, compilación automática, ejecución de los tres problemas prácticos con *timeout* de 3 segundos, lanzamiento interactivo de `p4_teoria` y cálculo de la nota final.
- **Estructura de cada simulacro (`final_01` a `final_05`)**: cada carpeta reúne la hoja de consignas (`ENUNCIADO.md`), un `Makefile` (`all`, `p1`, `p2`, `p3`, `teoria`, `clean`), tres ejercicios prácticos autocorregibles (`p1_lineales.cpp`, `p2_arboles.cpp` y `p3_grafos.cpp`) y un cuestionario teórico interactivo (`p4_teoria.cpp` con 5 preguntas de 6 pts cada una).
- **Simulacro 01 — ARK-Systems (`final_01_ark_systems/`)**: fiel al modelo real; procesamiento de flujo en `Robot` con `queue`, `stack` y lista simplemente enlazada dinámica (`new`/`delete`), verificación de balanceo en `ABB` con tolerancia `|hI - hD| <= 2`, grafo no dirigido con conectividad (`BFS`) y detección de ciclos (`DFS`), y teoría sobre modelado árbol/grafo, *Max-Heap*, trazas en listas y notación asintótica (`O`, `Ω`, `Θ`).
- **Simulacro 02 — CONAE-Marte (`final_02_conae_marte/`)**: fiel al modelo real y Parcial 1; `ColaDeComandos` heredada de `queue<Comando>` con consultas recursivas e iterativas no destructivas, balanceo estricto en `BST` (`|hI - hD| <= 1`), `RedDeSensores` sobre `map<string, vector<string>>` con `set<string>` y `DFS`, y teoría sobre FIFO, listas enlazadas, `nullptr`, recorridos en ABB y tablas hash.
- **Simulacro 03 — Sanatorio IoT (`final_03_sanatorio_iot/`)**: integración de Parciales 1 y 2; `MiCola` implementada con dos `stack<int>` y deduplicación consecutiva en pila, auditoría estructural en `MonitorArbol` (validación global estricta de ABB y propiedad *Max-Heap*), distancia mínima por `BFS` sobre grafo dinámico `list<int>*` (`GrafoRed`), y teoría sobre colas/pilas, borrado con dos hijos en ABB, polimorfismo con destructores virtuales, ordenamiento y listas de adyacencia dirigidas.
- **Simulacro 04 — Desafío Infraestructura (`final_04_desafio_infraestructura/`)**: nivel desafío I; `ColaCircular` sobre arreglo estático sin contador auxiliar y ordenamiento estable con *Merge Sort* sobre `Paquete`, `TelemetriaABB` (borrado en los 3 casos, búsqueda en rango con poda y ancestro común más bajo `LCA`), ordenamiento topológico de Kahn (`PlanificadorDAG`) y Dijkstra con parada obligatoria (`RedElectrica`), y teoría sobre *Quick Sort*, hash cerrado, rotaciones AVL, Dijkstra vs. Bellman-Ford y Hanói en el *Call Stack*.
- **Simulacro 05 — Desafío Integrador Total (`final_05_desafio_integrador_total/`)**: nivel desafío II; POO polimórfica (`Dispositivo` y derivadas), balanceo de delimitadores `()[]{}` con `stack<char>` e inserción por posición en `ListaSimple`, inserción auto-balanceada en `AVL` con las 4 rotaciones (`LL`, `RR`, `LR`, `RL`), MST con Kruskal y *Union-Find* (admitiendo pesos negativos) y saltos mínimos de caballo con `BFS` en grilla 2D, y teoría sobre `bitset`/*bitwise*, árboles B/B+, Splay/AVL/Rojo-Negro, búsqueda por interpolación y circuitos eulerianos vs. hamiltonianos/TSP.

## Compilación y ejecución

Desde la raíz del repositorio, podés compilar y ejecutar cualquier archivo `.cpp` que cuente con una función `main()` usando `g++`:

```bash
g++ -std=c++17 -Wall -Wextra ruta/al/archivo.cpp -o programa
./programa
```

Por ejemplo:

```bash
g++ -std=c++17 -Wall -Wextra Modulo_1/Ejercicios_Practicos/ej1_punteros_modulos.cpp -o ej1
./ej1
```

### Simulacros del Módulo 8 (`C++11`, `Makefile` y cronómetro)

Los simulacros de `Modulo_8/` utilizan el estándar **C++11** (`-std=c++11 -Wall -Wextra`) y se gestionan mediante `./cronometro.sh` o el `Makefile` incluido en cada examen:

```bash
# Desde Modulo_8/: iniciar, consultar progreso y evaluar el simulacro 1..5
cd Modulo_8
./cronometro.sh iniciar 1
./cronometro.sh estado 1
./cronometro.sh evaluar 1

# O compilar y ejecutar ejercicios individuales dentro de un simulacro
cd Modulo_8/final_01_ark_systems
make p1 && ./p1_lineales
make teoria && ./p4_teoria
```
