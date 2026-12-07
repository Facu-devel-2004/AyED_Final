# Tipos de Arboles y Aplicaciones Clasicas

## Arboles Generales, m-arios y Binarios

- _Arbol General:_ Cada nodo puede tener un numero arbitrario de hijos; dinamicamente se representa haciendo que cada nodo almacene su dato y un puntero a una lista enlazada de punteros hijos.

- _Arbol m-ario:_
  Cada nodo tiene como maximo m hijos.

- _Arbol Binario:_
  Caso particular con m = 2, donde cada nodo tiene 0, 1 o 2 subarboles distinguidos estrictamente como subarbol izquierdo y derecho.

## Arbol Binario Lleno (Full) vs. Completo (Complete)

Es fundamental no confundir ambos terminos en preguntas teoricas:

- _Lleno (Full):_
  - Cada nodo tiene exactamente 0 o 2 hijos (ningun nodo tiene un unico hijo).
  - Puede tener ramas desiguales; ser lleno no implica se completo.

- _Completo (Complete):_
  - Todos los niveles estan completamente llenos, salvo posiblemente el ultimo, cuyos nodos se agrupan lo mas a la izquierda posible.
  - Permite almacenar el arbol en un arreglo sin punteros y garantiza una altura minima de [log 2 n] + 1 niveles.

## Aplicaciones Clasicas de Arboles Binarios

- _Arbol de Expresion:_
  Los operadores (+, -, *, /) residen en los nodos internos y los operandos (variables o constantes) en las hojas. La jerarquia del arbol codifica implicitamente la precedencia sin necesidad de parentesis (la raiz es la ultima operacion en evaluarse). Recorrer el arbol en preorden, inorden y posorden genera respectivamente la notacion prefija (polaca), infija y posfija (polaca inversa).

- _Arbol de Huffman (Compresion de texto):_
  Asigna codigos binarios de longitud variable segun la frecuencia de cada simbolo; menos bits a los caracteres mas frecuentes (cerca de la raiz) y mas bits a los menos frecuentes. Los simbolos se ubican unicamente en las hojas y el codigo se forma leyendo el camino desde la raiz lo que garantiza la propiedad libre de prefijos (ningun codigo es prefijo de otro) para decodificar sin ambiguedad.
