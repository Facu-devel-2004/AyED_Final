#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 05 (Integrador Total) - EJERCICIO 2 (25 pts)
// Contexto: Indice auto-balanceado de baja latencia (AVL).
//
// Reglas formales:
// - Implementar insertar(int x) junto con sus helpers privados getAltura,
//   getFB, rotarDerecha, rotarIzquierda e insertarRec manejando los 4 casos
//   de desbalance (LL, RR, LR, RL) sin insertar claves duplicadas.
// - Actualizar correctamente el campo altura en los nodos tras rotar e insertar.
// ============================================================================

struct NodoAVL {
    int dato;
    int altura;
    NodoAVL* izq;
    NodoAVL* der;
    NodoAVL(int d) : dato(d), altura(1), izq(nullptr), der(nullptr) {}
};

class AVL {
private:
    NodoAVL* raiz;

    void destruirRec(NodoAVL* p) {
        if (p == nullptr) return;
        destruirRec(p->izq);
        destruirRec(p->der);
        delete p;
    }

    void inordenRec(const NodoAVL* p, vector<int>& out) const {
        if (p == nullptr) return;
        inordenRec(p->izq, out);
        out.push_back(p->dato);
        inordenRec(p->der, out);
    }

    void preordenRec(const NodoAVL* p, vector<int>& out) const {
        if (p == nullptr) return;
        out.push_back(p->dato);
        preordenRec(p->izq, out);
        preordenRec(p->der, out);
    }

    int getAltura(NodoAVL* n) const;
    int getFB(NodoAVL* n) const;
    NodoAVL* rotarDerecha(NodoAVL* p);
    NodoAVL* rotarIzquierda(NodoAVL* p);
    NodoAVL* insertarRec(NodoAVL* p, int x);

public:
    AVL() : raiz(nullptr) {}

    ~AVL() {
        destruirRec(raiz);
    }

    void insertar(int x);

    vector<int> inorden() const {
        vector<int> out;
        inordenRec(raiz, out);
        return out;
    }

    vector<int> preorden() const {
        vector<int> out;
        preordenRec(raiz, out);
        return out;
    }

    int alturaTotal() const {
        return getAltura(raiz);
    }
};

int AVL::getAltura(NodoAVL* n) const {
    // IMPLEMENTE AQUI
    (void)n;
    return 0;
}

int AVL::getFB(NodoAVL* n) const {
    // IMPLEMENTE AQUI
    (void)n;
    return 0;
}

NodoAVL* AVL::rotarDerecha(NodoAVL* p) {
    // IMPLEMENTE AQUI
    (void)p;
    return nullptr;
}

NodoAVL* AVL::rotarIzquierda(NodoAVL* p) {
    // IMPLEMENTE AQUI
    (void)p;
    return nullptr;
}

NodoAVL* AVL::insertarRec(NodoAVL* p, int x) {
    // IMPLEMENTE AQUI
    (void)p;
    (void)x;
    return nullptr;
}

