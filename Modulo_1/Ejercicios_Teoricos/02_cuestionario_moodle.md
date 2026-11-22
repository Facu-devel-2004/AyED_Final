# Cuestionario Teórico — Módulo 1 (Estilo FCEFyN Virtual)

**Asignatura:** Algoritmos y Estructuras de Datos (FCEFyN - UNC)  
**Modalidad:** 10 preguntas de opción múltiple (una única opción correcta por pregunta)  
**Instrucciones:** Marca con una `x` la casilla `[ ]` de la opción que consideres correcta y redacta una breve justificación debajo de cada pregunta.

---

### Pregunta 1

En C++, ¿qué operador permite acceder al valor almacenado en la dirección de memoria a la que apunta un puntero?

- [ ] a) `&`
- [ ] b) `.`
- [x] c) `*`
- [ ] d) `->`

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> Porque el puntero * desreferencia lo almacenado en la direccion de memoria.

---

### Pregunta 2

En C++11, ¿qué sucede si se ejecuta el siguiente fragmento de código?

```cpp
int* ptr = nullptr;
*ptr = 10;
```

- [ ] a) Comportamiento indefinido en tiempo de ejecución, provocando típicamente una violación de segmento (_segmentation fault_).
- [ ] b) Error de compilación, porque `nullptr` no puede asignarse a un puntero de tipo `int*`.
- [x] c) Se reserva automáticamente memoria dinámica en el Heap para almacenar el valor `10`.
- [ ] d) Se inicializa el puntero con la dirección de la constante `10` sin generar errores.

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> Si bien inicia como un puntero nulo, al asignarle un valor al puntero este lo almacenara dentro de una direccion de forma automatica.

---

### Pregunta 3

Con respecto a la gestión de memoria dinámica en C++ mediante `new` y `delete`, indique cuál de las siguientes afirmaciones es **FALSA**:

- [ ] a) El operador `new` reserva memoria en el Heap en tiempo de ejecución y devuelve la dirección del bloque asignado.
- [ ] b) Cuando se reserva un arreglo dinámico con `new T[n]`, la liberación correspondiente debe realizarse con `delete[]`.
- [ ] c) Después de ejecutar `delete ptr;`, asignar `ptr = nullptr;` es una buena práctica para evitar punteros colgantes (_dangling pointers_).
- [x] d) El compilador libera automáticamente la memoria reservada con `new` en cuanto la variable puntero sale de su ámbito (_scope_).

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> La unica forma de liberar el new es con un delete;

---

### Pregunta 4

Dadas las siguientes definiciones y la reserva de un arreglo dinámico de 4 elementos:

```cpp
typedef struct {
    int dia, mes, anio;
} FECHA;

typedef struct {
    char nombre[20];
    FECHA nac;
    long int dni;
} persona;

persona *ps = new persona[4];
```

¿Cuál de las siguientes expresiones accede correctamente al campo `dia` del **tercer** elemento del arreglo?

- [ ] a) `(ps + 2)->nac->dia`
- [x] b) `(ps + 2)->nac.dia`
- [ ] c) `*ps[2].nac.dia`
- [ ] d) `(ps + 3)->nac.dia`

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> Al ser un puntero se usa la flecha y como nac no lo es usa un ..

---

### Pregunta 5

¿Cuál es la sintaxis correcta del prototipo de una función `ordenar` que recibe un arreglo de enteros, su tamaño y un puntero a función `compara` que toma dos parámetros `int` y devuelve `bool`?

- [ ] a) `void ordenar(int v[], int n, bool *compara(int, int));`
- [ ] b) `void ordenar(int v[], int n, bool compara*(int, int));`
- [x] c) `void ordenar(int v[], int n, bool (*compara)(int, int));`
- [ ] d) `void ordenar(int v[], int n, (*bool) compara(int, int));`

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> Aplica bien el puntero a la funcion.

---

### Pregunta 6

Si un puntero `int *p` apunta a la dirección base `1000` (en decimal) de un arreglo de enteros en una arquitectura donde `sizeof(int) == 4`, ¿a qué dirección de memoria hace referencia `p + 3`?

- [x] a) `1003`
- [ ] b) `1012`
- [ ] c) `1004`
- [ ] d) `1016`

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> El 0 cuenta al moverme (0, 1, 2, 3).

---

### Pregunta 7

Dada la jerarquía de herencia pública `class Circulo4 : public Punto3`, al instanciar y luego destruir un objeto automático `Circulo4 c;` en el Stack, ¿cuál es el orden exacto de ejecución de constructores y destructores?

- [ ] a) Constructor `Circulo4` -> Constructor `Punto3` -> Destructor `Circulo4` -> Destructor `Punto3`.
- [ ] b) Constructor `Punto3` -> Constructor `Circulo4` -> Destructor `Punto3` -> Destructor `Circulo4`.
- [x] c) Constructor `Circulo4` -> Constructor `Punto3` -> Destructor `Punto3` -> Destructor `Circulo4`.
- [ ] d) Constructor `Punto3` -> Constructor `Circulo4` -> Destructor `Circulo4` -> Destructor `Punto3`.

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> Debe destruirse la clase heredada primero, sino quedaria guardada en la memoria.

---

### Pregunta 8

¿Qué garantiza el calificador `const` al final del encabezado de un método de clase, como en `double obtieneRadio() const;`?

- [x] a) Que el método no modificará los atributos (el estado interno) del objeto sobre el que se invoca.
- [ ] b) Que el valor `double` retornado no puede asignarse a una variable local modificable.
- [ ] c) Que el método solo puede ser invocado una vez por cada instancia creada.
- [ ] d) Que el método se ejecuta obligatoriamente en tiempo de compilación en lugar de en tiempo de ejecución.

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> Su valor se mantendra igual sea cual sea el objeto que use el metodo.

---

### Pregunta 9

Teniendo un puntero `persona *p` (donde `nac` es un miembro de tipo `FECHA` por valor dentro de `persona`) y una función `void printfecha(FECHA *f);`, ¿cómo se pasa correctamente la dirección del subcampo `nac` a dicha función?

- [ ] a) `printfecha(p->nac);`
- [ ] b) `printfecha(*p.nac);`
- [x] c) `printfecha(&(p->nac));`
- [ ] d) `printfecha(&p.nac);`

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> p ya es puntero, por lo que para pasar la direccion de nac, se obtiene con &.

---

### Pregunta 10

Al recorrer un arreglo de punteros a clase base `Sensor* sensores[3]` que apunta a instancias de `SensorTemperatura` y `SensorPresion`, ¿qué mecanismo permite que la llamada `sensores[i]->leer()` ejecute el método de la clase derivada correspondiente en tiempo de ejecución?

- [ ] a) La sobrecarga de funciones (_overloading_) resuelta en tiempo de compilación.
- [x] b) El polimorfismo mediante ligadura dinámica (_late binding_) habilitada por funciones miembro `virtual`.
- [ ] c) La composición de clases combinada con el operador de resolución de ámbito `::`.
- [ ] d) El pasaje de argumentos predeterminados en el constructor de la clase base.

**Justificación breve:**

> [TODO: Escribe tu respuesta aquí]
> Debido a que esta funcion se habilita automaticaente por la vtable.
