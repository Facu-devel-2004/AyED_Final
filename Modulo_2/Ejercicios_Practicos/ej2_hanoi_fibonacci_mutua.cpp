#include <iostream>

using namespace std;

// Prototipos para recursión indirecta (mutua)
void funcionA(char c);
void funcionB(char c);

// Torres de Hanói con la firma exacta de la cátedra:
// a = Origen, c = Destino, b = Auxiliar, n = cantidad de discos.
// Cada vez que se ejecuta el movimiento central (Paso 2), debe imprimir:
// "Mover disco " << n << " desde " << a << " hasta " << c << endl;
// e incrementar movimientos++.
void hanoi(char a, char c, char b, int n, int &movimientos) {
  // DONE: Implementar aquí
  // Seguir func. mediante grafico propio.
  if(n > 0){
    // DONE: Error de compilación y de conteo: el '&' va solo en la firma del parámetro por referencia, no al llamar a la función.
    // Además, 'movimientos' debe incrementarse una sola vez en el paso central (junto al cout), no en las llamadas recursivas.
    hanoi(a, b, c, n - 1, movimientos);
    // DONE: 'movimientos + 1' no modifica la variable, solo imprime un 1 pegado al texto (por eso el total queda en 0).
    // Dejá el cout solo con el mensaje del enunciado e incrementá 'movimientos' aparte (ej. movimientos++).
    cout << "Mover disco " << n << " desde " << a << " hasta " << c << endl;
    movimientos++;

    // DONE: Mismo problema que en la primera llamada: pasá 'movimientos' directamente sin '&' ni '++'.
    hanoi(b, c, a, n - 1, movimientos);
  }
}

// Fibonacci recursivo clásico: F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2).
// Al entrar a la función debe incrementar llamadas++.
unsigned long long fibRecursivo(int n, unsigned long long &llamadas) {
  // DONE: Implementar aquí
  // DONE: Falta incrementar el contador 'llamadas' al entrar a la función (antes de los casos base).
  llamadas += 1;
  // DONE: Falta el segundo caso base (n == 1); al llamar con n - 2, cuando n es 1 cae en -1 y entra en recursión infinita.
  // DONE: Un número nunca puede ser 0 y 1 a la vez ('&&'), así que nunca entra al caso base y da Segmentation fault.
  // Además F(0) y F(1) no retornan lo mismo: separalos (o devolvé 'n' cuando n <= 1) porque F(0) = 0 y F(1) = 1.
  if(n == 0) {
    return 0; 
  } else if (n == 1){
    return 1;
  }

  // DONE: Error de compilación y de fórmula: a las llamadas recursivas les falta el segundo argumento (llamadas),
  // y la definición de Fibonacci suma los dos términos anteriores sin ese '1 +' adelante.
  return fibRecursivo(n - 1, llamadas) + fibRecursivo(n - 2, llamadas);
}

// Fibonacci iterativo O(n) sin recursión.
unsigned long long fibIterativo(int n) {
  // DONE: Implementar aquí
  // DONE: Algoritmo incorrecto y bucle infinito: '^' en C++ es XOR a nivel de bits (no potencia) y por precedencia 'i < 2^n' se evalúa como '(i < 2) ^ n' (siempre verdadero para n >= 2).
  // Además Fibonacci no es 2^n: para hacerlo en O(n), recorré hasta n acumulando la suma de los dos términos anteriores (manejando n == 0 y n == 1).
  // DONE: Dos bucles anidados sumando 1 calculan n * (n - 1) en O(n^2), no Fibonacci en O(n) (por eso dio 90 y 600).
  // Usá un solo bucle de 2 hasta n manteniendo los dos últimos términos (arrancando en 0 y 1) y actualizándolos con su suma en cada paso (sin olvidar los casos n == 0 y n == 1).
  unsigned long long a = 0, b = 1;
  for(int i = 0; i < n; i++){
    b += a;
    a = b - a;
  }
  
  return a;
}

// Recursión indirecta (mutua):
// A partir de funcionA('Z'), funcionA y funcionB deben llamarse mutuamente
// para imprimir el alfabeto en orden ascendente (A B C ... Z) en el camino de retorno.
void funcionA(char c) {
  // DONE: Implementar aquí
  // DONE: El caso base imprime 'A' pero no corta la ejecución (falta return o usar else / condicionar la llamada recursiva).
  // Al seguir de largo baja por debajo de 'A' en ASCII y entra en recursión infinita (Segmentation fault).
  if(c == 'A'){
    cout << c << " ";
    return;
  }
  
  funcionB(c - 1);
  cout << c << " ";
}

void funcionB(char c) {
  // DONE: Implementar aquí
  // DONE: Mismo problema que en funcionA: el caso base no detiene la ejecución y provoca recursión infinita.
  if(c == 'A'){
    cout << c << " ";
    return;
  }

  funcionA(c - 1);
  cout << c << " ";
}

int main() {
    cout << "=== EJERCICIO 2: HANOI, FIBONACCI Y RECURSION MUTUA ===" << endl << endl;

    // Prueba 1: Hanói n = 3
    cout << "Prueba 1) Torres de Hanoi (n = 3):" << endl;
    int movs3 = 0;
    hanoi('a', 'c', 'b', 3, movs3);
    cout << "   Total movimientos [ESPERADO] 7 (2^3 - 1)" << endl;
    cout << "   Total movimientos [OBTENIDO] " << movs3 << endl << endl;

    // Prueba 2: Hanói n = 5
    // Nota: Si desea ver solo el conteo final y no los 31 pasos impresos en consola,
    // puede comentar temporalmente el cout dentro de la función hanoi.
    cout << "Prueba 2) Torres de Hanoi (n = 5):" << endl;
    int movs5 = 0;
    hanoi('a', 'c', 'b', 5, movs5);
    cout << "   Total movimientos [ESPERADO] 31 (2^5 - 1)" << endl;
    cout << "   Total movimientos [OBTENIDO] " << movs5 << endl << endl;

    // Prueba 3: Fibonacci recursivo vs iterativo
    cout << "Prueba 3) Fibonacci (n = 10 y n = 25):" << endl;
    unsigned long long llamadas10 = 0;
    unsigned long long resRec10 = fibRecursivo(10, llamadas10);
    unsigned long long resIt10 = fibIterativo(10);
    cout << "   n = 10 -> [ESPERADO] 55" << endl;
    cout << "             [OBTENIDO] fibRecursivo = " << resRec10
         << " (llamadas: " << llamadas10 << ")" << endl;
    cout << "             [OBTENIDO] fibIterativo = " << resIt10 << endl;

    unsigned long long llamadas25 = 0;
    unsigned long long resRec25 = fibRecursivo(25, llamadas25);
    unsigned long long resIt25 = fibIterativo(25);
    cout << "   n = 25 -> [ESPERADO] 75025" << endl;
    cout << "             [OBTENIDO] fibRecursivo = " << resRec25
         << " (llamadas: " << llamadas25 << ")" << endl;
    cout << "             [OBTENIDO] fibIterativo = " << resIt25 << endl << endl;

    // Prueba 4: Recursión mutua
    cout << "Prueba 4) Recursion mutua funcionA('Z'):" << endl;
    cout << "   [ESPERADO] A B C D E F G H I J K L M N O P Q R S T U V W X Y Z" << endl;
    cout << "   [OBTENIDO] ";
    funcionA('Z');
    cout << endl;

    return 0;
}
