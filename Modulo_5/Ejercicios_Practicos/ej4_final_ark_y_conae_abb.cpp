#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>

using namespace std;

struct Node {
    int v;
    Node* left;
    Node* right;
    Node(int x) : v(x), left(nullptr), right(nullptr) {}
};

// ============================================================================
// PARTE A: Ejercicio Final ARK-Systems (tolerancia |h_izq - h_der| <= 2)
// ============================================================================
class ABB_ARK {
public:
    ABB_ARK() : root(nullptr) {}

    ~ABB_ARK() {
        destruir(root);
    }

    void insertar(int x) {
        root = insertarRec(root, x);
    }

    bool esBalanceado() {
        // TODO: Implementar aquí (invoca a check(root))
        return false;
    }

private:
    Node* root;

    void destruir(Node* t) {
        if (t == nullptr) return;
        destruir(t->left);
        destruir(t->right);
        delete t;
    }

    Node* insertarRec(Node* t, int x) {
        if (t == nullptr) return new Node(x);
        if (x < t->v) {
            t->left = insertarRec(t->left, x);
        } else if (x > t->v) {
            t->right = insertarRec(t->right, x);
        }
        return t;
    }

    int altura(Node* t) {
        // TODO: Implementar aquí (recursivo)
        return 0;
    }

    bool check(Node* t) {
        // TODO: Implementar aquí (recursivo verificando TODOS los nodos con corte temprano <= 2)
        return false;
    }
};

// ============================================================================
// PARTE B: Ejercicio Final CONAE-Marte (tolerancia estricta AVL <= 1 en O(n))
// ============================================================================
class BST_CONAE {
public:
    explicit BST_CONAE(Node* r) : raiz(r) {}

    ~BST_CONAE() {
        destruir(raiz);
    }

    bool esBalanceado() {
        // TODO: Implementar aquí (retorna alturaBalanceada(raiz) != -1)
        return false;
    }

private:
    Node* raiz;

    void destruir(Node* t) {
        if (t == nullptr) return;
        destruir(t->left);
        destruir(t->right);
        delete t;
    }

    int alturaBalanceada(Node* t) {
        // TODO: Implementar aquí
        // Retorna la altura si el subarbol esta balanceado con diferencia <= 1,
        // o -1 apenas detecta desbalance en cualquier nodo.
        return -1;
    }
};

// ============================================================================
// PARTE C: Consultas sobre ABB (contarCriticos y Ancestro Comun Mas Bajo)
// ============================================================================
class RegistroSensoresABB {
public:
    RegistroSensoresABB() : raiz(nullptr) {}

    ~RegistroSensoresABB() {
        destruir(raiz);
    }

    void insertar(int temp) {
        raiz = insertarRec(raiz, temp);
    }

    int contarCriticos(int umbral) {
        // TODO: Implementar aquí
        return 0;
    }

    int ancestroComun(int v1, int v2) {
        // TODO: Implementar aquí (devuelve el valor del LCA, o -1 si el arbol esta vacio)
        return -1;
    }

private:
    Node* raiz;

    void destruir(Node* p) {
        if (p == nullptr) return;
        destruir(p->left);
        destruir(p->right);
        delete p;
    }

    Node* insertarRec(Node* p, int temp) {
        if (p == nullptr) return new Node(temp);
        if (temp < p->v) {
            p->left = insertarRec(p->left, temp);
        } else if (temp > p->v) {
            p->right = insertarRec(p->right, temp);
        }
        return p;
    }

    int contarCriticosRec(Node* p, int umbral) {
        // TODO: Implementar aquí
        // Cuenta temperaturas >= umbral aprovechando poda ABB
        // (si p->v < umbral, no baja al subarbol izquierdo).
        return 0;
    }

    Node* lcaRec(Node* p, int v1, int v2) {
        // TODO: Implementar aquí (Ancestro Comun Mas Bajo en ABB)
        return nullptr;
    }
};

string strSI_NO(bool b) {
    return b ? "SI" : "NO";
}

string strSi_No(bool b) {
    return b ? "Si" : "No";
}

void probarARK(const string& nombre, const vector<int>& vals, const string& esperado) {
    ABB_ARK abb;
    for (size_t i = 0; i < vals.size(); ++i) {
        abb.insertar(vals[i]);
    }
    cout << nombre << " -> [ESPERADO] " << esperado
         << " | [OBTENIDO] " << strSI_NO(abb.esBalanceado()) << endl;
}

