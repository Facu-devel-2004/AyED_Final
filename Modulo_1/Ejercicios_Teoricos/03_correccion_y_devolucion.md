# Corrección y Devolución Teórica — Módulo 1

**Asignatura:** Algoritmos y Estructuras de Datos (FCEFyN - UNC)  
**Modalidad:** Preparación para Examen Final Libre  
**Archivos evaluados:** `01_desarrollo_y_trazas.md` y `02_cuestionario_moodle.md`

---

## Resumen General

- **Cuestionario estilo Moodle (`02_cuestionario_moodle.md`):** **7 / 10** (70% — Aprobado, con 3 errores conceptuales puntuales en P2, P6 y P7 y algunos ajustes necesarios en justificaciones).
- **Desarrollo y trazas (`01_desarrollo_y_trazas.md`):** Buena intuición general en POO y encapsulamiento, pero aparecieron errores clave en **semántica de punteros**, **aritmética de direcciones**, **punteros dobles / referencias a puntero**, **ciclo de vida en Heap** y **destructor virtual** que conviene corregir antes de avanzar al Módulo 2.

---

## 1. Revisión de `01_desarrollo_y_trazas.md`

### Pregunta 1 — TAD, Estructura de Datos y Encapsulamiento

#### 1.a) Diferencia entre Tipo de Dato Primitivo, Estructura de Datos y TAD — ⚠️ Parcialmente completa
- **Lo que está bien:** Distinguiste correctamente los tres niveles (tipos primitivos, organización en memoria y modelo matemático independiente de la implementación).
- **Qué reforzar para un Final:**
  - **Tipo de Dato Primitivo:** Define el **conjunto de valores** que puede tomar una variable junto con el **conjunto de operaciones básicas** soportadas nativamente por el lenguaje (ej. `int`, `char`, `float`, `double`, `bool`, punteros).
  - **Estructura de Datos:** Es una colección organizada de datos caracterizada tanto por **cómo se almacenan** como por **cómo se relacionan sus elementos en memoria** para lograr un procesamiento eficiente en tiempo y espacio.
  - **Tipo Abstracto de Datos (TAD):** Modelo matemático compuesto por una colección de datos y un conjunto de operaciones especificadas de manera independiente de su implementación. Separa la **interfaz (*qué hace*)** de la **implementación (*cómo lo hace*)**.

#### 1.b) `class` en C++ vs. `struct` tradicional en C — ⚠️ Demasiado breve
- **Lo que está bien:** Identificaste el especificador `private` como mecanismo de ocultamiento.
- **Qué faltó (comparación explícita con `struct` en C):**
  - En una `class` de C++ (donde los miembros son **`private` por defecto**), los atributos que forman la implementación interna se declaran `private` y la interacción externa queda restringida a métodos `public` (interfaz: constructores, getters y setters con validación de invariantes).
  - En un `struct` tradicional de **C**, no existen especificadores de acceso (`private`/`public`) ni funciones miembro: todos sus campos quedan expuestos y cualquier código externo puede modificarlos directamente, rompiendo el ocultamiento de la información.

---

### Pregunta 2 — Traza de Punteros y Aritmética de Direcciones

#### 2.a) Tabla de seguimiento — ❌ Error crítico en la columna `x`
Al ejecutar `*px = 7;`, como `px` contiene la dirección de `x` (`px == &x`), desreferenciar `px` y asignar `7` **modifica directamente el valor almacenado en `x`**.

| Instrucción ejecutada | `x` | `y` | `*px` | `*py` |
| :--- | :---: | :---: | :---: | :---: |
| `int *px = &x, *py = &y;` | `55` | `-22` | `55` | `-22` |
| `*px = 7;` | **`7`** | `-22` | `7` | `-22` |
| `py = px;` | **`7`** | `-22` | `7` | `7` |

#### 2.a) ¿Por qué `py = px;` no modifica el valor de `y`? — ❌ Incorrecta
- **Error en tu respuesta:** Decir que `x` e `y` están en un espacio de memoria que no podemos gestionar. Tanto `x` como `y` viven en el Stack y sí podemos modificarlos (de hecho `*px = 7;` modificó a `x`).
- **Respuesta correcta:** `py = px;` es una asignación entre **punteros** (sin el operador `*`). Copia la **dirección de memoria** contenida en `px` (`&x`) dentro de `py`. Por lo tanto, `py` simplemente **deja de apuntar a `y`** y pasa a apuntar a `x`; la memoria de `y` nunca se escribe (para haber modificado `y` habría que haber desreferenciado: `*py = *px;`).

