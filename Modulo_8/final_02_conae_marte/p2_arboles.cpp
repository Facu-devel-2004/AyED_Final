#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// ============================================================================
// EXAMEN FINAL 02 (CONAE-Marte) - EJERCICIO 2 (25 pts)
// Contexto: Computadora de descenso (BST con criterio estricto de balanceo).
//
// Reglas formales:
// - Implementar el constructor BST(Nodo* r), esBalanceadoRecursivo(Nodo* nodo)
//   y el metodo publico esBalanceado().
// - Un arbol binario es balanceado si para CADA nodo se cumple:
//      |altura(izq) - altura(der)| <= 1
//   y ambos subarboles son balanceados.
// - Un arbol vacio (nullptr) se considera balanceado (true).
// ============================================================================

struct Nodo {
    int dato;
    Nodo* izquierdo;
    Nodo* derecho;
    Nodo(int v) : dato(v), izquierdo(nullptr), derecho(nullptr) {}
};

class BST {
private:
    Nodo* raiz;

    void destruir(Nodo* nodo) {
        if (nodo == nullptr) return;
        destruir(nodo->izquierdo);
        destruir(nodo->derecho);
        delete nodo;
    }

    int esBalanceadoRecursivo(Nodo* nodo);

public:
    BST(Nodo* r);

    ~BST() {
        destruir(raiz);
    }

    bool esBalanceado();
};

BST::BST(Nodo* r) : raiz(nullptr) {
    // IMPLEMENTE AQUI
    (void)r;
}

int BST::esBalanceadoRecursivo(Nodo* nodo) {
    // IMPLEMENTE AQUI
    (void)nodo;
    return -1;
}

bool BST::esBalanceado() {
    // IMPLEMENTE AQUI
    return false;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(38) << nombre << " | "
         << setw(10) << esperado << " | "
         << setw(10) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

bool verificarArbol(const string& nombre, Nodo* raiz, const string& esperado) {
    BST arbol(raiz);
    string obtenido = arbol.esBalanceado() ? "Si" : "No";
    bool ok = (obtenido == esperado);
    imprimirFila(nombre, esperado, obtenido, ok);
    return ok;
}

int main() {
    cout << "===============================================================================\n";
    cout << "  FINAL 02 (CONAE-MARTE) - P2: BST BALANCEADO ESTRICTO |hI - hD| <= 1 (25 PTS)\n";
    cout << "===============================================================================\n";
    cout << left << setw(38) << "[PRUEBA]" << " | "
         << setw(10) << "[ESPERADO]" << " | "
         << setw(10) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(79, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    // 1. Vacio
    if (verificarArbol("1. Arbol vacio (nullptr)", nullptr, "Si")) ++pasadas;

    // 2. Un solo nodo
    if (verificarArbol("2. Un solo nodo (42)", new Nodo(42), "Si")) ++pasadas;

    // 3. Balanceado con hoja extra izquierda: 30(18(9,-), 45)
    {
        Nodo* r = new Nodo(30);
        r->izquierdo = new Nodo(18);
        r->derecho = new Nodo(45);
        r->izquierdo->izquierdo = new Nodo(9);
        if (verificarArbol("3. Balanceado 30(18(9,-),45)", r, "Si")) ++pasadas;
    }

    // 4. Cadena izquierda de 4 nodos: 40 -> 30 -> 20 -> 10
    {
        Nodo* r = new Nodo(40);
        r->izquierdo = new Nodo(30);
        r->izquierdo->izquierdo = new Nodo(20);
        r->izquierdo->izquierdo->izquierdo = new Nodo(10);
        if (verificarArbol("4. Cadena izquierda 4 nodos", r, "No")) ++pasadas;
    }

    // 5. Casi completo de 6 nodos: 50(25(12,35), 75(62,-))
    {
        Nodo* r = new Nodo(50);
        r->izquierdo = new Nodo(25);
        r->izquierdo->izquierdo = new Nodo(12);
        r->izquierdo->derecho = new Nodo(35);
        r->derecho = new Nodo(75);
        r->derecho->izquierdo = new Nodo(62);
        if (verificarArbol("5. Casi completo 6 nodos", r, "Si")) ++pasadas;
    }

    // 6. Zig-zag: 10 -> 5 -> 8
    {
        Nodo* r = new Nodo(10);
        r->izquierdo = new Nodo(5);
        r->izquierdo->derecho = new Nodo(8);
        if (verificarArbol("6. Zig-zag 10 -> 5 -> 8", r, "No")) ++pasadas;
    }

    // 7. TRAMPA: raiz equilibrada (hI=3, hD=3) pero subarbol derecho desbalanceado
    {
        Nodo* r = new Nodo(50);
        r->izquierdo = new Nodo(25);
        r->izquierdo->izquierdo = new Nodo(12);
        r->izquierdo->izquierdo->izquierdo = new Nodo(6);
        r->izquierdo->derecho = new Nodo(38);
        r->derecho = new Nodo(75);
        r->derecho->derecho = new Nodo(88);
        r->derecho->derecho->derecho = new Nodo(96);
        if (verificarArbol("7. TRAMPA raiz ok, der desbalanceado", r, "No")) ++pasadas;
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(79, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "===============================================================================\n";

    return 0;
}
