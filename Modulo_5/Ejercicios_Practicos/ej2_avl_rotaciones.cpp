#include <iostream>
#include <algorithm>

using namespace std;

struct NodoAVL {
    int dato;
    int altura;
    NodoAVL* izq;
    NodoAVL* der;
    NodoAVL(int d) : dato(d), altura(1), izq(nullptr), der(nullptr) {}
};

class AVL {
private:
    NodoAVL* raiz = nullptr;

    void destruirRec(NodoAVL* p) {
        if (p == nullptr) return;
        destruirRec(p->izq);
        destruirRec(p->der);
        delete p;
    }

    void preordenRec(NodoAVL* p) const {
        if (p == nullptr) return;
        cout << p->dato << " ";
        preordenRec(p->izq);
        preordenRec(p->der);
    }

    int getAltura(NodoAVL* n) {
        // TODO: Implementar aquí (retorna 0 si n == nullptr, si no n->altura)
        return 0;
    }

    void actualizarAltura(NodoAVL* n) {
        // TODO: Implementar aquí (n->altura = 1 + max(getAltura(n->izq), getAltura(n->der));)
    }

    int getFB(NodoAVL* n) {
        // TODO: Implementar aquí (convencion de catedra: getAltura(n->der) - getAltura(n->izq))
        return 0;
    }

    NodoAVL* rotarDerecha(NodoAVL* p) {
        // TODO: Implementar aquí (Caso LL: actualiza alturas de p y nueva raiz h)
        return nullptr;
    }

    NodoAVL* rotarIzquierda(NodoAVL* p) {
        // TODO: Implementar aquí (Caso RR: actualiza alturas de p y nueva raiz h)
        return nullptr;
    }

    NodoAVL* rotarIzqDer(NodoAVL* p) {
        // TODO: Implementar aquí (Caso LR: rotarIzquierda en p->izq, luego rotarDerecha en p)
        return nullptr;
    }

    NodoAVL* rotarDerIzq(NodoAVL* p) {
        // TODO: Implementar aquí (Caso RL: rotarDerecha en p->der, luego rotarIzquierda en p)
        return nullptr;
    }

    NodoAVL* insertarRec(NodoAVL* p, int x) {
        // TODO: Implementar aquí (inserta como ABB, actualiza altura, calcula fb = getFB(p) y rota si fb == -2 o fb == +2)
        return nullptr;
    }

public:
    AVL() = default;
    ~AVL() { destruirRec(raiz); }

    void insertar(int x) {
        // TODO: Implementar aquí
    }

    void imprimirPreorden() const {
        if (raiz == nullptr) {
            cout << "(vacio)";
            return;
        }
        preordenRec(raiz);
    }

    int getRaiz() const {
        return (raiz == nullptr) ? -1 : raiz->dato;
    }

    int getAlturaArbol() {
        return getAltura(raiz);
    }
};

int main() {
    cout << "=== EJERCICIO 2: ARBOL AVL Y ROTACIONES ===" << endl;

    // Caso 1 (LL): 50, 25, 10
    AVL avl1;
    avl1.insertar(50);
    avl1.insertar(25);
    avl1.insertar(10);
    cout << "\n--- Caso 1: Rotacion Simple a Derecha (LL) [50, 25, 10] ---" << endl;
    cout << "Raiz     -> [ESPERADO] 25       | [OBTENIDO] " << avl1.getRaiz() << endl;
    cout << "Preorden -> [ESPERADO] 25 10 50 | [OBTENIDO] ";
    avl1.imprimirPreorden();
    cout << endl;

    // Caso 2 (RR): 50, 60, 70
    AVL avl2;
    avl2.insertar(50);
    avl2.insertar(60);
    avl2.insertar(70);
    cout << "\n--- Caso 2: Rotacion Simple a Izquierda (RR) [50, 60, 70] ---" << endl;
    cout << "Raiz     -> [ESPERADO] 60       | [OBTENIDO] " << avl2.getRaiz() << endl;
    cout << "Preorden -> [ESPERADO] 60 50 70 | [OBTENIDO] ";
    avl2.imprimirPreorden();
    cout << endl;

    // Caso 3 (LR): 50, 25, 40
    AVL avl3;
    avl3.insertar(50);
    avl3.insertar(25);
    avl3.insertar(40);
    cout << "\n--- Caso 3: Rotacion Doble Izq-Der (LR) [50, 25, 40] ---" << endl;
    cout << "Raiz     -> [ESPERADO] 40       | [OBTENIDO] " << avl3.getRaiz() << endl;
    cout << "Preorden -> [ESPERADO] 40 25 50 | [OBTENIDO] ";
    avl3.imprimirPreorden();
    cout << endl;

    // Caso 4 (RL): 50, 60, 55
    AVL avl4;
    avl4.insertar(50);
    avl4.insertar(60);
    avl4.insertar(55);
    cout << "\n--- Caso 4: Rotacion Doble Der-Izq (RL) [50, 60, 55] ---" << endl;
    cout << "Raiz     -> [ESPERADO] 55       | [OBTENIDO] " << avl4.getRaiz() << endl;
    cout << "Preorden -> [ESPERADO] 55 50 60 | [OBTENIDO] ";
    avl4.imprimirPreorden();
    cout << endl;

    // Caso 5: Secuencia creciente degenerada 10..70
    AVL avl5;
    int seq[] = {10, 20, 30, 40, 50, 60, 70};
    for (int i = 0; i < 7; ++i) {
        avl5.insertar(seq[i]);
    }
    cout << "\n--- Caso 5: Secuencia creciente degenerada [10, 20, 30, 40, 50, 60, 70] ---" << endl;
    cout << "Altura   -> [ESPERADO] 3 (NO 7)          | [OBTENIDO] " << avl5.getAlturaArbol() << endl;
    cout << "Raiz     -> [ESPERADO] 40                | [OBTENIDO] " << avl5.getRaiz() << endl;
    cout << "Preorden -> [ESPERADO] 40 20 10 30 60 50 70 | [OBTENIDO] ";
    avl5.imprimirPreorden();
    cout << endl;

    return 0;
}