#### 2.b.1) Direcciones finales de `px` y `py` tras el ciclo — ⚠️ Error *off-by-one* en `py`
- **`px`:** Bien la idea. Ni `px[i]` ni `*(px + i)` modifican el valor de `px`, por lo que al terminar el ciclo sigue apuntando a **`&v[0]`** (primer elemento del arreglo).
- **`py`:** **No** queda apuntando al último elemento (`&v[4]`). El ciclo se ejecuta 5 veces (`i = 0, 1, 2, 3, 4`) y en cada iteración evalúa `*py++` (lee el dato actual y luego avanza `py` una posición):
  - `i = 0` -> lee `v[0]`, avanza `py` a `&v[1]`
  - `i = 1` -> lee `v[1]`, avanza `py` a `&v[2]`
  - `i = 2` -> lee `v[2]`, avanza `py` a `&v[3]`
  - `i = 3` -> lee `v[3]`, avanza `py` a `&v[4]`
  - `i = 4` -> lee `v[4]`, avanza `py` a **`&v[5]` (`v + 5`)**
  - Al finalizar el ciclo, `py` apunta a **`&v[5]`**, es decir, **una posición pasada del final del arreglo** (*past-the-end*), fuera de los límites válidos para desreferenciar.

#### 2.b.2) ¿Por qué `*v++` produce un error de compilación? — ⚠️ Bien orientada, ajustar terminología
- **Respuesta precisa:** El nombre del arreglo `v` representa su dirección base fija (actúa como un puntero constante / no es un *lvalue* modificable). Por precedencia de operadores, `*v++` intenta incrementar `v` (`v = v + 1`), lo cual es ilegal en tiempo de compilación porque no puede modificarse el identificador de un arreglo (a diferencia de `*(v + i)`, que solo calcula una dirección temporal sin alterar `v`).

---

### Pregunta 3 — Pasaje de Parámetros, Memoria Dinámica y `swap2`

#### 3.a) Coexistencia de `swap(int, int)` y `swap(int&, int&)` — ❌ Imprecisa
- **Error en tu respuesta:** Afirmar que dos funciones no pueden llamarse igual. En C++ existe la **sobrecarga de funciones (*overloading*)**: `swap(int*, int*)` coexiste perfectamente con `swap(int, int)` o `swap(int&, int&)`.
- **Respuesta correcta:** Al invocar `swap(x, y);` pasando dos variables `int` (*lvalues*), la llamada coincide con **ambos prototipos por igual** (tanto el pasaje por valor `int` como por referencia `int&`). Eso genera un error de compilación por **ambigüedad en la resolución de sobrecarga**.

#### 3.b) ¿Por qué `swap2(xx, yy)` deja `*xx == 14` y `*yy == 15`? — ⚠️ Bien encaminada, mejorar precisión
- **Respuesta precisa:** En `swap2(int *a, int *b)`, los punteros `xx` e `yy` se pasan **por valor**. Los parámetros `a` y `b` son **copias locales** en el Stack que reciben las mismas direcciones que `xx` e `yy`. Dentro de `swap2` nunca se desreferencian (`*a`, `*b`) ni se tocan los datos en el Heap; solo se intercambian las direcciones entre las copias locales `a` y `b`. Al finalizar la función, `a` y `b` se destruyen del Stack y en `main` tanto `xx`/`yy` como los enteros `14` y `15` en el Heap quedan intactos.

#### 3.c) Cómo modificar `swap2` para intercambiar los punteros `xx` e `yy` — ❌ Incorrecta
- **Error en tu respuesta:** La Variante 2 (`void swap(int *a, int *b)`) intercambia los **enteros apuntados** (`*xx` y `*yy`), **no** las direcciones guardadas en `xx` e `yy`.
- **Respuesta correcta:**
  - **En C (punteros dobles — pasando las direcciones de los punteros):**
    ```cpp
    void swap2(int **a, int **b) {
        int *w = *b;
        *b = *a;
        *a = w;
    }
    // Llamada en main: swap2(&xx, &yy);
    ```
  - **En C++ (referencia a puntero — alias directo de `xx` e `yy`):**
    ```cpp
    void swap2(int *&a, int *&b) {
        int *w = b;
        b = a;
        a = w;
    }
    // Llamada en main: swap2(xx, yy);
    ```

---

### Pregunta 4 — Ciclo de Vida de Objetos (Stack vs. Heap) y Composición

#### 4.a) Total de ejecuciones del constructor de `Tiempo` — ⚠️ Número correcto, faltó desglose
- **Total:** **13 veces** (correcto).
- **Desglose obligatorio:**
  - `Tiempo t1(10, 0, 0);` -> **1** vez (objeto automático en el Stack).
  - `new Tiempo(12, 30, 0);` -> **1** vez (objeto dinámico en el Heap).
  - `Semana_Laboral sem;` -> **11** veces por composición: **10** por la matriz `Tiempo T[5][2]` + **1** por el miembro `Tiempo total_horas`.
  - **Suma:** `1 + 1 + 11 = 13`.

