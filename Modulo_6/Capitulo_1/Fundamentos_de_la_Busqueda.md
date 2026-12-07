# Fundamentos y Restricciones de la Busqueda

La busqueda es la operacion algoritmica que localiza la posicion de un elemento objetivo (clave) dentro de una coleccion de datos o confirma su ausencia. Elegir el metodo adecuado depende de dos grupos de factores:

## Criterios de Evaluacion

- _Complejidad Temporal:_
  Mejor caso (ej. el dato esta en la primera celda evaluada, O(1)), caso promedio (distribucion tipicas de entradas) y peor caso (ultima posicion examinada o ausencia).

- _Complejidad Espacial:_
  Memoria auxiliar requerida mas alla de los datos originales (O(1) en esquemas iterativos in-place vs. O(log n) en recursivos o O(n) en tablas/arboles auxiliares).

- _Dinamica y Frecuencia:_
  Si las busquedas son esporadicas, no compensa pagar el costo de preprocesamiento (O(n . log n) para ordenar o construir indices); si son muy frecuentes sobre un conjunto estatico o semiestatico, amortizar el ordenamiento o indexar mediante hashing resulta decisivo.

## Restricciones Fisicas y Estructurales

- _Relacion de Orden:_
  La busqueda binaria y la busqueda por interpolacion exigen una coleccion estrictamente ordenada.

- _Tipo de Acceso Subyacente:_
  - _Acceso Aleatorio:_
    Arreglos nativos y vecto permiten saltar a cualquier indice i en O(1), habilitando busqueda binaria e interpolacion.

  - _Acceso Secuencial:_
    En listas enlazadas (list, nodos con punteros), llegar al elemento k cuesta O(k), lo que imposibilita aplicar busqueda binaria en tiempo logaritmico sobre ellas.

  - _Estructuras Jerarquicas:_
    Los ABB y arboles balanceados combinan busquedas rapidas con inserciones y borrados dinamicos.

### Arbol de decision rapido para elegir metodo de busqueda

¿Estan ordenados?

- Si -> ¿Ditribucion numerica uniforme? -> Si: interpolacion O(log(log n)) | No: Binaria O(log n).

- No -> ¿Acceso frecuente / gran volumen? -> Si: Tabla Hash O(1) | No (o n chico): Lineal O(n).
