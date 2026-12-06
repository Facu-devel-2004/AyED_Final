# Ordenamientos Log-Lineales O(n . log n)

## Ordenamiento por Mezcla (Merge Sort) -- Divide y Venceras

Divide el arreglo por la mitad de forma recursiva hasta obtener subarreglos de 1 elemento (caso base) y luego los fusiona (merge) en el camino de retorno en una unica secuencia ordenada.

"Agregar ejemplo de codigo"

## Ordenamiento por Monticulo (Heap Sort)

Aprovecha en Max-Heap (arbol binario completo donde todo nodo padre es mayor o igual que sus hijos) representado implicitamente dentro del mismo arreglo sin usar punteros. Consta de 2 fases:

- _Fase 1 -- Construccion del Max-Heap:_
  Aplica heapify (hundimiento) desde el ultimo nodo interno (n / 2 - 1) hacia la raiz (0).

- _Fase 2 -- Extraccion Iterativa:_
  Intercambia la raiz A[0] (maximo actual) con el ultimo elemento activo del heap, reduce el tamaño logico del heap en 1 y hunde la nueva raiz en O(log n).

"Agregar ejemplo de codigo"

## Ordenamiento Rapido (Quick Sort) -- Particion y Peor Caso

A diferemcia de Merge Sort (donde la division al medio es trivial y el trabajo pesado ocurre al combinar en el retorno), en Quick Sort el trabajo pesado ocurre al dividir (particionar) en la ida; elige un pivote, ubica a su izquierda todos los elementos <= pivote (A1) y a su derecha todos los >= pivote (A2), dejando al pivote en su posicion final definitiva; luego ordena recursivamente A1 y A2 sin necesitdad de fase de combinacion.

"Agregar ejemplo de codigo"

### Profundidad de pila y casos de complejidad

- _Mejor y Promedio (O(n . log n), pila O(log n)):_
  Particiones balanceadas. Por su localidad de cache y bajas constantes es el algoritmo mas rapido en la practica para datos aleatorios.

- _Peor Caso (O(n^2), pila O(n)):_
  Si el arreglo ta viene ordenado o inverso y se toma siempre el primer o ultimo elemento como pivote, cada particion genera subarreglos de tamaño 0 y n - 1, degenerando el arbol de llamadas en una cadena lineal de profundidad n.
