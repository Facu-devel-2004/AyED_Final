#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 02 (CONAE-Marte) - EJERCICIO 3 (25 pts)
// Contexto: Red de sensores y buses CAN/I2C (RedDeSensores).
//
// Reglas formales:
// - agregarConexion(a, b): agrega una arista no dirigida (bidireccional).
// - estanConectados(a, b): verifica conexion directa entre a y b sin alterar
//   el mapa con claves inexistentes.
// - alcanzablesDesde(inicio): retorna la cantidad de nodos alcanzables desde
//   inicio (incluyendo al propio inicio) mediante DFS recursivo y set<string>.
// ============================================================================

class RedDeSensores {
private:
    map<string, vector<string>> grafo;

    void dfs(const string& actual, set<string>& visitados);

public:
    void agregarConexion(const string& a, const string& b);
    bool estanConectados(const string& a, const string& b);
    int alcanzablesDesde(const string& inicio);
};

void RedDeSensores::dfs(const string& actual, set<string>& visitados) {
    // IMPLEMENTE AQUI
    (void)actual;
    (void)visitados;
}

void RedDeSensores::agregarConexion(const string& a, const string& b) {
    // IMPLEMENTE AQUI
    (void)a;
    (void)b;
}

bool RedDeSensores::estanConectados(const string& a, const string& b) {
    // IMPLEMENTE AQUI
    (void)a;
    (void)b;
    return false;
}

int RedDeSensores::alcanzablesDesde(const string& inicio) {
    // IMPLEMENTE AQUI
    (void)inicio;
    return 0;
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

string intAStr(int v) {
    ostringstream oss;
    oss << v;
    return oss.str();
}

int main() {
    cout << "===============================================================================\n";
    cout << "  FINAL 02 (CONAE-MARTE) - P3: RED DE SENSORES (MAP + SET + DFS) (25 PTS)\n";
    cout << "===============================================================================\n";
    cout << left << setw(38) << "[PRUEBA]" << " | "
         << setw(10) << "[ESPERADO]" << " | "
         << setw(10) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(79, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    RedDeSensores red;
    red.agregarConexion("A", "B");

    // 1. Conexion directa A-B
    {
        string obt = red.estanConectados("A", "B") ? "Si" : "No";
        bool ok = (obt == "Si");
        if (ok) ++pasadas;
        imprimirFila("1. Conexion directa A-B", "Si", obt, ok);
    }

    // 2. No conectados A-C
    {
        string obt = red.estanConectados("A", "C") ? "Si" : "No";
        bool ok = (obt == "No");
        if (ok) ++pasadas;
        imprimirFila("2. No conectados A-C", "No", obt, ok);
    }

    // 3. Simetria bidireccional M1-M2 -> consulta M2-M1
    {
        red.agregarConexion("M1", "M2");
        string obt = red.estanConectados("M2", "M1") ? "Si" : "No";
        bool ok = (obt == "Si");
        if (ok) ++pasadas;
        imprimirFila("3. Simetria M2-M1 tras M1-M2", "Si", obt, ok);
    }

    // 4. Cadena de 4 modulos
    red.agregarConexion("OBC", "Radar");
    red.agregarConexion("Radar", "Giroscopio");
    red.agregarConexion("Giroscopio", "Propulsor");
    {
        int res = red.alcanzablesDesde("OBC");
        bool ok = (res == 4);
        if (ok) ++pasadas;
        imprimirFila("4. Cadena 4 modulos desde OBC", "4", intAStr(res), ok);
    }

    // 5. Componente aislada de 2 modulos
    red.agregarConexion("PanelSolar", "Bateria");
    {
        int res = red.alcanzablesDesde("PanelSolar");
        bool ok = (res == 2);
        if (ok) ++pasadas;
        imprimirFila("5. Componente aislada 2 modulos", "2", intAStr(res), ok);
    }

    // 6. Modulo desconocido
    {
        int res = red.alcanzablesDesde("Desconocido");
        bool ok = (res == 1);
        if (ok) ++pasadas;
        imprimirFila("6. Modulo Desconocido", "1", intAStr(res), ok);
    }

    // 7. Aristas duplicadas A-B sin contar de mas
    {
        red.agregarConexion("A", "B");
        int res = red.alcanzablesDesde("A");
        bool ok = (res == 2);
        if (ok) ++pasadas;
        imprimirFila("7. Arista duplicada A-B", "2", intAStr(res), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(79, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "===============================================================================\n";

    return 0;
}
