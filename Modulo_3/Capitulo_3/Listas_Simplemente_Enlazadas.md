# Lista Simplemente Enlazadas

La catedra diseña `Nodo<T>` y `Lista<T>` utilizando un enfoque recursivo apoyado en un Nodo Centinela.

## Anatomia del Nodo<T>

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
}

```

Cuando se instancia una Lista<T> vacia mediante `Lista { czo = new Nodo<T>(); }`, el punterio de comienzo (czo) no vale NULL, sino que apunta a un nodo centinela cuyo next es NULL.

Cada insercion con add(T d) crea un nodo delante de czo en O(1), empujando el centinela hacia el final:

```cpp
template <class T> void Lista<T>::add(T d){
  Nodo<T>* nuevo = new Nodo<T>(d);
  nuevo -> set_next(czo);
  czo = nuevo;
}

```

- Invariantes del diseño con centinela:
  - Todo nodo con datos validos cumple `next != NULL` (al menos apunta al centinela).

  - El unico nodo con `next == NULL` es el centinela final.

  - Por esto, `esVacia()` simplemente retorna `czo -> esVacia()` (verifica si czo ya es el centinela).

Tras ejecutar `l->add("11x"); l->add("22y"); l->add("33z");`, el ultimo insertado queda en la cabeza:

[czo --> ( "32z" | * ) --> ( "22y" | * ) --> ( "11x" | * ) --> (centinela | NULL)]

## Vision Recursiva (cabeza() y resto())

Una lista no vacia se define recursivamente como la combinacion de su primer dato (cabeza) y la sublista formada por los nodos siguientes (resto):

_Lista = Cabeza_

- cabeza() retorna `czo -> get_dato()` (previa verificacion de !esVacia()).

- resto() devuelve `new Lista(czo -> get_next())`, envolviendo el puntero al segundo nodo dentro de una nueva vista `Lista<T>*` sin duplicar los datos en memoria.

## Recorridos y Operaciones Fundamentales de Lista<T>

- `toPrint(string p)` - estrategia recursiva - concatena desde `cabeza() y resto()->toPrint(p)` y corta cuando esVacia() - complejidad O(n).

- `toPrint2() / toPrint3()` - estrategia iterativa - usa `Nodo<T>* aux = czo;` y avanza con `while (aux -> get_next() != NULL)` para no imprimir el centinela - complejidad O(n).

- `suma(T i)` - estrategia recursiva (acumulador) - si es vacia retorna i, sino `resto() -> suma(i + cabeza())` (acumula en el camino de ida) - complejidad O(n).

- `size()` - estrategia recursiva - `esVacia() ? 0 : 1 + resto() -> size()` - complejidad O(n).

- `last()` - estrategia recursiva - si `resto() -> esVacia()` retorna cabeza() sino `resto() -> last()` - complejidad O(n).

- `borrar()` - estrategia directa (cabeza) - guarda `tmp = czo`, avanza `czo = czo -> get_next();` y libera `delete tmp;` - complejidad O(1).

- `borrar_last()` - estrategia recursiva - cuando `(czo -> get_next()) -> get_next() == NULL`, czo es el ultimo valido y entonces `delete czo->get_next(); y czo->set_next(NULL);` convirtiendo al antiguo ultimo dato en el nuevo centinela sin necesitar el puntero anterior - complejidad O(n).

- `~Lista()` - destructor iterativo - ejecuta `while (!esVacia()) borrar();` y finalmente `delete czo;` para liberar tambien al centinela - complejidad O(n).

- `concat(Lista* l1)` - estrategia recursiva (retorno) - baja con `this -> concat(l1 -> resto());` y luego hace `this -> add(l1 -> cabeza());` en el camino de retorno para insertar desde el ultimo elemento de l1 hacia el primero y conservar su orden original - complejidad O(n).

- `copy()` - clonado - crea un `aux = new Lista();`, llama a `aux -> concat(this);` y vuelve a invocar tomar(n) - complejidad O(n).

- `tomar(int n)` - estrategia recorte recursivo - mientras `this -> size() > n`, llama a borrar_last() y vuelve a invocar tomar(n) - complejidad O(n^2).

- `esta(T d)` - estrategia busqueda recursiva - si esVacia() retorna false, si `cabeza() == d` retorna true, sino `resto() -> esta(d)` - complejidad O(n).

## Insercion Ordenada(addOrdenado), Borrado por Valor(borrarDato) e Insercion por Posicion

1. Insercion Ordenada (`addOrdenado` -> `addO(T d, Nodo<T>* ant)`):
   Usa un puntero ant (iniciado en NULL) que registra el nodo previo al czo actual y contempla 4 casos exactos:

   - Lista vacia (esVacia()): Inserta al principio con add(d).

   - `d < czo -> get_dato() y ant == NULL`: es menor que el primer elemento, pasa a ser la nueva cabeza con add(d).

   - `d < czo -> get_dato() y ant != NULL`: insercion en el medio entre ant y czo (`nuevo->set_next(ant -> get_next()); ant->set_next(nuevo);`).

   - `d >= czo->get_dato()`: si `(czo->get_next())->get_next() == NULL` (es el ultimo dato antes del centinela), enlaza nuevo entre czo y el centinela; en el caso contrario llama recursivamente a `resto() -> addO(d, czo)`.

2. Eliminacion por Valor (borrarDato -> borrarD(T d, Nodo<T>* ant)):
   si `d == cabeza()`; cuando ant == NULL llama a borrar(), y si esta en el medio o al final puentea el nodo con `ant->set_next(czo->get_next()); delete czo;`. Si no coincide, avanza con `resto()->borrarD(d, czo)`.

3. Insercion en Posicion o Despues de un Nodo (sin centinela):
   - Si ya se dispone del puntero al nodo anterior (por ejemplo, insertar despues del segundo nodo), la insercion toma O(1) con dos pasos en orden estricto para no perder el resto de la lista:
     1. `nuevo ->  siguiente = anterior -> siguiente;`

     2. `anterior -> siguiente = nuevo;`

   - Si se pide inserrtar en un indice posicion, se trata aparte el caso posicion == 0 (cambia cabeza) y para posicion > 0 se avanza con un puntero temp exactamente posicion - 1 pasos hasta pararse en el nodo previo.
