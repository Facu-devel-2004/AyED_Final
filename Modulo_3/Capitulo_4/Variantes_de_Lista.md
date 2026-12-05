# Variantes de Listas: Doblemente Enlazada y Circulares

## Lista Doblemente Enlazada

Cada nodo almacena tres campos: el dato, un puntero al nodo siguiente (adelante) y un puntero al nodo anterior (atras), permitiendo recorridos bidireccionales.

- Insercion despues de un nodo (con 4 enlaces):

```cpp
nuevo -> adelante = anterior -> adelante;
if(anterior -> adelante != NULL){
  anterior -> adelante -> atras = nuevo;
}
anterior -> adelante = nuevo;
nuevo -> atras = anterior;

```

- Eliminacion de un nodo actual:

  - Si es la cabeza (`actual == cabeza`); avanza `cabeza = actual -> adelante;` y, si la lista no quedo vacia, fija `cabeza -> atras = NULL;`.

  - Si es un nodo intermedio (`actual -> adelante != NULL`); enlaza mutuamente sus vecinos (`actual->atras->adelante = actual->adelante;` y `actual->adelante->atras = actual->atras;`).

  - Si es el ultimo nodo; fija `actual->atras->adelante = NULL;`

## Lista Circular

El ultimo nodo enlaza de vuelta con el primer nodo, de modo que no existe un puntero NULL al final ni un principio o fin absolutos; solo se mantiene un nodo de acceso (lc) (frecuentemente apuntado al ultimo nodo para acceder en O(1) tanto al ultimo como al primero `lc->next`).

- _Recorrido sin bucle infinito:_
  Como nunca se llega a NULL, se utiliza un ciclo `do { ... p = p->next; } while (p != lc);` verificando primero que `lc != NULL`.

- _Casos borde en eliminacion:_
  - Lista de un solo nodo; se detecta con la condicion `lc == lc->next`, en cuyo caso al borrarlo se fija `lc = NULL;`.

  - Borrado del nodo de acceso lc; antes de hacer delete, se actualiza lc al nodo anterior para no perder la referencia a la lista.
