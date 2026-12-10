#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 04 (Desafio Infraestructura) - EJERCICIO 3 (25 pts)
// Contexto: PlanificadorDAG (Orden Topologico de Kahn) y RedElectrica
// (Dijkstra con parada obligatoria).
//
// Reglas formales:
// - PlanificadorDAG::ordenTopologicoKahn(): retorna una secuencia valida de
//   los V nodos usando Kahn, o vector vacio {} si existe un ciclo dirigido.
// - RedElectrica::rutaMinimaConParada(origen, parada, destino): calcula el
//   costo minimo de origen -> parada -> destino usando Dijkstra. Retorna -1
//   si algun tramo es inalcanzable (proteger contra overflow de INF).
// ============================================================================

class PlanificadorDAG {
private:
    int V;
    vector<vector<int>> adj;

public:
    PlanificadorDAG(int vertices) : V(vertices), adj(vertices) {}

    void agregarDependencia(int u, int v) {
        adj[u].push_back(v);
    }

    vector<int> ordenTopologicoKahn();
};

vector<int> PlanificadorDAG::ordenTopologicoKahn() {
    // IMPLEMENTE AQUI
    return {};
}

class RedElectrica {
private:
    int V;
    vector<vector<pair<int, int>>> adj; // {vecino, peso}

public:
    RedElectrica(int vertices) : V(vertices), adj(vertices) {}

    void agregarTramo(int u, int v, int peso) {
        adj[u].push_back({v, peso});
    }

    int rutaMinimaConParada(int origen, int parada, int destino);
};

int RedElectrica::rutaMinimaConParada(int origen, int parada, int destino) {
    // IMPLEMENTE AQUI
    (void)origen;
    (void)parada;
    (void)destino;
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

bool esOrdenTopologicoValido(int V, const vector<vector<int>>& aristas, const vector<int>& orden) {
    if (static_cast<int>(orden.size()) != V) {
        return false;
    }
    vector<int> pos(V, -1);
    for (int i = 0; i < V; ++i) {
        int u = orden[static_cast<size_t>(i)];
        if (u < 0 || u >= V || pos[u] != -1) {
            return false;
        }
        pos[u] = i;
    }
    for (int u = 0; u < V; ++u) {
        for (size_t j = 0; j < aristas[u].size(); ++j) {
            int v = aristas[u][j];
            if (pos[u] >= pos[v]) {
                return false;
            }
        }
    }
    return true;
}

void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(36) << nombre << " | "
         << setw(18) << esperado << " | "
         << setw(18) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

int main() {
    cout << "============================================================================================\n";
    cout << "  FINAL 04 (DESAFIO INFRAESTRUCTURA) - P3: KAHN DAG Y DIJKSTRA CON PARADA (25 PTS)\n";
    cout << "============================================================================================\n";
    cout << left << setw(36) << "[PRUEBA]" << " | "
         << setw(18) << "[ESPERADO]" << " | "
         << setw(18) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(92, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    // 1. DAG lineal
    {
        PlanificadorDAG dag(4);
        dag.agregarDependencia(3, 1);
        dag.agregarDependencia(1, 0);
        dag.agregarDependencia(0, 2);
        vector<int> res = dag.ordenTopologicoKahn();
        vector<int> esp = {3, 1, 0, 2};
        bool ok = (res == esp);
        if (ok) ++pasadas;
        imprimirFila("1. Kahn DAG lineal", vecAStr(esp), vecAStr(res), ok);
    }

    // 2. DAG con dependencias multiples (validador topologico)
    {
        int V = 6;
        PlanificadorDAG dag(V);
        vector<vector<int>> ref(V);
        auto addDep = [&](int u, int v) {
            dag.agregarDependencia(u, v);
            ref[u].push_back(v);
        };
        addDep(0, 2);
        addDep(0, 3);
        addDep(1, 3);
        addDep(1, 4);
        addDep(2, 5);
        addDep(3, 5);
        addDep(4, 5);

        vector<int> res = dag.ordenTopologicoKahn();
        bool ok = esOrdenTopologicoValido(V, ref, res);
        if (ok) ++pasadas;
        imprimirFila("2. Kahn DAG multiple (6 nodos)", "orden valido (6)", vecAStr(res), ok);
    }

    // 3. Digrafo con ciclo
    {
        PlanificadorDAG dag(5);
        dag.agregarDependencia(0, 1);
        dag.agregarDependencia(1, 2);
        dag.agregarDependencia(2, 3);
        dag.agregarDependencia(3, 1);
        dag.agregarDependencia(3, 4);
        vector<int> res = dag.ordenTopologicoKahn();
        bool ok = res.empty();
        if (ok) ++pasadas;
        imprimirFila("3. Kahn digrafo con ciclo", "[]", vecAStr(res), ok);
    }

    // Grafo base Dijkstra de 5 nodos
    RedElectrica red1(5);
    red1.agregarTramo(0, 1, 4);
    red1.agregarTramo(0, 2, 15);
    red1.agregarTramo(1, 2, 6);
    red1.agregarTramo(1, 3, 12);
    red1.agregarTramo(2, 3, 3);
    red1.agregarTramo(2, 4, 9);
    red1.agregarTramo(3, 4, 2);

    // 4. Dijkstra clasico 5 nodos con parada intermedia
    {
        int costo = red1.rutaMinimaConParada(0, 3, 4);
        bool ok = (costo == 15);
        if (ok) ++pasadas;
        imprimirFila("4. Dijkstra 0 -> 3 -> 4", "15", to_string(costo), ok);
    }

    // 5. Ruta donde parada obliga a desvio
    {
        RedElectrica red2(5);
        red2.agregarTramo(0, 4, 4);
        red2.agregarTramo(0, 1, 3);
        red2.agregarTramo(1, 2, 5);
        red2.agregarTramo(2, 3, 4);
        red2.agregarTramo(3, 4, 2);
        red2.agregarTramo(0, 2, 20);
        int costo = red2.rutaMinimaConParada(0, 2, 4);
        bool ok = (costo == 14);
        if (ok) ++pasadas;
        imprimirFila("5. Parada obliga a desvio", "14", to_string(costo), ok);
    }

    // 6. Caso parada == destino
    {
        int costo = red1.rutaMinimaConParada(0, 4, 4);
        bool ok = (costo == 15);
        if (ok) ++pasadas;
        imprimirFila("6. Parada == destino (0 -> 4 -> 4)", "15", to_string(costo), ok);
    }

    // 7. Ruta imposible (-1)
    {
        RedElectrica red3(5);
        red3.agregarTramo(0, 1, 5);
        red3.agregarTramo(1, 2, 3);
        red3.agregarTramo(3, 4, 2);
        int c1 = red3.rutaMinimaConParada(0, 2, 4);
        int c2 = red3.rutaMinimaConParada(0, 3, 4);
        bool ok = (c1 == -1 && c2 == -1);
        if (ok) ++pasadas;
        imprimirFila("7. Ruta imposible", "-1,-1", to_string(c1) + "," + to_string(c2), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(92, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "============================================================================================\n";

    return 0;
}
