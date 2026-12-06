# Ordenamiento de Shell (Shell Sort) -- Incrementos Decrecientes

El cuello de botella del Insertion Sort es que solo mueve elementos de a 1 posicion por desplazamiento. Shell Sort supera esto aplicando Insertion Sort sobre sublistas de elementos separados por una brecha (gap) que disminuye progresivamente hasta llegas a gap = 1. Al llegar a la pasada final (gap = 1), los elementos pequeños ya viajaron a grandes saltos hacia el inicio y el arreglo esta casi ordenado, permitiendo que la insercion final sea sumamente veloz.

```cpp
void shellSort(int arr[], int n){
  int gap = n / 2;
  while (gap > 0) {
    for (int next_pos = gap; next_pos < n; next_pos++){
      int next_val = arr[next_pos];
      int j = next_pos;
      while (j >= gap && next_val < arr[j - gap]){
        arr[j] = arr[j - gap];
        j -= gap;
      }
      arr[j] = next_val;
    }
    if(gap == 2) gap = 1;
    else gap = int(gap / 2.2);    // Recomendado por la catedra
  }
}

```
