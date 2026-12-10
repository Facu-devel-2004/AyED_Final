#include <iomanip>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 03 (Sanatorio IoT) - EJERCICIO 1 (20 pts)
// Contexto: Gestion de turnos (MiCola) y filtrado de alertas consecutivas.
//
// Reglas formales:
// - MiCola debe simular una cola FIFO usando UNICAMENTE los dos stack<int>
//   privados (pilaEntrada y pilaSalida), sin agregar otros contenedores.
// - desencolar() y verFrente() retornan -1 si la cola esta vacia.
// - eliminarDuplicadosConsecutivos(miPila) debe usar una pila auxiliar y
//   conservar el orden relativo de tope a base sin elementos iguales vecinos.
// ============================================================================

class MiCola {
private:
    stack<int> pilaEntrada;
    stack<int> pilaSalida;

public:
    void encolar(int x);
    int desencolar();
    int verFrente();
    bool estaVacia() const;
};

void MiCola::encolar(int x) {
    // IMPLEMENTE AQUI
    (void)x;
}

int MiCola::desencolar() {
    // IMPLEMENTE AQUI
    return -1;
}

int MiCola::verFrente() {
    // IMPLEMENTE AQUI
    return -1;
}

bool MiCola::estaVacia() const {
    // IMPLEMENTE AQUI
    return false;
}

void eliminarDuplicadosConsecutivos(stack<int>& miPila) {
    // IMPLEMENTE AQUI
    (void)miPila;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
stack<int> construirPilaTopeABase(const vector<int>& topeABase) {
    stack<int> s;
    for (int i = static_cast<int>(topeABase.size()) - 1; i >= 0; --i) {
        s.push(topeABase[static_cast<size_t>(i)]);
    }
    return s;
}

vector<int> pilaAVectorTopeABase(stack<int> s) {
    vector<int> v;
    while (!s.empty()) {
        v.push_back(s.top());
        s.pop();
    }
    return v;
}

string vectorAString(const vector<int>& v) {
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
    cout << left << setw(38) << nombre << " | "
         << setw(18) << esperado << " | "
         << setw(18) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

int main() {
    cout << "==========================================================================================\n";
    cout << "  FINAL 03 (SANATORIO IOT) - P1: MICOLA (2 PILAS) Y DEDUPLICACION DE PILA (20 PTS)\n";
    cout << "==========================================================================================\n";
    cout << left << setw(38) << "[PRUEBA]" << " | "
         << setw(18) << "[ESPERADO]" << " | "
         << setw(18) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(90, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    MiCola cola;
    cola.encolar(105);
    cola.encolar(208);
    cola.encolar(312);

    // 1. MiCola verFrente y estaVacia tras encolar
    {
        int frente = cola.verFrente();
        bool vacia = cola.estaVacia();
        bool ok = (frente == 105 && !vacia);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << frente << " (vacia=" << (vacia ? "si" : "no") << ")";
        imprimirFila("1. MiCola encolar y verFrente", "105 (vacia=no)", obs.str(), ok);
    }

    // 2. Intercalado encolar/desencolar sin perder orden en pilaSalida
    {
        int primero = cola.desencolar();
        cola.encolar(419);
        cola.encolar(523);
        vector<int> obtenidos;
        obtenidos.push_back(primero);
        obtenidos.push_back(cola.desencolar());
        obtenidos.push_back(cola.desencolar());
        obtenidos.push_back(cola.desencolar());
        obtenidos.push_back(cola.desencolar());
        vector<int> esp = {105, 208, 312, 419, 523};
        bool ok = (obtenidos == esp);
        if (ok) ++pasadas;
        imprimirFila("2. MiCola intercalado FIFO", vectorAString(esp), vectorAString(obtenidos), ok);
    }

    // 3. Operaciones sobre MiCola vacia
    {
        bool vacia = cola.estaVacia();
        int f = cola.verFrente();
        int d = cola.desencolar();
        bool ok = (vacia && f == -1 && d == -1);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "v=" << (vacia ? "1" : "0") << ",f=" << f << ",d=" << d;
        imprimirFila("3. MiCola vacia devuelve -1", "v=1,f=-1,d=-1", obs.str(), ok);
    }

    // 4. Deduplicar varios grupos consecutivos
    {
        stack<int> p = construirPilaTopeABase({7, 7, 4, 9, 9, 9, 2, 2});
        eliminarDuplicadosConsecutivos(p);
        vector<int> obt = pilaAVectorTopeABase(p);
        vector<int> esp = {7, 4, 9, 2};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("4. Pila varios duplicados", vectorAString(esp), vectorAString(obt), ok);
    }

    // 5. Deduplicar todos iguales
    {
        stack<int> p = construirPilaTopeABase({11, 11, 11, 11});
        eliminarDuplicadosConsecutivos(p);
        vector<int> obt = pilaAVectorTopeABase(p);
        vector<int> esp = {11};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("5. Pila todos iguales", vectorAString(esp), vectorAString(obt), ok);
    }

    // 6. Sin duplicados consecutivos (repetido no adyacente se conserva)
    {
        stack<int> p = construirPilaTopeABase({8, 3, 8, 5});
        eliminarDuplicadosConsecutivos(p);
        vector<int> obt = pilaAVectorTopeABase(p);
        vector<int> esp = {8, 3, 8, 5};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("6. Pila sin dup consecutivos", vectorAString(esp), vectorAString(obt), ok);
    }

    // 7. Pila vacia
    {
        stack<int> p;
        eliminarDuplicadosConsecutivos(p);
        vector<int> obt = pilaAVectorTopeABase(p);
        bool ok = obt.empty();
        if (ok) ++pasadas;
        imprimirFila("7. Pila vacia", "[]", vectorAString(obt), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 20.0 / total;
    cout << string(90, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 20.00\n";
    cout << "==========================================================================================\n";

    return 0;
}
