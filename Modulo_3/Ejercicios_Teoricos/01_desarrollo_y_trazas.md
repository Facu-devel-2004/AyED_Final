# Examen Final Libre — Algoritmos y Estructuras de Datos (FCEFyN - UNC)
## Módulo 3: Estructuras de Datos Lineales (Listas Enlazadas, Pilas, Colas, Templates y STL)
### Guía de Desarrollo Teórico y Trazas Manuales

> **Instrucciones:** Completá cada consigna desarrollando tus argumentos técnicos y completando las tablas comparativas y de traza manualmente antes de consultar cualquier material de referencia. Reemplazá cada bloque `[TODO: ...]` con tu respuesta.

---

## Consigna 1: Templates y Diseño de `Lista<T>` con Nodo Centinela (Cátedra)

### 1.a. Programación genérica y herencia en plantillas
Explica qué ventaja aporta `template <class T>` frente a escribir clases separadas por tipo, y por qué en la herencia de plantillas (`class Pila : public Lista<T>`) suele requerirse `this->` al invocar métodos heredados sin parámetros (nombres dependientes vs. no dependientes).

> [TODO: Tu respuesta y justificación]

### Código de referencia de `Nodo<T>` y `Lista<T>`

```cpp
template <class T> class Nodo {
private:
    T dato;
    Nodo* next;

public:
    Nodo() { next = NULL; }
    Nodo(T a) { dato = a; next = NULL; }
    void set_dato(T a) { dato = a; }
    void set_next(Nodo* n) { next = n; }
    T get_dato() { return dato; }
    Nodo* get_next() { return next; }
    bool es_vacio() { return next == NULL; }
};

template <class T> class Lista {
private:
    Nodo<T>* czo;

public:
    Lista() { czo = new Nodo<T>(); }
    Lista(Nodo<T>* n) { czo = n; }
    void add(T d);
    bool esvacia() { return czo->es_vacio(); }
    T cabeza();
    Lista<T>* resto();
    void borrar();
    void borrar_last();
    void concat(Lista<T>* l1);
};

template <class T> void Lista<T>::borrar_last() {
    if (!this->esvacia()) {
        if ((czo->get_next())->get_next() == NULL) {
            delete czo->get_next();
            czo->set_next(NULL);
        } else {
            this->resto()->borrar_last();
        }
    }
}

template <class T> void Lista<T>::concat(Lista<T>* l1) {
    if (!(l1->esvacia())) {
        this->concat(l1->resto());
        this->add(l1->cabeza());
    }
}
```

### 1.b. Diseño con nodo centinela (`czo = new Nodo<T>();`)

**a)** ¿Por qué `esvacia()` se define como `czo->es_vacio()` (`next == NULL`) en lugar de preguntar `czo == NULL`?

> [TODO: Tu respuesta y justificación]

**b)** Explica el "truco del centinela" en `borrar_last()` cuando se cumple `(czo->get_next())->get_next() == NULL` y cómo logra eliminar el último elemento lógico sin conocer el puntero al nodo anterior.

> [TODO: Tu respuesta y justificación]

**c)** ¿Por qué en `concat(Lista<T>* l1)` la llamada a `this->add(l1->cabeza())` debe ir **después** de `this->concat(l1->resto())`? ¿Qué sucedería con el orden de los elementos si se colocara antes?

> [TODO: Tu respuesta y justificación]

---

## Consigna 2: Manipulación de Punteros en Listas Simples, Dobles y Circulares

### 2.a. Orden de enlace en lista simplemente enlazada sin centinela
En una lista simplemente enlazada sin centinela, si tienes el puntero `anterior` al segundo nodo y creas `nuevo = new Nodo(x);`:

```cpp
Nodo* nuevo = new Nodo(x);
anterior->siguiente = nuevo;
nuevo->siguiente = anterior->siguiente;
```

Explica qué ocurre si inviertes el orden de las dos líneas de enlace haciendo primero `anterior->siguiente = nuevo;` y luego `nuevo->siguiente = anterior->siguiente;`.

> [TODO: Tu respuesta y justificación]

### 2.b. Inserción y eliminación en lista doblemente enlazada
En una lista doblemente enlazada, enumera los **4 enlaces** que deben actualizarse al insertar un nodo `nuevo` después de un nodo `anterior` (en medio de la lista), y describe los **3 casos distintos** que deben contemplarse al eliminar un nodo `actual`.

> [TODO: Tu respuesta y justificación]

### 2.c. Lista simplemente enlazada circular con puntero de acceso `lc`

**a)** ¿Qué condición detecta que la lista tiene **exactamente un nodo**?

> [TODO: Tu respuesta y justificación]

**b)** ¿Por qué el recorrido suele escribirse con un bucle `do { ... } while (p != lc);` en lugar de un `while (p != NULL)`?

> [TODO: Tu respuesta y justificación]

---

## Consigna 3: Pilas (LIFO) y Balanceo de Expresiones

### 3.a. Arreglo estático vs. herencia de `Lista<T>`

```cpp
template <class T> class Pila {
private:
    T d[MAX];
    int p;

public:
    Pila() { p = -1; }
    void apilar(T x) { d[++p] = x; }
    T tope() { return d[p]; }
    void desapilar() { p--; }
    bool pilavacia() { return p == -1; }
};
```

