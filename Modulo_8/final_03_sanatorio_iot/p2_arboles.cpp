#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// ============================================================================
// EXAMEN FINAL 03 (Sanatorio IoT) - EJERCICIO 2 (25 pts)
// Contexto: Diagnostico estructural de sensores (MonitorArbol).
//
// Reglas formales:
// - validarABB(): retorna true si el arbol cumple la propiedad global de ABB
//   estricto (todo el subarbol izquierdo < nodo < todo el subarbol derecho,
//   sin duplicados). Arbol vacio retorna true.
// - esMaxHeap(): retorna true si todo nodo tiene valor >= que sus hijos
//   existentes. Arbol vacio retorna true.
// ============================================================================

struct NodoArbol {
    int valor;
    NodoArbol* izq;
    NodoArbol* der;
    NodoArbol(int v) : valor(v), izq(nullptr), der(nullptr) {}
};

class MonitorArbol {
private:
    NodoArbol* raiz;

    void destruir(NodoArbol* p) {
        if (p == nullptr) return;
        destruir(p->izq);
        destruir(p->der);
        delete p;
    }

public:
    MonitorArbol() : raiz(nullptr) {}

    ~MonitorArbol() {
        destruir(raiz);
    }

    void setRaiz(NodoArbol* r) {
        destruir(raiz);
        raiz = r;
    }

    bool validarABB() const;
    bool esMaxHeap() const;
};

bool MonitorArbol::validarABB() const {
    // IMPLEMENTE AQUI
    return false;
}

bool MonitorArbol::esMaxHeap() const {
    // IMPLEMENTE AQUI
    return false;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(40) << nombre << " | "
         << setw(14) << esperado << " | "
         << setw(14) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

string boolStr(bool b) {
    return b ? "true" : "false";
}

int main() {
    cout << "====================================================================================\n";
    cout << "  FINAL 03 (SANATORIO IOT) - P2: VALIDACION GLOBAL ABB Y MAX-HEAP (25 PTS)\n";
    cout << "====================================================================================\n";
    cout << left << setw(40) << "[PRUEBA]" << " | "
         << setw(14) << "[ESPERADO]" << " | "
         << setw(14) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(84, '-') << "\n";

    int pasadas = 0;
    const int total = 8;

    MonitorArbol mon;

    // 1. Arbol vacio (ambos true)
    {
        mon.setRaiz(nullptr);
        bool abb = mon.validarABB();
        bool heap = mon.esMaxHeap();
        bool ok = (abb == true && heap == true);
        if (ok) ++pasadas;
        imprimirFila("1. Arbol vacio (ABB y Heap)", "abb=1, heap=1",
                     "abb=" + string(abb ? "1" : "0") + ", heap=" + string(heap ? "1" : "0"), ok);
    }

    // 2. ABB valido (no Max-Heap)
    {
        NodoArbol* r = new NodoArbol(40);
        r->izq = new NodoArbol(20);
        r->der = new NodoArbol(60);
        r->izq->izq = new NodoArbol(10);
        r->izq->der = new NodoArbol(30);
        r->der->izq = new NodoArbol(50);
        r->der->der = new NodoArbol(70);
        mon.setRaiz(r);
        bool abb = mon.validarABB();
        bool heap = mon.esMaxHeap();
        bool ok = (abb == true && heap == false);
        if (ok) ++pasadas;
        imprimirFila("2. ABB valido 40(20,60)", "abb=1, heap=0",
                     "abb=" + string(abb ? "1" : "0") + ", heap=" + string(heap ? "1" : "0"), ok);
    }

    // 3. TEST TRAMPA ABB 1: raiz 10, izq 5, 5->der = 12, der 15
    {
        NodoArbol* r = new NodoArbol(10);
        r->izq = new NodoArbol(5);
        r->izq->der = new NodoArbol(12);
        r->der = new NodoArbol(15);
        mon.setRaiz(r);
        bool abb = mon.validarABB();
        bool ok = (abb == false);
        if (ok) ++pasadas;
        imprimirFila("3. TRAMPA ABB (5->der=12 > 10)", "false", boolStr(abb), ok);
    }

    // 4. TEST TRAMPA ABB 2: raiz 30, izq 15, der 45, 45->izq = 25
    {
        NodoArbol* r = new NodoArbol(30);
        r->izq = new NodoArbol(15);
        r->der = new NodoArbol(45);
        r->der->izq = new NodoArbol(25);
        mon.setRaiz(r);
        bool abb = mon.validarABB();
        bool ok = (abb == false);
        if (ok) ++pasadas;
        imprimirFila("4. TRAMPA ABB (45->izq=25 < 30)", "false", boolStr(abb), ok);
    }

    // 5. ABB con valor duplicado
    {
        NodoArbol* r = new NodoArbol(25);
        r->izq = new NodoArbol(15);
        r->izq->der = new NodoArbol(25);
        r->der = new NodoArbol(35);
        mon.setRaiz(r);
        bool abb = mon.validarABB();
        bool ok = (abb == false);
        if (ok) ++pasadas;
        imprimirFila("5. ABB con duplicado (25 == 25)", "false", boolStr(abb), ok);
    }

    // 6. Max-Heap valido completo/casi completo
    {
        NodoArbol* r = new NodoArbol(90);
        r->izq = new NodoArbol(70);
        r->der = new NodoArbol(80);
        r->izq->izq = new NodoArbol(40);
        r->izq->der = new NodoArbol(65);
        r->der->izq = new NodoArbol(50);
        mon.setRaiz(r);
        bool heap = mon.esMaxHeap();
        bool ok = (heap == true);
        if (ok) ++pasadas;
        imprimirFila("6. Max-Heap valido 90(70,80)", "true", boolStr(heap), ok);
    }

    // 7. Max-Heap valido con hueco izquierdo: 100(-, 40)
    {
        NodoArbol* r = new NodoArbol(100);
        r->der = new NodoArbol(40);
        mon.setRaiz(r);
        bool heap = mon.esMaxHeap();
        bool ok = (heap == true);
        if (ok) ++pasadas;
        imprimirFila("7. Max-Heap con hueco izq 100(-,40)", "true", boolStr(heap), ok);
    }

    // 8. Max-Heap invalido donde nieto supera al hijo: 95(60(30,75), 80)
    {
        NodoArbol* r = new NodoArbol(95);
        r->izq = new NodoArbol(60);
        r->der = new NodoArbol(80);
        r->izq->izq = new NodoArbol(30);
        r->izq->der = new NodoArbol(75);
        mon.setRaiz(r);
        bool heap = mon.esMaxHeap();
        bool ok = (heap == false);
        if (ok) ++pasadas;
        imprimirFila("8. Max-Heap invalido (nieto 75>60)", "false", boolStr(heap), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(84, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "====================================================================================\n";

    return 0;
}
