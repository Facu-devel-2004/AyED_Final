# Evaluación Teórica — Módulo 1: Desarrollo y Trazas de Memoria

**Asignatura:** Algoritmos y Estructuras de Datos (FCEFyN - UNC)  
**Modalidad:** Preparación para Examen Final Libre  
**Instrucciones:** Completa las tablas de seguimiento y redacta tus respuestas con precisión técnica en cada bloque marcado con `[TODO]`.

---

## Pregunta 1: TAD, Estructura de Datos y Encapsulamiento

**a)** Explica la diferencia conceptual entre **Tipo de Dato Primitivo**, **Estructura de Datos** y **Tipo Abstracto de Datos (TAD)**.

> [DONE: Tu respuesta y justificación]
> El TDP es el dato que definimos a las variables (int, double, etc), la ED es una coleccion de datos que se caracteriza en la forma que se almacena en la memoria, y el TAD es un modelo matematico de una coleccion de datos a los que se le aplica una operacion separada a la estructuracion de datos.

**b)** Según la definición de TAD (separación entre interfaz e implementación), explica cómo una `class` en C++ logra el ocultamiento de la información a diferencia de un `struct` tradicional en C.

> [DONE: Tu respuesta y justificación]
> Una clase definida por class logra ocultar datos de metodos externos a la clase mediante el private.

---

## Pregunta 2: Traza de Punteros y Aritmética de Direcciones

Analiza el siguiente fragmento de código en C++:

```cpp
int v[5] = {23, 1, -8, 14, 7};
int x = 55, y = -22;
int *px = &x, *py = &y;
*px = 7;
py = px;
```

**a)** Completa la siguiente tabla de seguimiento indicando el valor de `x`, `y`, `*px` y `*py` luego de ejecutar cada línea:

| Instrucción ejecutada     | `x` | `y` | `*px` | `*py` |
| :------------------------ | :-: | :-: | :---: | :---: |
| `int *px = &x, *py = &y;` | 55  | -22 |  55   |  -22  |
| `*px = 7;`                | 55  | -22 |   7   |  -22  |
| `py = px;`                | 55  | -22 |   7   |   7   |

Explica por qué la instrucción `py = px;` **no** modifica el valor de `y`.

> [TODO: Tu respuesta y justificación]
> No la modifica porque el valor tanto de x como de y es para una variable aparte, si bien tambien se crea un espacio en la memoria, no es uno que podamos gestionar nosotros.

**b)** A continuación, asume que se ejecutan las asignaciones `px = &v[0]; py = v;` y el siguiente ciclo:

```cpp
px = &v[0];
py = v;
for (int i = 0; i < 5; i++) {
    // Se evalúan en cada iteración:
    // px[i], *(px + i), *(v + i) y *py++
}
```

1. ¿A qué dirección de memoria apunta `px` y a qué dirección apunta `py` al terminar el ciclo?

> [TODO: Tu respuesta y justificación]
> px termina apuntando al constante del lugar 0 del arreglo. Y py al ultimo lugar del arreglo.

2. ¿Por qué la expresión `*v++` produce un error de compilación?

> [TODO: Tu respuesta y justificación]
> Produce un error porque el puntero de v solo apunta al constante 0 del arreglo.

---

## Pregunta 3: Pasaje de Parámetros, Memoria Dinámica y la Trampa de `swap2`

Considera las siguientes tres variantes de `swap` junto con la función `swap2`:

```cpp
// Variante 1
void swap(int a, int b) {
    int c = a;
    a = b;
    b = c;
}

// Variante 2
void swap(int *a, int *b) {
    int c = *a;
    *a = *b;
    *b = c;
}

// Variante 3
void swap(int &a, int &b) {
    int c = a;
    a = b;
    b = c;
}

// Función swap2
void swap2(int *a, int *b) {
    int *w = b;
    b = a;
    a = w;
}
```

**a)** ¿Por qué no pueden coexistir activos simultáneamente los prototipos `void swap(int, int);` y `void swap(int&, int&);` si desde `main` se invoca `swap(x, y);` (siendo `x` e `y` variables de tipo `int`)?

