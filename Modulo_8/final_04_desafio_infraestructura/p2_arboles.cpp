#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 04 (Desafio Infraestructura) - EJERCICIO 2 (25 pts)
// Contexto: Indice temporal de telemetria (TelemetriaABB).
//
// Reglas formales:
// - borrar(int k): eliminacion completa en ABB (0, 1 y 2 hijos).
// - buscarEnRango(int a, int b): retorna en orden ascendente las claves k
//   tales que a <= k <= b, aplicando poda en las ramas fuera del rango.
// - ancestroComun(int v1, int v2): retorna la clave del Ancestro Comun Mas
//   Bajo (LCA) asumiendo que v1 y v2 existen en el ABB (o -1 si esta vacio).
// ============================================================================

struct Nodo {
    int clave;
    Nodo* izq;
    Nodo* der;
    Nodo(int k) : clave(k), izq(nullptr), der(nullptr) {}
};

class TelemetriaABB {
private:
    Nodo* raiz;

    void destruir(Nodo* p) {
        if (p == nullptr) return;
        destruir(p->izq);
        destruir(p->der);
        delete p;
    }

    Nodo* insertarRec(Nodo* p, int k) {
        if (p == nullptr) return new Nodo(k);
        if (k < p->clave) {
            p->izq = insertarRec(p->izq, k);
        } else if (k > p->clave) {
            p->der = insertarRec(p->der, k);
        }
        return p;
    }

    void inordenRec(const Nodo* p, vector<int>& out) const {
        if (p == nullptr) return;
        inordenRec(p->izq, out);
        out.push_back(p->clave);
        inordenRec(p->der, out);
    }

public:
    TelemetriaABB() : raiz(nullptr) {}

    ~TelemetriaABB() {
        destruir(raiz);
    }

    void insertar(int k) {
        raiz = insertarRec(raiz, k);
    }

    vector<int> inorden() const {
        vector<int> out;
        inordenRec(raiz, out);
        return out;
    }

    void borrar(int k);
    vector<int> buscarEnRango(int a, int b);
    int ancestroComun(int v1, int v2);
};

void TelemetriaABB::borrar(int k) {
    // IMPLEMENTE AQUI
    (void)k;
}

vector<int> TelemetriaABB::buscarEnRango(int a, int b) {
    // IMPLEMENTE AQUI
    (void)a;
    (void)b;
    return {};
}

int TelemetriaABB::ancestroComun(int v1, int v2) {
    // IMPLEMENTE AQUI
    (void)v1;
    (void)v2;
    return -1;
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
         << setw(25) << esperado << " | "
         << setw(25) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

int main() {
    cout << "===================================================================================================\n";
    cout << "  FINAL 04 (DESAFIO INFRAESTRUCTURA) - P2: ABB BORRADO 3 CASOS, RANGO Y LCA (25 PTS)\n";
    cout << "===================================================================================================\n";
    cout << left << setw(34) << "[PRUEBA]" << " | "
         << setw(25) << "[ESPERADO]" << " | "
         << setw(25) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(99, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    TelemetriaABB abb;
    vector<int> datos = {60, 30, 90, 15, 45, 75, 105, 10, 22, 38, 82};
    for (size_t i = 0; i < datos.size(); ++i) {
        abb.insertar(datos[i]);
    }

    // 1. Rango amplio con bordes exactos
    {
        vector<int> obt = abb.buscarEnRango(22, 82);
        vector<int> esp = {22, 30, 38, 45, 60, 75, 82};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("1. Rango [22, 82]", vecAStr(esp), vecAStr(obt), ok);
    }

    // 2. Rango vacio sin coincidencias
    {
        vector<int> obt = abb.buscarEnRango(46, 59);
        bool ok = obt.empty();
        if (ok) ++pasadas;
        imprimirFila("2. Rango vacio [46, 59]", "[]", vecAStr(obt), ok);
    }

    // 3. Rango con un solo borde exacto
    {
        vector<int> obt = abb.buscarEnRango(105, 200);
        vector<int> esp = {105};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("3. Rango borde unico [105, 200]", "[105]", vecAStr(obt), ok);
    }

    // 4. LCA en subarbol izquierdo
    {
        int obt = abb.ancestroComun(10, 38);
        bool ok = (obt == 30);
        if (ok) ++pasadas;
        imprimirFila("4. LCA(10, 38) subarbol izq", "30", to_string(obt), ok);
    }

    // 5. LCA siendo uno de los nodos
    {
        int obt = abb.ancestroComun(30, 22);
        bool ok = (obt == 30);
        if (ok) ++pasadas;
        imprimirFila("5. LCA(30, 22) nodo propio", "30", to_string(obt), ok);
    }

    // 6. LCA en raiz y caso arbol vacio
    {
        TelemetriaABB vacio;
        int obtRaiz = abb.ancestroComun(22, 82);
        int obtVacio = vacio.ancestroComun(10, 20);
        bool ok = (obtRaiz == 60 && obtVacio == -1);
        if (ok) ++pasadas;
        imprimirFila("6. LCA(22,82) y vacio", "60 / -1",
                     to_string(obtRaiz) + " / " + to_string(obtVacio), ok);
    }

    // 7. Borrado de hoja (10), 1 hijo (75), raiz 2 hijos (60) e inexistente (999)
    {
        abb.borrar(10);
        abb.borrar(75);
        abb.borrar(60);
        abb.borrar(999);
        vector<int> obt = abb.inorden();
        vector<int> esp = {15, 22, 30, 38, 45, 82, 90, 105};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("7. Borrado 10, 75, 60, 999", vecAStr(esp), vecAStr(obt), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(99, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "===================================================================================================\n";

    return 0;
}