```cpp
template <class T> class Pila : public Lista<T> {
public:
    void apilar(T d) { this->add(d); }
    T tope() { return this->cabeza(); }
    void desapilar() { this->borrar(); }
    bool pilavacia() { return this->esvacia(); }
};
```

Compara la implementación de `Pila<T>` sobre arreglo estático (`d[MAX]`, índice `p = -1`) frente a `Pila<T> : public Lista<T>` en términos de complejidad temporal de sus operaciones básicas y gestión de memoria.

| Criterio | `Pila<T>` sobre arreglo estático | `Pila<T> : public Lista<T>` |
| :--- | :--- | :--- |
| Complejidad de operaciones básicas | | |
| Gestión y límite de memoria | | |
| Sobrecosto por elemento | | |
| Riesgo principal | | |

> [TODO: Tu respuesta y justificación]

### 3.b. Balanceo de delimitadores `()[]{}` con `Pila<char>`
En el algoritmo de verificación de balanceo de delimitadores `()[]{}` con `Pila<char>`, describe los **3 tipos de error** distintos que pueden invalidar una cadena y da un ejemplo mínimo de entrada que dispare cada uno.

| Tipo de error | Descripción de la condición | Ejemplo mínimo de entrada |
| :--- | :--- | :--- |
| Error Tipo 1 | | |
| Error Tipo 2 | | |
| Error Tipo 3 | | |

> [TODO: Tu respuesta y justificación]

### 3.c. Simulación de cola con dos pilas (`MiCola`)
Explica cómo funciona la estrategia de `MiCola` implementada únicamente con dos pilas (`pilaEntrada` y `pilaSalida`), detallando en qué momento exacto debe ejecutarse `transferirSiNecesario()`.

> [TODO: Tu respuesta y justificación]

---

## Consigna 4: Colas (FIFO) y Traza de la Cola Circular sobre Arreglo

### 4.a. Cola dinámica con 1 puntero (`czo`) vs. 2 punteros
Explica por qué `Cola<T> : public Lista<T>` (con un único puntero `czo`) tiene `desencolar()` y `tope()` en $O(n)$, y cómo se soluciona para lograr $O(1)$ en una cola dinámica enlazada.

> [TODO: Tu respuesta y justificación]

### 4.b. Cola circular sobre arreglo (`MAX = 4`)

```cpp
#define MAX 4

template <class T> class Cola {
private:
    T Q[MAX];
    int pi, pf;

public:
    Cola() { pi = 0; pf = MAX - 1; }
    T tope() { return Q[pi]; }
    T ultimo() { return Q[pf]; }
    bool colavacia() { return pi == (pf + 1) % MAX; }
    bool colallena() { return pi == (pf + 2) % MAX; }
    void encolar(T a) {
        if (!colallena()) {
            pf = (pf + 1) % MAX;
            Q[pf] = a;
        }
    }
    void desencolar() {
        if (!colavacia()) {
            pi = (pi + 1) % MAX;
        }
    }
};
```

**a)** Justifica matemáticamente por qué la capacidad útil máxima es `MAX - 1` (3 elementos) y por qué las condiciones son `colavacia(): pi == (pf + 1) % MAX` y `colallena(): pi == (pf + 2) % MAX`.

> [TODO: Tu respuesta y justificación]

**b)** Completa la siguiente tabla de traza vacía indicando `pi`, `pf`, el contenido activo de `Q[0..3]` y el valor booleano de `colavacia()` y `colallena()` tras cada operación:

| Paso | Operación | `pi` | `pf` | Contenido activo de `Q[0..3]` | `colavacia()` | `colallena()` |
| :---: | :--- | :---: | :---: | :--- | :---: | :---: |
| 1 | `Cola()` (estado inicial) | | | | | |
| 2 | `encolar(15)` | | | | | |
| 3 | `encolar(2)` | | | | | |
| 4 | `encolar(3)` | | | | | |
| 5 | `desencolar()` | | | | | |
| 6 | `desencolar()` | | | | | |
| 7 | `desencolar()` | | | | | |
| 8 | `encolar(44)` | | | | | |
| 9 | `encolar(55)` | | | | | |

> [TODO: Tu respuesta y justificación]

---

## Consigna 5: Biblioteca Estándar de C++ (STL): Contenedores de Secuencia vs. Adaptadores

### 5.a. Comparativa entre `vector`, `deque` y `list`
Completa la tabla comparativa entre `vector`, `deque` y `list` evaluando los criterios indicados y justifica tu síntesis:

| Criterio | `vector` | `deque` | `list` |
| :--- | :--- | :--- | :--- |
| Estructura de memoria subyacente | | | |
| Categoría de iterador que soporta | | | |
| Costo de acceso por índice `[]` | | | |
| Costo de inserción al inicio | | | |
| Costo de inserción en el medio | | | |

> [TODO: Tu respuesta y justificación]

### 5.b. Iteradores vs. acceso a elementos (`begin()`, `front()` y `end()`)
Explica las dos diferencias entre `begin()` y `front()`, y por qué nunca debe desreferenciarse el iterador retornado por `end()`.

> [TODO: Tu respuesta y justificación]

### 5.c. Adaptadores de contenedores y método `pop()`
Explica por qué `stack`, `queue` y `priority_queue` se denominan **adaptadores de contenedores** y no contenedores de primera clase, cuál es el contenedor subyacente por defecto de cada uno, y por qué en C++ es un error escribir `int x = miPila.pop();`.

> [TODO: Tu respuesta y justificación]
