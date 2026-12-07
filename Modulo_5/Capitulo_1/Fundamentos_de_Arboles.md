# Fundamentos y Terminologia de Arboles

Un arbol es una estructura de datos jerarquica y no lineal compuesta por nodos que almacenan informacion. A diferencia de las estructuras lineales (donde cada elemento tiene a lo sumo un sucesor) y de los grafos (que admiten multiples caminos y ciclos), un arbol impone una jerarquia estricta donde cada nodo puede tener varios sucesores (hijos), pero un unico predecesor (padre), lo que impide la formacion de ciclos.

### Componentes principales

- _Raiz:_
  Unico nodo del arbol sin padre; es ancestro de todos los demas nodos.

- _Padre, Hijos y Hermanos:_
  Si una arista conecta n1 hacia n2, n1 es el padre y n2 es el hijo; los nodos que comparten el mismo padre son hermanos.

- _Hoja (nodo terminal) vs. Nodo interno:_
  Una hoja no tiene hijos; cualquier nodo con al menos un hijo es un nodo interno.

- _Subarbol:_
  Subconjunto formado por un nodo n y todos sus descendientes; define la naturaleza recursiva de los arboles.

- _Camino y Longitud:_
  Un camino es una secuencia contigua de aristas entre dos nodos; su longitud es el numero de aristas que contiene (la cantidad de nodos menos 1).

- _Profundidad / Nivel de un Nodo:_
  Longitud del unico camino desde la raiz hasta ese nodo (la raiz tiene profundidad 0).

- _Altura del Arbol:_
  Longitud del camino mas largo desde la raiz hasta una hoja.
