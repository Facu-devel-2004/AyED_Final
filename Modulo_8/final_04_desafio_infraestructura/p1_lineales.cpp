#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 04 (Desafio Infraestructura) - EJERCICIO 1 (20 pts)
// Contexto: Controlador ferroviario (ColaCircular sin contador) y ordenamiento
// estable de paquetes (Merge Sort).
//
// Reglas formales:
// - ColaCircular sobre Q[MAX_C] con MAX_C = 6 (capacidad util real: 5).
//   NO agregar atributo contador auxiliar; gestionar unicamente con pi y pf.
//   frente() retorna -1 si la cola esta vacia.
// - ordenarEstable(arr, n): implementar Merge Sort por prioridad ascendente
//   preservando el orden relativo original (idLlegada) ante empates.
// ============================================================================

#define MAX_C 6

class ColaCircular {
private:
    int Q[MAX_C];
    int pi, pf;

public:
    ColaCircular();
    bool vacia();
    bool llena();
    bool encolar(int x);
    bool desencolar();
    int frente();
};

ColaCircular::ColaCircular() : pi(0), pf(MAX_C - 1) {
    // IMPLEMENTE AQUI
}

bool ColaCircular::vacia() {
    // IMPLEMENTE AQUI
    return false;
}

bool ColaCircular::llena() {
    // IMPLEMENTE AQUI
    return false;
}

bool ColaCircular::encolar(int x) {
    // IMPLEMENTE AQUI
    (void)x;
    return false;
}

bool ColaCircular::desencolar() {
    // IMPLEMENTE AQUI
    return false;
}

int ColaCircular::frente() {
    // IMPLEMENTE AQUI
    return -1;
}

struct Paquete {
    int prioridad;
    int idLlegada;
};

void ordenarEstable(Paquete arr[], int n) {
    // IMPLEMENTE AQUI
    (void)arr;
    (void)n;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
string paquetesAString(const Paquete arr[], int n) {
    ostringstream oss;
    oss << "[";
    for (int i = 0; i < n; ++i) {
        if (i > 0) oss << ",";
        oss << "(" << arr[i].prioridad << "," << arr[i].idLlegada << ")";
    }
    oss << "]";
    return oss.str();
}

bool paquetesIguales(const Paquete a[], const Paquete b[], int n) {
    for (int i = 0; i < n; ++i) {
        if (a[i].prioridad != b[i].prioridad || a[i].idLlegada != b[i].idLlegada) {
            return false;
        }
    }
    return true;
}

void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(34) << nombre << " | "
         << setw(26) << esperado << " | "
         << setw(26) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

int main() {
    cout << "=====================================================================================================\n";
    cout << "  FINAL 04 (DESAFIO INFRAESTRUCTURA) - P1: COLA CIRCULAR Y MERGE SORT ESTABLE (20 PTS)\n";
    cout << "=====================================================================================================\n";
    cout << left << setw(34) << "[PRUEBA]" << " | "
         << setw(26) << "[ESPERADO]" << " | "
         << setw(26) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(101, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    ColaCircular cc;

    // 1. Cola vacia inicial
    {
        bool v = cc.vacia();
        bool ll = cc.llena();
        bool d = cc.desencolar();
        int f = cc.frente();
        bool ok = (v && !ll && !d && f == -1);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "v=" << v << ",ll=" << ll << ",d=" << d << ",f=" << f;
        imprimirFila("1. ColaCircular inicial vacia", "v=1,ll=0,d=0,f=-1", obs.str(), ok);
    }

    // 2. Llenado hasta 5 elementos (6to falla)
    {
        bool e1 = cc.encolar(101);
        bool e2 = cc.encolar(102);
        bool e3 = cc.encolar(103);
        bool e4 = cc.encolar(104);
        bool e5 = cc.encolar(105);
        bool e6 = cc.encolar(106);
        bool ll = cc.llena();
        int f = cc.frente();
        bool ok = (e1 && e2 && e3 && e4 && e5 && !e6 && ll && f == 101);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "ll=" << ll << ",e6=" << e6 << ",f=" << f;
        imprimirFila("2. Capacidad 5 (6to rechazado)", "ll=1,e6=0,f=101", obs.str(), ok);
    }

    // 3. Vaciado parcial y vuelta circular
    {
        bool d1 = cc.desencolar();
        bool d2 = cc.desencolar();
        bool d3 = cc.desencolar();
        bool e1 = cc.encolar(201);
        bool e2 = cc.encolar(202);
        bool e3 = cc.encolar(203);
        bool e4 = cc.encolar(204);
        bool ll = cc.llena();
        int f = cc.frente();
        bool ok = (d1 && d2 && d3 && e1 && e2 && e3 && !e4 && ll && f == 104);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "ll=" << ll << ",e4=" << e4 << ",f=" << f;
        imprimirFila("3. Vuelta circular + frente", "ll=1,e4=0,f=104", obs.str(), ok);
    }

    // 4. Vaciado completo tras vuelta circular
    {
        vector<int> extraidos;
        for (int i = 0; i < 5; ++i) {
            if (!cc.vacia()) {
                extraidos.push_back(cc.frente());
                cc.desencolar();
            }
        }
        vector<int> esp = {104, 105, 201, 202, 203};
        bool ok = (extraidos == esp && cc.vacia() && !cc.desencolar());
        if (ok) ++pasadas;
        ostringstream obs;
        for (size_t i = 0; i < extraidos.size(); ++i) {
            if (i > 0) obs << ",";
            obs << extraidos[i];
        }
        if (extraidos.empty()) obs << "(vacio)";
        imprimirFila("4. Vaciado completo circular", "104,105,201,202,203", obs.str(), ok);
    }

    // 5. Merge Sort estable con claves repetidas
    {
        Paquete arr[] = {{30, 1}, {10, 2}, {30, 3}, {20, 4}, {10, 5}, {20, 6}, {30, 7}};
        Paquete esp[] = {{10, 2}, {10, 5}, {20, 4}, {20, 6}, {30, 1}, {30, 3}, {30, 7}};
        ordenarEstable(arr, 7);
        bool ok = paquetesIguales(arr, esp, 7);
        if (ok) ++pasadas;
        imprimirFila("5. Merge Sort estable repetidos", "estabilidad=OK",
                     ok ? "estabilidad=OK" : "desordenado/inestable", ok);
    }

    // 6. Merge Sort invertido con empates
    {
        Paquete arr[] = {{50, 1}, {40, 2}, {40, 3}, {20, 4}, {10, 5}, {10, 6}};
        Paquete esp[] = {{10, 5}, {10, 6}, {20, 4}, {40, 2}, {40, 3}, {50, 1}};
        ordenarEstable(arr, 6);
        bool ok = paquetesIguales(arr, esp, 6);
        if (ok) ++pasadas;
        imprimirFila("6. Merge Sort invertido empates", "(10,5)..(50,1) OK",
                     ok ? "(10,5)..(50,1) OK" : paquetesAString(arr, 6).substr(0, 24), ok);
    }

    // 7. Merge Sort casos borde n=0 y n=1
    {
        Paquete solo[] = {{99, 1}};
        ordenarEstable(nullptr, 0);
        ordenarEstable(solo, 1);
        bool ok = (solo[0].prioridad == 99 && solo[0].idLlegada == 1);
        if (ok) ++pasadas;
        imprimirFila("7. Merge Sort bordes n=0, n=1", "(99,1)",
                     paquetesAString(solo, 1), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 20.0 / total;
    cout << string(101, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 20.00\n";
    cout << "=====================================================================================================\n";

    return 0;
}