int main() {
    cout << "=== EJERCICIO 4: FINALES ARK-SYSTEMS, CONAE-MARTE Y CONSULTAS ABB ===" << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte A: ARK-Systems (diferencia de alturas <= 2)
    // ------------------------------------------------------------------------
    cout << "\n--- PARTE A: Final ARK-Systems (|h_izq - h_der| <= 2) ---" << endl;
    probarARK("Test 1 {10, 5, 15, 12}                       ", {10, 5, 15, 12}, "SI");
    probarARK("Test 2 {10, 9, 8, 7, 6}                      ", {10, 9, 8, 7, 6}, "NO");
    probarARK("Test 3 {50, 30, 70, 20, 40, 60, 80, 65, 75}  ", {50, 30, 70, 20, 40, 60, 80, 65, 75}, "SI");
    probarARK("Test 4 {20, 10, 5, 3, 2, 1}                  ", {20, 10, 5, 3, 2, 1}, "NO");
    probarARK("Test 5 Trampa {50,30,20,10,5,70,80,90,95}    ", {50, 30, 20, 10, 5, 70, 80, 90, 95}, "NO");

    // ------------------------------------------------------------------------
    // Pruebas Parte B: CONAE-Marte (AVL <= 1 en O(n))
    // ------------------------------------------------------------------------
    cout << "\n--- PARTE B: Final CONAE-Marte (tolerancia AVL <= 1 en O(n)) ---" << endl;

    // 1. Vacio (nullptr)
    BST_CONAE c1(nullptr);
    cout << "Test 1 Vacio (nullptr)                -> [ESPERADO] Si | [OBTENIDO] "
         << strSi_No(c1.esBalanceado()) << endl;

    // 2. Solo raiz (1)
    BST_CONAE c2(new Node(1));
    cout << "Test 2 Solo raiz (1)                  -> [ESPERADO] Si | [OBTENIDO] "
         << strSi_No(c2.esBalanceado()) << endl;

    // 3. 10(5(3,-), 15)
    Node* r3 = new Node(10);
    r3->left = new Node(5);
    r3->right = new Node(15);
    r3->left->left = new Node(3);
    BST_CONAE c3(r3);
    cout << "Test 3 10(5(3,-), 15)                 -> [ESPERADO] Si | [OBTENIDO] "
         << strSi_No(c3.esBalanceado()) << endl;

    // 4. Cadena 10 -> 5 -> 3 -> 1
    Node* r4 = new Node(10);
    r4->left = new Node(5);
    r4->left->left = new Node(3);
    r4->left->left->left = new Node(1);
    BST_CONAE c4(r4);
    cout << "Test 4 Cadena 10 -> 5 -> 3 -> 1       -> [ESPERADO] No | [OBTENIDO] "
         << strSi_No(c4.esBalanceado()) << endl;

    // 5. 20(10(-,15), 30(25,35))
    Node* r5 = new Node(20);
    r5->left = new Node(10);
    r5->left->right = new Node(15);
    r5->right = new Node(30);
    r5->right->left = new Node(25);
    r5->right->right = new Node(35);
    BST_CONAE c5(r5);
    cout << "Test 5 20(10(-,15), 30(25,35))        -> [ESPERADO] Si | [OBTENIDO] "
         << strSi_No(c5.esBalanceado()) << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte C: RegistroSensoresABB
    // ------------------------------------------------------------------------
    cout << "\n--- PARTE C: Consultas RegistroSensoresABB ---" << endl;
    RegistroSensoresABB reg;
    int temps[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; ++i) {
        reg.insertar(temps[i]);
    }

    cout << "contarCriticos(55)     -> [ESPERADO] 3  | [OBTENIDO] " << reg.contarCriticos(55) << endl;
    cout << "contarCriticos(90)     -> [ESPERADO] 0  | [OBTENIDO] " << reg.contarCriticos(90) << endl;
    cout << "ancestroComun(20, 40)  -> [ESPERADO] 30 | [OBTENIDO] " << reg.ancestroComun(20, 40) << endl;
    cout << "ancestroComun(20, 80)  -> [ESPERADO] 50 | [OBTENIDO] " << reg.ancestroComun(20, 80) << endl;

    return 0;
}
