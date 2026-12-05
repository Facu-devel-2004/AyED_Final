#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <string>

using namespace std;

// ============================================================================
// EJERCICIO 1 - EXAMEN FINAL LIBRE (ARK-Systems)
// Integracion de queue<int>, stack<int> y lista enlazada simple manual
// ============================================================================

struct Node {
    int v;
    Node* next;
    Node(int x) : v(x), next(nullptr) {}
};

class Robot {
public:
    Robot(queue<int> entrada, int u) : colaEntrada(entrada), umbral(u) {}
    int procesarFlujo(); // TODO: Implementar aquí (NO modificar la firma)
    queue<int> getColaEntrada() const { return colaEntrada; } // Para testear que no fue modificada
private:
    queue<int> colaEntrada;
    stack<int> pilaUrgentes;
    int umbral;
};

/*
 * Consigna de referencia para procesarFlujo():
 * 1. Recorrer una copia local de 'colaEntrada' sin modificar el atributo 'colaEntrada'.
 * 2. Clasificar cada elemento 'x' segun 'umbral':
 *    - Si x >= umbral: apilarlo en 'pilaUrgentes' (urgentes, saldran en orden LIFO).
 *    - Si x < umbral: conservarlo en orden de llegada FIFO (normales).
 * 3. Construir manualmente una lista enlazada simple con 'new Node':
 *    - Primero todos los elementos desapilados de 'pilaUrgentes' (LIFO).
 *    - Luego los elementos normales manteniendo su orden original (FIFO).
 * 4. Recorrer la lista calculando la suma ponderada por posicion 1-indexada:
 *       acum += pos * actual->v   (donde pos comienza en 1; retorna 0 si la lista queda vacia).
 * 5. Liberar toda la memoria dinamica de la lista con 'delete' antes de retornar el resultado.
 */
int Robot::procesarFlujo() {
    // TODO: Implementar aquí
    return 0;
}

string colaAString(queue<int> q) {
    ostringstream stm;
    stm << "[";
    while (!q.empty()) {
        stm << q.front();
        q.pop();
        if (!q.empty()) {
            stm << ", ";
        }
    }
    stm << "]";
    return stm.str();
}

queue<int> crearCola(const int arr[], int n) {
    queue<int> q;
    for (int i = 0; i < n; i++) {
        q.push(arr[i]);
    }
    return q;
}

int main() {
    cout << "=== EJERCICIO 4: FINAL ARK-SYSTEMS (procesarFlujo) ===" << endl << endl;

    // Caso 1: Flujo mixto -> urgentes LIFO (10, 5, 8) + normales FIFO (2, 3)
    // Lista esperada: 10 -> 5 -> 8 -> 2 -> 3
    // Suma ponderada: 1*10 + 2*5 + 3*8 + 4*2 + 5*3 = 67
    int datos1[] = {2, 8, 5, 10, 3};
    queue<int> entrada1 = crearCola(datos1, 5);
    Robot r1(entrada1, 5);
    int res1 = r1.procesarFlujo();

    cout << "1) Caso mixto [2, 8, 5, 10, 3] (umbral = 5):" << endl;
    cout << "   [ESPERADO] resultado = 67 | colaEntrada intacta = [2, 8, 5, 10, 3]" << endl;
    cout << "   [OBTENIDO] resultado = " << res1
         << " | colaEntrada intacta = " << colaAString(r1.getColaEntrada()) << endl << endl;

    // Caso 2: Todos urgentes -> urgentes LIFO (30, 20, 10)
    // Lista esperada: 30 -> 20 -> 10
    // Suma ponderada: 1*30 + 2*20 + 3*10 = 100
    int datos2[] = {10, 20, 30};
    queue<int> entrada2 = crearCola(datos2, 3);
    Robot r2(entrada2, 10);
    int res2 = r2.procesarFlujo();

    cout << "2) Caso todos urgentes [10, 20, 30] (umbral = 10):" << endl;
    cout << "   [ESPERADO] resultado = 100 | colaEntrada intacta = [10, 20, 30]" << endl;
    cout << "   [OBTENIDO] resultado = " << res2
         << " | colaEntrada intacta = " << colaAString(r2.getColaEntrada()) << endl << endl;

    // Caso 3: Todos normales -> normales FIFO (1, 2, 3)
    // Lista esperada: 1 -> 2 -> 3
    // Suma ponderada: 1*1 + 2*2 + 3*3 = 14
    int datos3[] = {1, 2, 3};
    queue<int> entrada3 = crearCola(datos3, 3);
    Robot r3(entrada3, 10);
    int res3 = r3.procesarFlujo();

    cout << "3) Caso todos normales [1, 2, 3] (umbral = 10):" << endl;
    cout << "   [ESPERADO] resultado = 14 | colaEntrada intacta = [1, 2, 3]" << endl;
    cout << "   [OBTENIDO] resultado = " << res3
         << " | colaEntrada intacta = " << colaAString(r3.getColaEntrada()) << endl << endl;

    // Caso 4: Cola vacia -> lista vacia
    queue<int> entrada4;
    Robot r4(entrada4, 5);
    int res4 = r4.procesarFlujo();

    cout << "4) Caso cola vacia [] (umbral = 5):" << endl;
    cout << "   [ESPERADO] resultado = 0 | colaEntrada intacta = []" << endl;
    cout << "   [OBTENIDO] resultado = " << res4
         << " | colaEntrada intacta = " << colaAString(r4.getColaEntrada()) << endl;

    return 0;
}