#### 4.b) Destructor `~Tiempo()`, orden y anomalía con `t2` — ❌ Muy incompleta
- **Cantidad de ejecuciones de `~Tiempo()`:** **12 veces** (11 por los miembros de `sem` + 1 por `t1`).
- **Orden de destrucción (LIFO — inverso a la construcción):**
  1. Primero se destruye `sem` (y sus miembros `Tiempo` en orden inverso a su declaración: `total_horas` y luego los 10 elementos de `T[5][2]` desde el último al primero).
  2. Luego se destruye la variable puntero local `t2` en el Stack (solo el puntero, **no** el objeto en el Heap).
  3. Por último se destruye `t1`.
- **Anomalía con `t2`:** Se produce una **fuga de memoria (*memory leak*)**. Al no ejecutarse `delete t2;` antes de salir de `procesar()`, se pierde la única referencia al objeto `Tiempo(12, 30, 0)` en el Heap: nunca se ejecuta su destructor `~Tiempo()` ni se libera su memoria.

#### 4.c) ¿Por qué se agregó `set_hora(int)` en vez de usar `estableceHora1(int)`? — ❌ Incorrecta
- **Error en tu respuesta:** `Semana_Laboral` usa composición y **sí** puede invocar cualquier método `public` de sus objetos miembro `Tiempo` (como de hecho hace con `estableceHora`, `estableceMinuto`, `estableceSegundo`, etc.).
- **Respuesta correcta:** Por la **validación de rango (invariante)** de `estableceHora1(int)`, que solo acepta horas válidas de un día en el rango **`0..23`** (si recibe un valor `>= 24`, asigna `0`). En `Semana_Laboral::get_total_horas()`, el acumulado semanal de 5 días fácilmente supera las 24 horas (ej. 40 o 51 horas), por lo que hizo falta `set_hora(int)` sin límite superior de 24 hs (validando únicamente `h >= 0`).

---

### Pregunta 5 — Operadores de Acceso, Herencia y Polimorfismo

#### 5.a) ¿Por qué `*c.obtieneRadio()` no compila y cuáles son las dos sintaxis correctas? — ❌ Incorrecta
- **Por qué no compila (precedencia):** El operador punto (`.`) tiene **mayor precedencia** que el operador de desreferenciación (`*`). El compilador agrupa la expresión como `*(c.obtieneRadio())`, intentando aplicar `.` directamente sobre `c`, que es un puntero (`Circulo4*`) y no un objeto.
- **Las dos sintaxis correctas:**
  1. `c->obtieneRadio()` (operador flecha).
  2. `(*c).obtieneRadio()` (paréntesis obligatorios para desreferenciar primero y acceder al miembro después).

#### 5.b) Acceso a `x` en `Circulo4` y llamada `imprime();` sin `Punto3::` — ✅ Muy bien (solo falta 1 detalle)
- **Muy bien:** Identificaste correctamente que `x` es `private` en `Punto3` (aunque se hereda, solo puede modificarse mediante la interfaz pública `estableceX(15)`) y que omitir `Punto3::` en `Circulo4::imprime()` genera una **recursión infinita**.
- **Detalle a sumar para completar el efecto en el Call Stack:** Cada llamada recursiva apila un nuevo marco de pila (*stack frame*) sin caso base hasta agotar la memoria del Stack, causando un **desbordamiento de pila (*Stack Overflow*)** y la terminación abrupta del programa.

#### 5.c) Rol de `virtual ... = 0;` y `virtual ~Sensor() = default;` — ⚠️ Primera bien, segunda incorrecta
- **`virtual ... = 0;` (método virtual puro):**
  - Convierte a `Sensor` en una **clase abstracta**, impidiendo **instanciar objetos** de `Sensor` directamente (cuidado con el vocabulario: impide *instanciar objetos*, no "crear clases").
  - Obliga a toda clase derivada concreta a sobrescribir (`override`) ese método, definiendo una **interfaz polimórfica** con ligadura dinámica.
- **`virtual ~Sensor() = default;` (destructor virtual):**
  - **No** es una plantilla general (no confundir con `template`).
  - Declara un **destructor virtual** con la implementación generada por defecto por el compilador (`= default`).
  - Es obligatorio en clases base polimórficas para que, al ejecutar `delete ptrBase;` sobre un `Sensor*` que apunta a un objeto derivado en el Heap (ej. `SensorTemperatura`), se invoque **primero el destructor de la clase derivada** y luego `~Sensor()`. Sin `virtual`, `delete ptrBase` produce comportamiento indefinido (típicamente omite el destructor derivado y filtra recursos).

---

## 2. Revisión de `02_cuestionario_moodle.md`

