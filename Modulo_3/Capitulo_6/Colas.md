# Colas (Queues -- Disciplina FIFO)

El TAD Cola sigue la politica FIFO (First-In, First-Out): el primer elemento en ingresar es el primero en ser atendido. Las inserciones (encolar) ocurren por el final (ultimo), y las eliminaciones (desecolar) y consultas de atencion (tope) ocurren por el frente.

## Cola Dinamica: Lista con 1 Puntero (czo) vs. Lista con 2 Punteros (inicio y final)

- _Herencia de Lista<T>:_
  Como Lista<T> solo tiene un puntero al comienzo (czo), encolar(a) hace add(a) en O(1), pero el primer elemento que entro queda al final de la cadena. Por ello, tope() llama a last() y desencolar() llama a borrar_last(), degradando ambas operaciones a O(n).

- _Optimizacion con dos punteros (inicio y final):_
  Si la cola mantiene un puntero inicio (al frente) y otro final (al ultimo nodo), encolar agrega detras de final (`final->next = nuevo; final = nuevo;`) y desencolar elimina desde inicio (`inicio = inicio->next;`), logrando O(1) en todas las operaciones. (Pregunta tipica de V/F, en una lista simple con solo un puntero a la cabeza, eliminar el ultimo elemento NO es O(1), es O(n)).

## Cola Circular sobre Arreglo

Una cola lineal sobre un arreglo desprecia el espacio liberado al frente a medida que se desencolan elementos. La solucion para lograr O(1) en todas las operaciones es tratar el arreglo Q[MAX] como un anillo mediante aritmetica modular (%MAX):

```cpp
#define MAX 4;
template <class T> class Cola {
private:
  T Q[MAX];
  int pi, pf;       // pi: Indice del frente | pf: Indice del ultimo encolado.

public:
  Cola() { pi = o; pf = MAX - 1; }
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
    if (!colavacia()){
      pi = (pi + 1) % MAX;
    }
  }
}

```

### ¿Porque pf inicia en MAX - 1 y la capacidad util es MAX - 1?

1. Al iniciar con pi = 0 y pf = MAX - 1, la primera llamada a encolar calcula pf = (MAX - 1 + 1) % MAX = 0 y coloca el primer dato en Q[0] (quedando pi == pf == 0).

2. Si se permitiera ocupar las MAX celdas, pf daria vuelta completa quedando inmediatamente detras de pi (pi == (pf + 1) % MAX), lo que seria indistinguible de la condicion de cola vacia sin una variable contadora adiccional. Por eso se sacrifica siempre 1 celda libre de separacion:
   - Vacia; `pi == (pf + 1) % MAX`.

   - Llena; `pi == (pf + 2) % MAX`.
