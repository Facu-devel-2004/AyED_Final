# Biblioteca Estandar de Pantillas (STL)

La STL se apoya en 3 componentes integrados: contenedores (estructuras de datos genericas), iteradores (objetos tipo puntero que permiten recorrer contenedores de primera clase) y algoritmos genericos (<algorithm>) que operan sobre los contenedores a traves de iteradores.

## Contenedores de Secuencia (Primera Clase)

Representan estructuras lineales y soportan iteradores (Contenedor, #include):

- `vector<T>`:
  - Implementacion; Arreglo dinamico contiguo.
  - Tipo de Iterador; Acceso aleatorio.
  - Fortalezas y Limitaciones; Acceso v[i] en O(q) y push_back O(1) amortizado, insertar/borrar al inicio o medio cuesta O(n).

- `deque<T>`:
  - Implementacion; Doble cola de bloques no contiguos.
  - Tipo de Iterador; Acceso aleatorio.
  - Fortalezas y Limitaciones; Insercion y borrado O(1) en ambos extremos (push_front, pop_front, push_back, pop_back) + acceso por indice [].

- `list<T>`:
  - Implementacion; Lista doblemente enlazada.
  - Tipo de Iterador; Bidireccional.
  - Fortalezas y Limitaciones; Insercion/borrado O(1) en cualquier posicion con iterador, no admite [] ni `std::sort` (usa su propio metodo `lista.sort()`).

- `foward_list<T>`:
  - Implementacion; Lista simplemente enlazada.
  - Tipo de Iterador; De avance.
  - Fortalezas y Limitaciones; Menor consumo de memria que list; solo avanza hacia adelante y opera en el frente.

## Adaptadores de Contenedores (stack, queue, priority_queue)

Los adaptadores no implementan su propia estructura de memoria desde cero, sino que envuelven un contenedor de secuencia subyacente para ofrecer una interfaz restringida. No son contenedores de primera clase y no soportan iteradores.

- `stack<T> (<stack>)`:
  - Disciplina; LIFO.
  - Subyacente por Defecto; deque (acepta vector, list).
  - Metodos Clave; `push(x), pop(), top(), empty(), size()`.

- `queue<T> (<queue>)`:
  - Disciplina; FIFO.
  - Subyacente por Defecto; deque (acepta list).
  - Metodos Clave; `push(x), pop(), front(), back(), empty(), size()`.

- `priority_queue<T> (<queue>)`:
  - Disciplina; Mayor prioridad (Max-Heap).
  - Subyacente por Defecto; vector (acepta deque).
  - Metodos Clave; `push(x), pop(), top(), empty(), size()`.