| Pregunta | Tu elección | Correcta | Estado | Observación sobre tu justificación |
| :---: | :---: | :---: | :---: | :--- |
| P1 | `c` | `c` | ✅ Correcta | Decir **operador** `*` en lugar de "puntero `*`". |
| P2 | `c` | **`a`** | ❌ Incorrecta | Ver corrección detallada debajo. |
| P3 | `d` | `d` | ✅ Correcta | Correcta (sumar `delete[]` para arreglos). |
| P4 | `b` | `b` | ✅ Correcta | Muy clara (`ps + 2` es puntero → `->`; `nac` es valor → `.`). |
| P5 | `c` | `c` | ⚠️ Justif. floja | Faltó explicar **por qué** van los paréntesis en `(*compara)`. |
| P6 | `a` | **`b`** | ❌ Incorrecta | Ver corrección detallada debajo. |
| P7 | `c` | **`d`** | ❌ Incorrecta | Ver corrección detallada debajo. |
| P8 | `a` | `a` | ⚠️ Justif. errónea | Ver aclaración importante debajo. |
| P9 | `c` | `c` | ✅ Correcta | Correcta (`p->nac` accede a `FECHA` y `&` toma su dirección). |
| P10 | `b` | `b` | ✅ Correcta | Buena mención a la `vtable` (se habilita al declarar `virtual`). |

### Detalle de las 3 respuestas incorrectas

1. **Pregunta 2 — Elegiste `c)`, correcta `a)`:**
   - C++ **nunca** reserva memoria dinámica automáticamente al escribir `*ptr = 10` sobre un puntero nulo (`nullptr`).
   - Desreferenciar `nullptr` compila, pero en tiempo de ejecución produce **comportamiento indefinido** y típicamente una **violación de segmento (*segmentation fault*)**. Para almacenar un entero en el Heap hay que reservar primero con `new int`.

2. **Pregunta 6 — Elegiste `a) 1003`, correcta `b) 1012`:**
   - La aritmética de punteros **siempre escala por `sizeof(tipo)`**:
     $$\text{dirección}(p + n) = \text{base} + n \times \text{sizeof}(T)$$
   - Con base `1000`, `n = 3` y `sizeof(int) == 4`: `1000 + 3 * 4 = 1012`.

3. **Pregunta 7 — Elegiste `c)`, correcta `d)`:**
   - Fijate que tu propia justificación (*"debe destruirse la clase heredada primero"*) describe a **`d)`** y contradice a `c)`.
   - Regla fija en herencia:
     - **Construcción (Base → Derivada):** `Constructor Punto3` → `Constructor Circulo4`.
     - **Destrucción (LIFO, Derivada → Base):** `Destructor ~Circulo4` → `Destructor ~Punto3`.

### Ajustes importantes en justificaciones de respuestas correctas

- **Pregunta 5 (`c`):** Los paréntesis alrededor de `(*compara)` son obligatorios por **precedencia de operadores**: `()` tiene mayor precedencia que `*`. Sin ellos, `bool *compara(int, int)` declara una función que retorna un `bool*` en vez de un puntero a función que retorna `bool`.
- **Pregunta 8 (`a`):** Tu justificación (*"su valor se mantendrá igual sea cual sea el objeto"*) es conceptualmente engañosa: dos objetos `Circulo4` distintos devuelven radios distintos. Lo que garantiza `const` al final de un método es que **ese método no puede modificar los atributos del objeto** sobre el que fue invocado (convierte a `this` en `const Clase* const`).
- **Pregunta 10 (`b`):** Muy bien la referencia a la `vtable`, solo recordar que la `vtable` y el despacho dinámico se activan **explícitamente cuando el método se declara `virtual`** en la clase base (no de forma automática para cualquier método).

---

## 3. Checklist de repaso antes del Módulo 2

- [ ] Diferenciar asignación de direcciones (`py = px`) vs. asignación de valores apuntados (`*py = *px`), y verificar cómo `*px = 7` modifica a `x`.
- [ ] Dominar por qué desreferenciar `nullptr` provoca *segmentation fault* (nunca reserva memoria).
- [ ] Recordar el escalado en aritmética de punteros (`base + n * sizeof(T)`) y que un ciclo con `*py++` de `n` iteraciones deja a `py` en `v + n` (*past-the-end*).
- [ ] Practicar pasaje de punteros por puntero doble (`int**`) y por referencia a puntero (`int*&`).
- [ ] Memorizar precedencia: `.` y `()` tienen mayor precedencia que `*` (explica tanto `(*c).obtieneRadio()` como `bool (*compara)(int, int)`).
- [ ] Fijar ciclo de vida: construcción Base → Derivada, destrucción Derivada → Base (LIFO), fugas de memoria por omitir `delete`, y rol obligatorio de `virtual ~Base()`.
