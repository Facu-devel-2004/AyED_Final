#include <iostream>

using namespace std;

// Recibe el arreglo y el último índice válido n.
// Debe imprimir los elementos en el camino de ida (antes de la llamada recursiva impreIda(v, n - 1)),
// mostrando el vector en orden inverso (desde n hasta 0) separados por espacios.
void impreIda(int v[], int n) {
  // DONE: Implementar aquí
  //Caso base
  // DONE: El caso base imprime v[0] pero no detiene la ejecución (falta cortar el flujo o usar else).
  // Al seguir de largo, imprime v[0] dos veces y entra en recursión infinita con n negativo (Segmentation fault).
  if(n == 0){
    cout << v[n];
    return;
  }
  //Caso Recursivo
  cout << v[n] << " ";
  impreIda(v, n - 1);
}

// Recibe el arreglo y el último índice válido n.
// Debe imprimir los elementos en el camino de retorno (después de la llamada recursiva),
// mostrando el vector en orden directo (desde 0 hasta n) separados por espacios.
void impreRetorno(int v[], int n) {
  // DONE: Implementar aquí
  //Caso base
  // DONE: Mismo problema que en impreIda: el caso base no corta la ejecución.
  // Además, revisá el espaciado: si v[0] se imprime sin espacio y los demás con espacio al final, v[0] y v[1] van a quedar pegados.
  if(n == 0){
    cout << v[n];
    return;
  }
  //Caso Recursivo
  // DONE: Estás llamando a impreIda en lugar de hacer la llamada recursiva a esta misma función.
  impreRetorno(v, n - 1);
  cout << " " << v[n];
}

// Recorre una cadena C con aritmética de punteros avanzando con p + 1
// (caso base implícito *p == '\0') e imprime los caracteres al derecho (camino de ida).
void impreCadenaDirecto(char *p) {
  // DONE: Implementar aquí
  //Caso base
  if(*p == '\0'){
    return;
  }
  //Caso Recursivo
  cout << *p;
  impreCadenaDirecto(p + 1);
}

// Recorre una cadena C con aritmética de punteros avanzando con p + 1
// (caso base implícito *p == '\0') e imprime los caracteres al revés (camino de retorno).
void impreCadenaInverso(char *p) {
  // DONE: Implementar aquí
  //Caso base
  if(*p == '\0'){
    return;
  }
  //Caso Recursivo
  // DONE: Estás llamando a impreCadenaDirecto en vez de llamarte recursivamente a vos misma;
  // por eso imprime el resto de la cadena al derecho y solo la primera letra al final.
  impreCadenaInverso(p + 1);
  cout << *p;
}

// Retorna la suma recursiva de los elementos v[0..n].
int suma(int v[], int n) {
  // DONE: Implementar aquí
  //Caso base
  if(n == 0){
    return v[n];
  }
  //Caso Recursivo
  return v[n] + suma(v, n - 1);
  
}

// Retorna el elemento máximo de v[0..n].
// RECORDATORIO: Guardar el retorno de mayor(v, n - 1) en una variable local (int may)
// para evitar llamar dos veces a la recursión y no degradar la complejidad a O(2^n).
int mayor(int v[], int n) {
  // DONE: Implementar aquí
  //Caso base
  if(n == 0){
    return v[n];
  }
  //Caso Recursivo
  // DONE: Acá no hay llamada recursiva: guardás v[n] en `may` y lo comparás consigo mismo,
  // por eso siempre devuelve el último elemento. En `may` deberías guardar el máximo del subarreglo anterior.
  int may = mayor(v, n - 1);
  return (v[n] > may) ? v[n] : may;
}

// Calcula a * b mediante sumas sucesivas recursivas (para b >= 0, caso base b == 0 -> return 0;).
int multi(int a, int b) {
  // DONE: Implementar aquí
  //Caso base
  if(b == 0){
    return 0;
  }
  //Caso Recursivo
  return a + multi(a, b - 1);
}

// Cuenta recursivamente cuántas vocales (mayúsculas o minúsculas: a, e, i, o, u)
// contiene la cadena apuntada por p.
int contarVocales(char *p) {
  // DONE: Implementar aquí
  // Condifion

  // DONE: Faltan las vocales mayúsculas (el enunciado pide mayúsculas y minúsculas).
  // Además conviene evaluar el caso base (*p == '\0') al principio de la función.
  if (((*p == 'a' || *p == 'e' || *p == 'i' || *p == 'o' || *p == 'u') || (*p == 'A' || *p == 'E' || *p == 'I' || *p == 'O' || *p == 'U'))){
    return 1 + contarVocales(p + 1);
  } else if (*p != '\0') {
    return contarVocales(p + 1);
  }

  // DONE: Estás descartando lo que devuelve la llamada recursiva y siempre terminás cayendo en 'return 0;'.
  // Recordá que `cont` es local a cada llamada: necesitás sumar el aporte actual al retorno recursivo y devolver ese resultado.
  return 0;
}

int main() {
    int v[6] = {17, 15, -8, 30, 5, -2};
    int n = 5;
    char nom[] = "Juan Perez";

    cout << "=== EJERCICIO 1: RECURSION LINEAL Y PILA ===" << endl << endl;

    cout << "1) impreIda(v, 5):" << endl;
    cout << "   [ESPERADO] -2 5 30 -8 15 17" << endl;
    cout << "   [OBTENIDO] ";
    impreIda(v, n);
    cout << endl << endl;

    cout << "2) impreRetorno(v, 5):" << endl;
    cout << "   [ESPERADO] 17 15 -8 30 5 -2" << endl;
    cout << "   [OBTENIDO] ";
    impreRetorno(v, n);
    cout << endl << endl;

    cout << "3) impreCadenaDirecto(nom):" << endl;
    cout << "   [ESPERADO] Juan Perez" << endl;
    cout << "   [OBTENIDO] ";
    impreCadenaDirecto(nom);
    cout << endl << endl;

    cout << "4) impreCadenaInverso(nom):" << endl;
    cout << "   [ESPERADO] zereP nauJ" << endl;
    cout << "   [OBTENIDO] ";
    impreCadenaInverso(nom);
    cout << endl << endl;

    cout << "5) suma(v, 5):" << endl;
    cout << "   [ESPERADO] 57" << endl;
    cout << "   [OBTENIDO] " << suma(v, n) << endl << endl;

    cout << "6) mayor(v, 5):" << endl;
    cout << "   [ESPERADO] 30" << endl;
    cout << "   [OBTENIDO] " << mayor(v, n) << endl << endl;

    cout << "7) multi(5, 7):" << endl;
    cout << "   [ESPERADO] 35" << endl;
    cout << "   [OBTENIDO] " << multi(5, 7) << endl << endl;

    cout << "8) multi(5, 0):" << endl;
    cout << "   [ESPERADO] 0" << endl;
    cout << "   [OBTENIDO] " << multi(5, 0) << endl << endl;

    cout << "9) contarVocales(nom):" << endl;
    cout << "   [ESPERADO] 4" << endl;
    cout << "   [OBTENIDO] " << contarVocales(nom) << endl;

    return 0;
}
