# Algoritmos de Busqueda Clasicos y Avanzados

## Busqueda Lineal (Secuencial)

Recorre la coleccion elemento por elemento comparando cada valor contra la clave hasta hallarla o llegar al final.

- _Prerequisitos:_
  Ninguno (funciona sobre datos desordenados, arreglos o listas enlazadas).

- _Complejidad:_
  Mejor caso O(1), promedio O(n), peor caso O(n); espacio O(1).

```cpp
int busquedaLineal(const int arr[], int n, int objetivo){
  for (int i = 0; i < n; i++){
    if(arr[i] == objetivo){
      return i;
    }
    return -1;
  }
}

```

## Busqueda Binaria (Dicotomica)

Aplica Divide y Venceras: compara el elemento central del intervalo activo con el objetivo; si es menor, descarta toda la mitad izquierda (`inicio = medio + 1`); si es mayor, descarta la mitad derecha (`fin = medio - 1`), reduciendo el espacio de busqueda a la mitad en cada paso.

- _Prerequisitos:_
  Arreglo ordenado con acceso aleatorio O(1).

- _Complejidad Temporal:_
  Mejor caso O(1) (en el centro inicial), promedio y peor caso O(log 2 n)(a lo sumo 1 [log 2 n] comparaciones).

- _Complejidad Espacial:_
  O(1) en su version iterativa (optima) vs. O(log n) en su version recursiva debido a la pila de llamadas (Call Stack).

```cpp
int busquedaBinaria(const int arr[], int n, int objetivo) {
  int inicio = 0, fin = n - 1;
  while (inicio <= fin){
    int medio = inicio + (fin - inicio) / 2;
    if (arr[medio] == objetivo){
      return medio;
    }
    if (arr[medio] < objetivo){
      inicio = medio + 1;
    } else {
      fin = medio - 1;
    }
    return -1;
  }
}

```
