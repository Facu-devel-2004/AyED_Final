# Arbol Binario de Busqueda

## Definicion Recursiva y Propiedad Global

Un Arbol Binario de Busqueda (ABB) es un arbol binario donde, para todo nodo p:

1. Todos los valores del subarbol izquierdo de p son estrictamente menores que p->dato (no basta con verificar solo el hijo inmediato).

2. Todos los valores del subarbol derecho de p son estrictamente mayores que p->dato.

3. Tanto el subarbol izquierdo como el derecho son, a su vez, ABB validos.

- _Ventajas sobre arreglos ordenados:_
  Permite busquedas, inserciones y eliminaciones dinamicas en tiempo proporcional a su altura h, evitando el costo O(n) de desplazar elementos en memoria contigua.

- _Riesgo de degeneracion:_
  La forma del ABB depende del orden de llegada de las claves. Si los datos se insertan ya ordenados cada nodo se encadena sobre un unico lado y el ABB degenera en una lista enlazada de altura h = n - 1, degradando todas las operaciones de O(log n) a O(n).

## Recorrido de un Arbol Binario

Los tres recorridos en profundidad (DFS) visitan el subarbol izquierdo antes que el derecho; el prefijo indica cuando se procesa la raiz R:

- _Preorden:_
  - R -> Izq -> Der

  - Copiar/Clonar un arbol; obtener notacion prefija.

- _Inorden:_
  - Izq -> R -> Der

  - En un ABB, visita todos los elementos ordenados en forma estrictamente ascendente.

- _Posorden:_
  - Izq -> Der -> R

  - Librerar memoria en el destructor (elimina los hijos antes que al padre); evaluar arboles de expresion.

- _Por niveles (BFS):_
  - Nivel 0, Nivel 1, Nivel 2...

  - Se implementa iterativamente con una `queue<Nodo*>`; util para recorrido en anchura.

## Eliminacion en un ABB (Los 3 Casos)

Borrar una clave preservando el invariante del ABB contempla exactamente 3 casos:

1. _Caso 1 -- El nodo es una hoja:_
   Se libera directamente con delete y el puntero correspondiente del padre pasa a nullptr.

2. _Caso 2 -- El nodo tiene un solo hijo:_
   El padre apunta directamente al unico hijo y se libera el nodo borrado.

3. _Caso 3 -- El nodo tiene dos hijos:_
   Se reemplaza el valor del nodo por su predecesor inorden (el mator nodo del subarbol izquierdo) o por su sucesor inorden (el menor nodo del subarbol derecho); luego se elimina ese nodo reemplazante en subarbol original, el cual siempre recae en el Caso 1 o en el Caso 2 porque no puede tener dos hijos.