void AVL::insertar(int x) {
    // IMPLEMENTE AQUI
    (void)x;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
string vecAStr(const vector<int>& v) {
    ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) oss << ",";
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(34) << nombre << " | "
         << setw(26) << esperado << " | "
         << setw(26) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

int main() {
    cout << "=====================================================================================================\n";
    cout << "  FINAL 05 (INTEGRADOR TOTAL) - P2: ARBOL AVL COMPLETO (4 ROTACIONES) (25 PTS)\n";
    cout << "=====================================================================================================\n";
    cout << left << setw(34) << "[PRUEBA]" << " | "
         << setw(26) << "[ESPERADO]" << " | "
         << setw(26) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(101, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    // 1. Caso LL (50, 25, 10)
    {
        AVL avl;
        avl.insertar(50);
        avl.insertar(25);
        avl.insertar(10);
        vector<int> pre = avl.preorden();
        vector<int> esp = {25, 10, 50};
        bool ok = (pre == esp && avl.alturaTotal() == 2);
        if (ok) ++pasadas;
        imprimirFila("1. Caso LL (50,25,10)", "[25,10,50] h=2",
                     vecAStr(pre) + " h=" + to_string(avl.alturaTotal()), ok);
    }

    // 2. Caso RR (50, 60, 70)
    {
        AVL avl;
        avl.insertar(50);
        avl.insertar(60);
        avl.insertar(70);
        vector<int> pre = avl.preorden();
        vector<int> esp = {60, 50, 70};
        bool ok = (pre == esp && avl.alturaTotal() == 2);
        if (ok) ++pasadas;
        imprimirFila("2. Caso RR (50,60,70)", "[60,50,70] h=2",
                     vecAStr(pre) + " h=" + to_string(avl.alturaTotal()), ok);
    }

    // 3. Caso LR (50, 25, 40)
    {
        AVL avl;
        avl.insertar(50);
        avl.insertar(25);
        avl.insertar(40);
        vector<int> pre = avl.preorden();
        vector<int> esp = {40, 25, 50};
        bool ok = (pre == esp && avl.alturaTotal() == 2);
        if (ok) ++pasadas;
        imprimirFila("3. Caso LR (50,25,40)", "[40,25,50] h=2",
                     vecAStr(pre) + " h=" + to_string(avl.alturaTotal()), ok);
    }

    // 4. Caso RL (50, 60, 55)
    {
        AVL avl;
        avl.insertar(50);
        avl.insertar(60);
        avl.insertar(55);
        vector<int> pre = avl.preorden();
        vector<int> esp = {55, 50, 60};
        bool ok = (pre == esp && avl.alturaTotal() == 2);
        if (ok) ++pasadas;
        imprimirFila("4. Caso RL (50,60,55)", "[55,50,60] h=2",
                     vecAStr(pre) + " h=" + to_string(avl.alturaTotal()), ok);
    }

    // 5. Duplicados ignorados
    {
        AVL avl;
        int vals[] = {30, 20, 40, 20, 30, 40};
        for (int i = 0; i < 6; ++i) avl.insertar(vals[i]);
        vector<int> in = avl.inorden();
        vector<int> esp = {20, 30, 40};
        bool ok = (in == esp && avl.alturaTotal() == 2);
        if (ok) ++pasadas;
        imprimirFila("5. Duplicados ignorados", "[20,30,40] h=2",
                     vecAStr(in) + " h=" + to_string(avl.alturaTotal()), ok);
    }

    // 6. Secuencia creciente 1..15 (altura == 4, inorden ordenado, preorden exacto)
    {
        AVL avl;
        vector<int> espIn;
        for (int i = 1; i <= 15; ++i) {
            avl.insertar(i);
            espIn.push_back(i);
        }
        vector<int> espPre = {8, 4, 2, 1, 3, 6, 5, 7, 12, 10, 9, 11, 14, 13, 15};
        bool ok = (avl.alturaTotal() == 4 && avl.inorden() == espIn && avl.preorden() == espPre);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "h=" << avl.alturaTotal() << " n=" << avl.inorden().size();
        imprimirFila("6. Creciente 1..15 (h==4)", "h=4 n=15", obs.str(), ok);
    }

    // 7. Secuencia mixta con multiples rotaciones
    {
        AVL avl;
        int vals[] = {100, 90, 80, 70, 60, 85, 75, 95, 65};
        for (int i = 0; i < 9; ++i) avl.insertar(vals[i]);
        vector<int> espIn = {60, 65, 70, 75, 80, 85, 90, 95, 100};
        vector<int> espPre = {80, 70, 60, 65, 75, 90, 85, 100, 95};
        vector<int> pre = avl.preorden();
        bool ok = (avl.alturaTotal() == 4 && avl.inorden() == espIn && pre == espPre);
        if (ok) ++pasadas;
        imprimirFila("7. Mixta (LR/LL) h=4", "[80,70,...,95] h=4",
                     vecAStr(pre).substr(0, 20) + " h=" + to_string(avl.alturaTotal()), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(101, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "=====================================================================================================\n";

    return 0;
}
