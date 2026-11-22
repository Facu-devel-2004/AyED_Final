# Fundamentos de la Recursividad

Una funcion es recursiva cuando se invoca a si misma para resolver un problema descomponiendolo en instancias mas pequeñas y equivalentes del mismo problema. En C++ cualquier funcion puede ser recursiva excepto el main(), que segun el estandar no debe llamarse a si misma.

## Estructura Obligatoria y Condiciones de Correccion

Toda funcion recursiva correcta debe contener exactanemte dos componentes estructurales:

- _Caso Base (Condicion de parada):_
  Es la instancia mas elemental del problema cuyo resultado se conoce de forma mas directa, sin realizar nuevas llamadas recursivas, deteniendo la cadena de invocaciones.

- _Caso Recursivo (Paso Inductivo):_
  Expresa la solucion del problema combinando una parte que la funcion sabe resolver en el paso actual con una o mas llamadas a si misma sibre argumentos modificados que se acercan progresivamente al caso base.

Para verificar formalmente que una funcion recursiva es correcta y terminara sin provocar una recursion infinita, debe cumplir 3 reglas:

1. _Convergencia:_
   Cada llamada recursiva debe reducir el tamaño o distancia del problema acercandose inexorablemente al caso base.

2. _Validez del Caso Base:_
   Al alcanzar la condicion de corte, la funcion debe devolver (o ejecutar) el resultado exacto para ese caso elemental.

3. _Validez del Paso Inductivo:_
   Asumiendo que las llamadas recursivas sobre subproblemas mas pequeños devuelven el resultado correcto, la combinacion que realiza la funcion debe producir el resultado correcto para el problema actual.

## Recursion Directa vs. Recursion Indirecta (Mutua)

- _Recursion Directa:_
  El cuerpo de f() contiene al menos una sentencia que invoca directamente a f().

- _Recursion Indirecta:_
  La funcion f() invoca a una funcion g(), la cual (directamente o a traves de otras funciones) termina invocando nuevamente a f().
