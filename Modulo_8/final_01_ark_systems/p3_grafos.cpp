#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 01 (ARK-Systems) - EJERCICIO 3 (25 pts)
// Contexto: Red logistica entre depositos (Grafo no dirigido).
//
// Reglas formales:
// - esConexo() debe implementarse mediante BFS usando queue<int>.
// - tieneCiclo() debe implementarse mediante DFS recursivo usando dfsCiclo.
// - Si N == 0, se considera conexo (true) y sin ciclo (false).
// - Debe detectar ciclos en cualquier componente conexa, incluso en grafos
//   disconexos donde el ciclo no este conectado al vertice 0.
// ============================================================================

class Grafo {
public:
    Grafo(int n) : N(n), adj(n) {}

    void agregarArista(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool esConexo();
    bool tieneCiclo();

private:
    int N;
    vector<vector<int>> adj;

    bool dfsCiclo(int u, int padre, vector<bool>& vis);
};

bool Grafo::esConexo() {
    // IMPLEMENTE AQUI
    return false;
}

bool Grafo::dfsCiclo(int u, int padre, vector<bool>& vis) {
    // IMPLEMENTE AQUI
    (void)u;
    (void)padre;
    (void)vis;
    return false;
}

bool Grafo::tieneCiclo() {
    // IMPLEMENTE AQUI
    return false;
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

bool probarGrafo(const string& nombre, Grafo& g, const string& esperado) {
    string c = g.esConexo() ? "C" : "NC";
    string cic = g.tieneCiclo() ? "CIC" : "NCIC";
    string obtenido = c + " " + cic;
    bool ok = (obtenido == esperado);
    imprimirFila(nombre, esperado, obtenido, ok);
    return ok;
}

int main() {
    cout << "===============================================================================\n";
    cout << "  FINAL 01 (ARK-SYSTEMS) - P3: CONEXIDAD (BFS) Y CICLOS (DFS) (25 PTS)\n";
    cout << "===============================================================================\n";
    cout << left << setw(38) << "[PRUEBA]" << " | "
         << setw(10) << "[ESPERADO]" << " | "
         << setw(10) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(79, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    // 1. N == 0
    {
        Grafo g(0);
        if (probarGrafo("1. N=0 (grafo vacio)", g, "C NCIC")) ++pasadas;
    }

    // 2. N == 1
    {
        Grafo g(1);
        if (probarGrafo("2. N=1 (nodo aislado unico)", g, "C NCIC")) ++pasadas;
    }

    // 3. Linea de 4 nodos
    {
        Grafo g(4);
        g.agregarArista(0, 3);
        g.agregarArista(3, 1);
        g.agregarArista(1, 2);
        if (probarGrafo("3. Linea de 4 nodos", g, "C NCIC")) ++pasadas;
    }

    // 4. Conexo con triangulo
    {
        Grafo g(5);
        g.agregarArista(0, 2);
        g.agregarArista(2, 4);
        g.agregarArista(4, 0);
        g.agregarArista(0, 1);
        g.agregarArista(1, 3);
        if (probarGrafo("4. Conexo con triangulo", g, "C CIC")) ++pasadas;
    }

    // 5. Disconexo sin ciclos
    {
        Grafo g(6);
        g.agregarArista(0, 2);
        g.agregarArista(2, 5);
        g.agregarArista(1, 4);
        if (probarGrafo("5. Disconexo sin ciclos", g, "NC NCIC")) ++pasadas;
    }

    // 6. Grafo de 6 nodos con ciclo interno
    {
        Grafo g(6);
        g.agregarArista(0, 1);
        g.agregarArista(1, 2);
        g.agregarArista(2, 4);
        g.agregarArista(4, 5);
        g.agregarArista(5, 1);
        g.agregarArista(4, 3);
        if (probarGrafo("6. Conexo 6 nodos con ciclo", g, "C CIC")) ++pasadas;
    }

    // 7. TEST TRAMPA: disconexo, comp 0 aciclica, 2da componente con ciclo
    {
        Grafo g(7);
        g.agregarArista(0, 1);
        g.agregarArista(1, 2);
        g.agregarArista(3, 4);
        g.agregarArista(4, 5);
        g.agregarArista(5, 6);
        g.agregarArista(6, 3);
        if (probarGrafo("7. TRAMPA disconexo ciclo en 2da comp", g, "NC CIC")) ++pasadas;
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(79, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "===============================================================================\n";

    return 0;
}
