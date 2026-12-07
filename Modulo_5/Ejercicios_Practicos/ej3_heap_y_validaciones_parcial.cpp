#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <string>

using namespace std;

#define MAX 100

// ============================================================================
// PARTE A: Cola de Prioridad (Max-Heap en arreglo)
// ============================================================================
template <class T>
class ColaPrioridad {
private:
    T A[MAX];
    int n;

public:
    ColaPrioridad() : n(0) {}

    bool vacia() const { return n == 0; }
    int tamano() const { return n; }

    T maximo() const {
        if (vacia()) {
            throw runtime_error("Cola de prioridad vacia");
        }
        return A[0];
    }

    void insertar(T x) {
        // TODO: Implementar aquí
        // Coloca x al final y lo "flota" (sift-up) hacia la raiz
        // intercambiandolo con su padre (i - 1) / 2 mientras sea mayor.
    }

    void extraerMax() {
        // TODO: Implementar aquí
        // Reemplaza A[0] con A[--n] y lo "hunde" (sift-down)
        // intercambiandolo con el mayor de sus hijos (2*i + 1 y 2*i + 2).
    }
};

// ============================================================================
// PARTE B: ArbolBinario::esMaxHeap() (Modelo Parcial 2 FCEFyN)
// ============================================================================
struct NodoBin {
    int valor;
    NodoBin* izquierda;
    NodoBin* derecha;
    NodoBin(int v) : valor(v), izquierda(nullptr), derecha(nullptr) {}
};

class ArbolBinario {
private:
    NodoBin* raiz;

    void destruir(NodoBin* p) {
        if (p == nullptr) return;
        destruir(p->izquierda);
        destruir(p->derecha);
        delete p;
    }

    bool esMaxHeapRec(NodoBin* p) {
        // TODO: Implementar aquí
        // Verifica propiedad de orden del monticulo: todo nodo >= sus hijos existentes;
        // arbol vacio retorna true.
        return false;
    }

public:
    ArbolBinario() : raiz(nullptr) {}
    ~ArbolBinario() { destruir(raiz); }

    void setRaiz(NodoBin* r) {
        destruir(raiz);
        raiz = r;
    }

    bool esMaxHeap() {
        // TODO: Implementar aquí
        return false;
    }
};

// ============================================================================
// PARTE C: ABBValidador::validarABB() (Modelo Parcial 2 FCEFyN)
// ============================================================================
struct NodoV {
    int dato;
    NodoV* izq;
    NodoV* der;
    explicit NodoV(int x) : dato(x), izq(nullptr), der(nullptr) {}
};

class ABBValidador {
private:
    void destruir(NodoV* p) {
        if (p == nullptr) return;
        destruir(p->izq);
        destruir(p->der);
        delete p;
    }

    bool validarABBRec(const NodoV* p, const int* minVal, const int* maxVal) const {
        // TODO: Implementar aquí
        return false;
    }

public:
    NodoV* raiz = nullptr;

    ~ABBValidador() { destruir(raiz); }

    bool validarABB() const {
        // TODO: Implementar aquí
        return false;
    }
};

string strBool(bool b) {
    return b ? "true" : "false";
}

int main() {
    cout << "=== EJERCICIO 3: HEAP Y VALIDACIONES DE PARCIAL ===" << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte A: ColaPrioridad
    // ------------------------------------------------------------------------
    cout << "\n--- PARTE A: ColaPrioridad<int> (Max-Heap) ---" << endl;
    ColaPrioridad<int> cp;
    int valores[] = {15, 40, 10, 88, 60, 85};
    for (int i = 0; i < 6; ++i) {
        cp.insertar(valores[i]);
    }

    cout << "Extraccion -> [ESPERADO] 88 85 60 40 15 10 | [OBTENIDO] ";
    if (cp.vacia()) {
        cout << "(vacio)";
    } else {
        int limite = cp.tamano();
        for (int i = 0; i < limite && !cp.vacia(); ++i) {
            if (i > 0) cout << " ";
            cout << cp.maximo();
            cp.extraerMax();
        }
    }
    cout << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte B: ArbolBinario::esMaxHeap()
    // ------------------------------------------------------------------------
    cout << "\n--- PARTE B: ArbolBinario::esMaxHeap() ---" << endl;
    ArbolBinario ab;

    // Escenario 1: vacio
    ab.setRaiz(nullptr);
    cout << "Escenario 1 (vacio)             -> [ESPERADO] true  | [OBTENIDO] "
         << strBool(ab.esMaxHeap()) << endl;

    // Escenario 2: 100(50(20,-), 40)
    NodoBin* r2 = new NodoBin(100);
    r2->izquierda = new NodoBin(50);
    r2->derecha = new NodoBin(40);
    r2->izquierda->izquierda = new NodoBin(20);
    ab.setRaiz(r2);
    cout << "Escenario 2 100(50(20,-), 40)   -> [ESPERADO] true  | [OBTENIDO] "
         << strBool(ab.esMaxHeap()) << endl;

    // Escenario 3: 100(50(60,-), 40) -> falla 50 < 60
    NodoBin* r3 = new NodoBin(100);
    r3->izquierda = new NodoBin(50);
    r3->derecha = new NodoBin(40);
    r3->izquierda->izquierda = new NodoBin(60);
    ab.setRaiz(r3);
    cout << "Escenario 3 100(50(60,-), 40)   -> [ESPERADO] false | [OBTENIDO] "
         << strBool(ab.esMaxHeap()) << endl;

    // Escenario 4: 100(-, 40)
    NodoBin* r4 = new NodoBin(100);
    r4->derecha = new NodoBin(40);
    ab.setRaiz(r4);
    cout << "Escenario 4 100(-, 40)          -> [ESPERADO] true  | [OBTENIDO] "
         << strBool(ab.esMaxHeap()) << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte C: ABBValidador::validarABB()
    // ------------------------------------------------------------------------
    cout << "\n--- PARTE C: ABBValidador::validarABB() ---" << endl;

    // Arbol valido: 10(5(2, 7), 15(12, 20))
    ABBValidador val1;
    val1.raiz = new NodoV(10);
    val1.raiz->izq = new NodoV(5);
    val1.raiz->der = new NodoV(15);
    val1.raiz->izq->izq = new NodoV(2);
    val1.raiz->izq->der = new NodoV(7);
    val1.raiz->der->izq = new NodoV(12);
    val1.raiz->der->der = new NodoV(20);
    cout << "Arbol valido 10(5(2,7),15(12,20)) -> [ESPERADO] true  | [OBTENIDO] "
         << strBool(val1.validarABB()) << endl;

    // Arbol TRAMPA: raiz 10, izq 5, 5->der = 12 (12 > 10 en subarbol izq!), der 15
    ABBValidador val2;
    val2.raiz = new NodoV(10);
    val2.raiz->izq = new NodoV(5);
    val2.raiz->izq->der = new NodoV(12);
    val2.raiz->der = new NodoV(15);
    cout << "Arbol TRAMPA (5->der = 12 > 10)   -> [ESPERADO] false | [OBTENIDO] "
         << strBool(val2.validarABB()) << endl;

    return 0;
}
