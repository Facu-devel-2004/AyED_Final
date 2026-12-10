#include <iomanip>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 05 (Integrador Total) - EJERCICIO 1 (20 pts)
// Contexto: Interprete de comandos, lectura polimorfica y ListaSimple.
//
// Reglas formales:
// - Parte A: SensorTemp::tipo() retorna "TEMP", SensorPresion::tipo() retorna
//   "PRESION" y Actuador::tipo() retorna "ACTUADOR".
// - Parte B: expresionBalanceada(s) valida ()[]{} usando stack<char>,
//   ignorando cualquier otro caracter.
// - Parte C: agregarEnPosicion(valor, pos) en ListaSimple sin centinela
//   inserta al inicio si pos <= 0 y al final si pos >= longitud.
// ============================================================================

class Dispositivo {
public:
    virtual string tipo() const = 0;
    virtual ~Dispositivo() = default;
};

class SensorTemp : public Dispositivo {
public:
    string tipo() const override {
        // IMPLEMENTE AQUI
        return "";
    }
};

class SensorPresion : public Dispositivo {
public:
    string tipo() const override {
        // IMPLEMENTE AQUI
        return "";
    }
};

class Actuador : public Dispositivo {
public:
    string tipo() const override {
        // IMPLEMENTE AQUI
        return "";
    }
};

bool expresionBalanceada(const string& s) {
    // IMPLEMENTE AQUI
    (void)s;
    return false;
}

struct Nodo {
    int dato;
    Nodo* sig;
    Nodo(int v) : dato(v), sig(nullptr) {}
};

class ListaSimple {
private:
    Nodo* cabeza;

public:
    ListaSimple() : cabeza(nullptr) {}

    ~ListaSimple() {
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            Nodo* nxt = actual->sig;
            delete actual;
            actual = nxt;
        }
        cabeza = nullptr;
    }

    vector<int> aVector() const {
        vector<int> out;
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            out.push_back(actual->dato);
            actual = actual->sig;
        }
        return out;
    }

    void agregarEnPosicion(int valor, int pos);
};

void ListaSimple::agregarEnPosicion(int valor, int pos) {
    // IMPLEMENTE AQUI
    (void)valor;
    (void)pos;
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
    cout << "  FINAL 05 (INTEGRADOR TOTAL) - P1: POLIMORFISMO, BALANCEO Y LISTA POR POSICION (20 PTS)\n";
    cout << "=====================================================================================================\n";
    cout << left << setw(34) << "[PRUEBA]" << " | "
         << setw(26) << "[ESPERADO]" << " | "
         << setw(26) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(101, '-') << "\n";

    int pasadas = 0;
    const int total = 8;

    // 1. Lectura polimorfica de dispositivos
    {
        vector<Dispositivo*> devs;
        devs.push_back(new SensorTemp());
        devs.push_back(new SensorPresion());
        devs.push_back(new Actuador());
        devs.push_back(new SensorTemp());

        ostringstream oss;
        for (size_t i = 0; i < devs.size(); ++i) {
            if (i > 0) oss << "|";
            oss << devs[i]->tipo();
        }
        for (size_t i = 0; i < devs.size(); ++i) {
            delete devs[i];
        }
        devs.clear();

        string esp = "TEMP|PRESION|ACTUADOR|TEMP";
        string obt = oss.str();
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("1. Polimorfismo Dispositivo*", esp, obt, ok);
    }

    // 2. Balanceo valida anidada
    {
        bool res = expresionBalanceada("cmd({id:[10,20]}, (ok))");
        bool ok = (res == true);
        if (ok) ++pasadas;
        imprimirFila("2. Balanceo valida anidada", "true", res ? "true" : "false", ok);
    }

    // 3. Balanceo cierre con pila vacia
    {
        bool res = expresionBalanceada(")([a+b])");
        bool ok = (res == false);
        if (ok) ++pasadas;
        imprimirFila("3. Balanceo cierre pila vacia", "false", res ? "true" : "false", ok);
    }

    // 4. Balanceo cruce {[}]
    {
        bool res = expresionBalanceada("{[}]");
        bool ok = (res == false);
        if (ok) ++pasadas;
        imprimirFila("4. Balanceo cruce {[}]", "false", res ? "true" : "false", ok);
    }

    // 5. Balanceo apertura sin cerrar
    {
        bool res = expresionBalanceada("[(x + y) * {z");
        bool ok = (res == false);
        if (ok) ++pasadas;
        imprimirFila("5. Balanceo apertura sin cerrar", "false", res ? "true" : "false", ok);
    }

    ListaSimple lista;

    // 6. Lista insercion al inicio (pos 0 y pos negativo)
    {
        lista.agregarEnPosicion(10, 0);
        lista.agregarEnPosicion(5, -5);
        vector<int> obt = lista.aVector();
        vector<int> esp = {5, 10};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("6. Lista pos=0 y pos=-5", vecAStr(esp), vecAStr(obt), ok);
    }

    // 7. Lista insercion en el medio
    {
        lista.agregarEnPosicion(7, 1);
        lista.agregarEnPosicion(8, 2);
        vector<int> obt = lista.aVector();
        vector<int> esp = {5, 7, 8, 10};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("7. Lista pos=1 y pos=2 (medio)", vecAStr(esp), vecAStr(obt), ok);
    }

    // 8. Lista insercion al final (pos exacto y pos > longitud)
    {
        lista.agregarEnPosicion(15, 4);
        lista.agregarEnPosicion(20, 99);
        vector<int> obt = lista.aVector();
        vector<int> esp = {5, 7, 8, 10, 15, 20};
        bool ok = (obt == esp);
        if (ok) ++pasadas;
        imprimirFila("8. Lista pos=4 y pos=99 (final)", vecAStr(esp), vecAStr(obt), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 20.0 / total;
    cout << string(101, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 20.00\n";
    cout << "=====================================================================================================\n";

    return 0;
}