> [TODO: Tu respuesta y justificación]
> Por el nombre, se necesita que ambas funciones se distingan en el nombre, sino el programa no sabra a cual llamar, aparte se manejan distintos, la primera hace el cambio usando variables locales y los valores pasados en el main no cambian, en cambio la otra si.

**b)** Si en `main` los punteros `xx` e `yy` apuntan a dos enteros reservados en el Heap con los valores `14` y `15` respectivamente (`*xx == 14`, `*yy == 15`), ¿por qué tras llamar a `swap2(xx, yy);` los valores en `main` siguen siendo `14` y `15`?

> [TODO: Tu respuesta y justificación]
> Porque dentro del metodo hay un puntero que realiza los cambios de valores las cuales son locales de la funcion debido a que no los desreferenciamos.

**c)** ¿Cómo debería modificarse la firma de `swap2` (tanto en C con punteros dobles como en C++ con referencia a puntero) si realmente se quisieran intercambiar las direcciones almacenadas en los punteros `xx` e `yy`?

> [TODO: Tu respuesta y justificación]
> Como lo hace la variante 2.

---

## Pregunta 4: Ciclo de Vida de Objetos (Stack vs. Heap) y Composición (`Tiempo` y `Semana_Laboral`)

Dado el siguiente escenario:

```cpp
void procesar() {
    Tiempo t1(10, 0, 0);
    Tiempo *t2 = new Tiempo(12, 30, 0);
    Semana_Laboral sem; // Contiene Tiempo T[5][2] y Tiempo total_horas
}
```

**a)** ¿Cuántas veces en total se ejecuta el constructor de `Tiempo` al entrar y ejecutarse el cuerpo de `procesar()`? Justifica desglosando cada instancia.

> [TODO: Tu respuesta y justificación]
> Se ejecuta 13 veces.

**b)** ¿Cuántas veces se ejecuta el destructor `~Tiempo()` al salir de `procesar()`, en qué orden se destruyen los objetos automáticos y qué anomalía de memoria ocurre con `t2`?

> [TODO: Tu respuesta y justificación]
> Se destruye desde Semana_Laboral hasta la primera t1.

**c)** ¿Por qué en `Semana_Laboral::get_total_horas()` fue necesario agregar `set_hora(int)` en la clase `Tiempo` en lugar de reutilizar `estableceHora1(int)`?

> [TODO: Tu respuesta y justificación]
> Porque Semana_Laboral no hereda nada de Tiempo por ende sus metodos tampoco, solo esta permitido para ese unico metodo.

---

## Pregunta 5: Operadores de Acceso, Herencia y Polimorfismo (`Punto3`, `Circulo4` y `Sensor`)

**a)** Dado `Circulo4 *c = new Circulo4(10, 20, 5.0);`, ¿por qué la expresión `*c.obtieneRadio()` no compila? Justifica apelando a la tabla de precedencia de operadores e indica cuáles son las dos sintaxis correctas.

> [TODO: Tu respuesta y justificación]
> Porque la primera es hacer c -> obtieneRadio() o (p + i) -> obtieneRadio().

**b)** En la relación `class Circulo4 : public Punto3`, ¿por qué `Circulo4` no puede hacer `x = 15;` directamente aunque herede `x` de `Punto3`, y qué ocurre en la pila de llamadas (_Call Stack_) si en `Circulo4::imprime()` se escribe `imprime();` sin el prefijo `Punto3::`?

> [TODO: Tu respuesta y justificación]
> Porque pese a que hereda esa variable, es privada por lo que la unica forma de acceder a ella es mediante algun setter. Y lo que pasaria es que ese metodo se comenzaria a llamar recursivamente y jamas saldriamos de ahi.

**c)** ¿Qué rol cumplen `virtual ... = 0;` y `virtual ~Sensor() = default;` en una clase base polimórfica?

> [TODO: Tu respuesta y justificación]
> No permitiria crear clases llamadas Sensor por si mismas, sino derivadas de esta. Y lo segundo representa una plantilla general de una clase.
