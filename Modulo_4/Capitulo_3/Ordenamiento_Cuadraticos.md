# Ordenamientos Cuadraticos O(n^2)

## Ordenamiento Burbuja (Bubble Sort)

Comapara pares de elementos adyacentes (arr[j] y arr[j + 1]) e intercambia si estan desordenados. En cada pasada completa, el elemento mayor "burbujea" hacia si posicion definitiva en el extremo derecho.

```cpp
void bubbleSort(int arr[], int n){
  bool huboIntercambio;
  int pasadas = 0;
  do {
    huboIntercambio = false;
    for (int j = 0; j < n - 1 - pasadas; j++){
      if (arr[j] > arr[j + 1]){
        swap(arr[j], arr[j + 1]);
        huboIntercambio = true;
      }
    }
    pasadas++;
  } while (huboIntercambio);    //Mientras sea verdadero
}

```

Tambien existe la forma de encerrar dos ciclos for para lograr el algoritmo burbuja.

## Ordenamiento por Seleccion (Selection Sort)

En cada pasada fill (de 0 a n - 2), recorre el subarreglo restante [fill .. n - 1] buscando el indice pos_min del elemento minimo y efectua a lo sumo un unico intercambio con arr[fill].

Con mis palabras, basicamente por cada pasada completa se queda con el menor, y lo acomoda, asi hasta que no quede ninguno mas desordenado.

```cpp
void selectionSort(int arr[], int n){
  for (int fill = 0; fill <= n - 2; fill++) {
    int pos_min = fill;
    for (int next = fill + 1; next < n; next++) {
      if(arr[next] < arr[pos_min]){
        pos_min = next;
      }
      if (pos_min != fill){
        swap(arr[fill], arr[pos_min]);
      }
    }
  }
}

```

## Ordenamiento por insercion (Insertion Sort)

Mantiene el prefijo [0 .. next_pos - 1] siempre ordenado. Toma next_val = arr[next_pos] y desplaza hacia la derecha todos los elementos mayores que el hasta abrit el hueco donde insertarlo (como ordenar cartas en la mano).

```cpp
void insertionSort(int arr[], int n){
  for (int next_pos = 1; next_pos < n; next_pos++) {
    int next_val = arr[next_pos];
    int j = next_pos;
    while (j > 0 && next_val < arr[j - 1]) {
      arr[j] = arr[j - 1];
      j--;
    }
    arr[j] = next_val;
  }
}

```
