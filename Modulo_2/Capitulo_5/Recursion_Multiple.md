# Recursion Multiple (Bifurcada) y Explosion Exponencial

Cuando una activacion invoca a la propia funcion dos o mas veces, el flujo deja de ser una cadena lineal y forma un arbol de llamadas recursivas.

## Serie de Fibonacci (Peligro de la Recomputacion)

La definicion matematica F0 = 0, F1 = 1, Fn = F(n - 1) + F(n - 2) conduce a una implementacion recursiva directa con dos llamadas `return fibonacci(n - 1) + fibonacci(n - 2);`.

- Cada nivel duplica aprox. la cantidad de invocaciones (O(2^n), mas precisamente (O(o^n)) con o = ((1 + ¬5) / 2)), recalculando repetidamente los mismos subproblemas.

- Para calcular solo F30 se requieren del orden de 2^30 (cerca de mil millones) de llamadas. Este es el contraejemplo clasico de cuando la recursion ingenua no debe usarse frente a una version iterativa O(n).

## Torres de Hanói - Divide y Venceras

El problema consiste en trasladar n discos ordenados de mayor (base) a menor (cima) desde una varilla Origen(a) hasta una varilla Destino(c) usando una varilla Auxiliar(b), respetando dos reglas: mover un solo disco a la vez y nunca colocar un disco grande sobre uno pequeño.

La estrategia de _Divide y Venceras_ descompone el problema de tamaño n en 3 pasos:

1. Mover recursivamente los n - 1 discos superiores desde el Origen hacia Auxiliar (usando Destino como pivote).

2. Mover el disco base n directamente desde el Origen hacia Destino.

3. Mover recursivamente los n - 1 discos desde Auxiliar hacia Destino (usando Origen como pivote)

- Codigo:

```cpp
void hanoi(char a, char c, char b, int n){
  if (n > 0){
    hanoi(a, b, c, n - 1);
    // Paso 2
    cout << "Mover " << n << " desde " << a << " hasta " << c << endl;
    hanoi(b, c, a, n - 1);
  }
}

```

### Analisis de Complejidad de Hanoi (Temporal vs. Espacial)

- Complejidad Temporal:
  La cantidad total de movimientos satisface la recurrencia:

M(n) = (0 si n = 0) (2 . M(n - 1) + 1 si n > 0) => M(n) = 2^n - 1

Para n = 2 se realizan 7 movimientos, para n = 5 se realizan 31. Su costo en tiempo es exponencial (O(2^n)).

- Complejidad Espacial (Call Stack):
  Aunque se ejecutan 2^n - 1 llamadas en total, no coexisten todas al mismo tiempo en la pila. Al terminar la primera rama recursiva (Paso 1), todos sus marcos se desapilan antes de iniciar la segunda rama (Paso 3). Por lo tanto, el maximo de marcos simultaneos en memoria equivale a la altura del arbol, es decir O(n).
