# La Pila de Ejecucion (Call Stack) y el Segmento Pila

Cada vez que un programa en C++ invoca una funcion (sea recursiva o no), el sistema operativo gestiona la ejecucion mediante una estructura LIFO (Last-In, First-Out) ubicada en el segmento de memoria llamado Pila de Llamadas (Call Stack).

## Registros de Activacion (Stack Frames)

Al producirse una llamada a funcion, el sistema apila (push) un nuevo marco de pila o registro de activacion en la cima del stack. Cada marco almacena de manera independiente:

- _Direccion de Retorno:_
  La instruccion exacta en la funcion llamadora a la que debera volver el control cuando termine la llamada actual.

- _Parametros Recibidos:_
  Las copias locales (o referencias/direcciones) de los argumentos de esa invocacion especifica.

- _Variables Locales Automaticas:_
  El espacio de memoria exclusivo de las variables declaradas dentro de esa instancia de la funcion.

Cuando una llamada llega a su final o ejecuta return, su marco de pila se dasapila (pop), sus variables locales dejan de existir y el control regresa a la direccion de retorno almacenada en el marco que ahora queda en la cima.

## Desbordamiento de Pila (Stack Overflow)

El espacio asignado al stack segment es finito. Si se omite el caso base, si el paso recursivo no converge hacia el, o si la profundidad de llamadas excede la memoria reservada para la pila, se acumulan demasiados registros de activacion y el programa colapsa con un desbordamiento de pila.
