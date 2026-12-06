# Fundamentos y Propiedades del Ordenamiento (Sorting)

Ordenar consiste en reorganizar una coleccion de registros en orden ascendente o descendente respecto de un campo denominado clave. Cuando todos los datos residen en memoria principal (RAM) se habla de ordenamiento interno; cuando el volumen excede la RAM y se procesa sobre archivos en disco mediante fases de separacion en tramos y fusion, se denomina ordenamiento externo.

Tres atributos de diseño determinan la idoneidad de cada algoritmo:

- _Estabilidad (Stable):_
  Si dos registros tienen la misma clave, conservan tras el ordenamiento el mismo orden relativo que tenian en la entrada original (crucial al ordenar por multiples claves, como apellido y luego comision).

- _En el lugar (In-Place):_
  Ordena dentro del mismo arreglo original usando solo O(1) de memoria auxiliar sin exigir arreglos temporales de tamaño O(n).

- _Adaptatividad:_
  Aprovecha el orden parcial preexistente en la entrada para reducir su tiempo de ejecucion (por ej, bajando a O(n) en arreglos ya ordenados).
