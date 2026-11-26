# Recursion Lineal con Retorno sobre Vectores y Enteros

Una recursion es lineal cuando cada activacion realiza como maximo una unica llamada recursia a si misma. A diferencia de los procedimientos void, estas funciones construyen un valor de retorno combinando el dato local con el resultado devuelto por el marco inferior durante la fase de desapilado.

## Suma de Elementos de un Vector (`suma(int v[], int n)`)

- Caso Base:
  `v[0]` si n = 0.

- Caso Recursivo:
  `v[n] + suma(v, n - 1)` si n > 0.

- Codigo:

```cpp
int suma(int v[], int n){
  if(n == 0){
    return v[n];
  }
  return v[n] +  suma(v, n - 1);
}

```

### Elemento Maximo de un Vector (`mayor(int v[], int n)`)

```cpp
int mayor(int v[], int n){
  if (n == 0){
    return v[n];
  }
  int may = mayor(v, n - 1);

  //Recordar que por la pila de llamadas la verificacion se hace desde n = 1, hasta n = n.
  return (v[n] > may) ? v[n] : may;

  //Este uso del operador ternario se puede escribir de la siguiente manera.
  // if(v[n] > may){
  //   return v[n];
  // } else {
  //   return may;
  // }
}

```

_La Trampa (de O(n) a O(2^n)):_
Si elimino la variable auxiliar (int may) y escribo `return (v[n] > mayor(v, n - 1) ? v[n] : mayor(v, n - 1);`, cada que `v[n]` no sea el maximo el operador ternario volveria a invocar a la funcion mayor una segunda vez. Conviertiendola en una Recursion Binaria redundante que duplica las llamadas en cada nivel, degradando el tiempo de ejecucion de lineal O(n) a exponencial O(2^n).

## Multiplicacion por Sumas Sucesivas (`multi(int a, int b)`)

Para b >= 0, el producto a x b se define como sumar a consigo mismo b veces, con caso base 0 (neutro de la suma):

- Caso Base:
  0 si b = 0.

- Caso Recursivo:
  `a + multi(a, b - 1)` si b > 0

- Codigo:

```cpp
int multi(int a, int b){
  if (b == 0){
    return 0;
  }
  return a + multi(a, b - 1);
}

```

## Error Clasico en Expresiones Recursivas (--n vs. n - 1)

Escribir sentencias como `return n * factorial(--n)`, a diferencia del (n - 1) (que calcula un valor temporal sin alterar n), el operador --n modifica la variable local n con efecto secundario dentro de la misma expresion donde n vuelve a leerse como operando de *.
