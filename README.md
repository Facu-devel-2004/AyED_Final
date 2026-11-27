# Algoritmos y Estructuras de Datos (AyED)

Repositorio de estudio de la materia **Algoritmos y Estructuras de Datos (AyED)**. Reúne apuntes teóricos en Markdown, ejemplos de código en C++ y ejercicios prácticos y teóricos organizados por módulos.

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
└── Modulo_2/
    ├── Capitulo_1/
    ├── Capitulo_2/
    ├── Capitulo_3/
    ├── Capitulo_4/
    ├── Capitulo_5/
    ├── Ejercicios_Practicos/
    └── Ejercicios_Teoricos/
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
