# Tablas de Dispersion (Hash Tables)

## Definicion del TDA y Proposito

Una Tabla de Dispersion es una estructura formada por M celdas accesibles directamente mediante un indice calculado por una funcion hash h(clave). Su principal ventaja es ofrecer busqueda, insercion y eliminacion en tiempo promedio constante O(1). En contrapartida, no mantiene los elementos ordenados ni soporta eficientemente recorridos ordenados ni busquedas de minimo/maximo o rangos.

## Factor de Carga ($\lambda$)

Mide el nivel de ocupacion de la tabla:

$\lambda$ = N(Numero de elementos almacenados) / M(Capacidad total de celdas de la tabla)

- _En dispersion abierta (encadenamiento):_
  $\lambda$ puede superar 1.0 (representa la longitud medida de cada lista enlazada; se recomienda mantener un aproximado a 1).

- _En dispersion cerrada (direccionamiento abierto):_
  $\lambda$ nunca puede superar 1.0, y por rendimiento debe mantenerse estrictamente < 0.5 (tabla sobredimensionada el menos al doble: M >= 2N).

## Funciones de Dispersion

Una funcion Hash h : X -> {0, 1, ... , M - 1} convierte una clave de entrada en un indice valido dentro del arreglo de la tabla. Debe cumplir 3 propiedades:

- _Determinismo:_
  Para una misma clave devuelve siempre el mismo indice.

- _Distribucion Uniforme:_
  Reparte las claves hoogeneamente sobre [0, M - 1] minimizando colisiones.

- _Bajo Costo Computacional:_
  Se evalua en tiempo constante O(1).

## Colisiones y Solucion

Por el principio de Palomar de Dirichlet, las colisiones son inevitables: dos claves distintas producen el mismo indice (k1 != k2 ^ h(k1) = h(k2)). Existen dos formas de resolverla:

1. _Dispersion Abierta / Encadenamiento:_
   Cada celda tabla[i] almacena la cabecera de una lista enlazada que agrupa todas las claves que colisionaron en el indice i.
   - Operaciones:
     Insercion al principio de la lista de tabla[h(k)] en O(1); busqueda y eliminacion fisica estandar sobre la lista correspondiente (promedio O(1 + $\lambda$), peor caso O(n) si todo cae en la misma celda).

   - Ventajas / Desventajas:
     Admite $\lambda$ > 1 y la eliminacion fisica trivial; consume memoria extra en punteros y pierde localidad de cache.

2. Dispersion Cerrada / Direccionamiento Abierto:
   Todos los elementos residen dentro del mismo arreglo principal. Si la celda h(k) esta ocupada, se recorra una secuencia de sondeo (probing) circular hasta hallar un hueco libre:
   - Exploracion Lineal (h(k, i) = (h´(k) + i)).

   - Exploracion Cuadratica (h(k, i) = (h´(k) + i^2)).

   - Doble Dispersion (h(k, i) = (h1(k) + i . h2(k))).

### Problematica del Borrado en Dispersion Cerrada

- _¿Porque NO se puede borrar poniendo la celda simplemente como NULL?_
  Porque si una clave B colisiono A y se ubico mas adelante en la secuencia de sondeo, al borrar A y marcar su celda como NULL, una busqueda futura de B se detendria prematuramente al ver el hueco NULL y declararia erroneamente que B no existe.

- Solucion:
  Cada celda maneja 3 estados: VACIO, OCUPADO yy BORRADO. Al buscar, se atraviesan las celdas BORRADO y solo se detiene al hallar la clave o una celda VACIO; al insertar, una celda BORRADO si puede reutilizarse.
