# Camino de Ida (Apilado) vs. Camino de Retorno (Desapilado)

En las funciones recursivas de tipo void la ubicacion exacta de las instrucciones respecto a la llamada recursiva cambia por completo el orden de ejecucion.

## Recorrido sobre Arreglos (`impre (int v[], int n)`)

```cpp
void impre(int v[], int n){
  //Caso Base
  if (n == 0){
    cout << v[n] << endl;
  } else {
    //Si descomento la siguiente linea se imprime inversamente.
    //cout << v[n] << endl;
    impre(v, n - 1);
    //Debido a que se acumula y salen en forma LIFO, esta se imprime en orden.
    cout << v[n] << endl;
  }
}

```

Mientras n > 0, cada instancia queda pausada justo en la linea de impre(v, n - 1) esperando a que el subproblema menor termine. Al llegar a n == 0, se imprime v[0] y comeinza el desapilado en orden LIFO reanudando las lineas que quedaron pendientes debajo de la llamada recursiva.

## Recorrido de Cadenas con Punteros (`impreD(char *p)`)

```cpp
void impreD(char *p){
  if(*p != '\0'){
    cout << *p << endl;
    impreD(p + 1);
    //Si la descomento se imprime al revez, debido a la acumulacion y que inicio desde el primer char.
    //cout << *p << endl;
  }
}

```

Imprimir en ida muestra la cadeda al derecho y hacerlo en el retorno invierte la cadena. Este mismo principio permite imprimir una lista simplemente enlazada al reves sin usar estructuras auxiliares.
