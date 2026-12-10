#include <iomanip>
#include <iostream>
#include <list>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 03 (Sanatorio IoT) - EJERCICIO 3 (25 pts)
// Contexto: Latencia en saltos de red hospitalaria (GrafoRed).
//
// Reglas formales:
// - distanciaMinima(origen, destino): calcula la cantidad minima de saltos
//   entre origen y destino usando BFS con queue<int>.
// - Retorna 0 si origen == destino (siendo vertices validos).
// - Retorna -1 si origen o destino estan fuera de rango [0, V-1] o si no
//   existe camino posible.
// ============================================================================

class GrafoRed {
private:
    int V;
    list<int>* adj;

public:
    GrafoRed(int v) : V(v), adj(nullptr) {
        if (V > 0) {
            adj = new list<int>[V];
        }
    }

    ~GrafoRed() {
        delete[] adj;
    }

    void agregarArista(int u, int v) {
        if (u >= 0 && u < V && v >= 0 && v < V) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    int distanciaMinima(int origen, int destino);
};

int GrafoRed::distanciaMinima(int origen, int destino) {
    // IMPLEMENTE AQUI
    (void)origen;
    (void)destino;
    return -1;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(40) << nombre << " | "
         << setw(10) << esperado << " | "
         << setw(10) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

string intAStr(int x) {
    ostringstream oss;
    oss << x;
    return oss.str();
}

int main() {
    cout << "=================================================================================\n";
    cout << "  FINAL 03 (SANATORIO IOT) - P3: DISTANCIA MINIMA CON BFS (25 PTS)\n";
    cout << "=================================================================================\n";
    cout << left << setw(40) << "[PRUEBA]" << " | "
         << setw(10) << "[ESPERADO]" << " | "
         << setw(10) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(81, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    GrafoRed g(8);
    // Componente 1: ruta larga 0-1-2-3-4 (4 saltos) y ruta corta 0-5-4 (2 saltos)
    g.agregarArista(0, 1);
    g.agregarArista(1, 2);
    g.agregarArista(2, 3);
    g.agregarArista(3, 4);
    g.agregarArista(0, 5);
    g.agregarArista(5, 4);
    g.agregarArista(1, 5);
    // Componente 2 aislada: 6-7
    g.agregarArista(6, 7);

    // 1. Mismo nodo
    {
        int res = g.distanciaMinima(3, 3);
        bool ok = (res == 0);
        if (ok) ++pasadas;
        imprimirFila("1. Mismo nodo (3 -> 3)", "0", intAStr(res), ok);
    }

    // 2. Vecinos directos
    {
        int res = g.distanciaMinima(0, 5);
        bool ok = (res == 1);
        if (ok) ++pasadas;
        imprimirFila("2. Vecinos directos (0 -> 5)", "1", intAStr(res), ok);
    }

    // 3. Multiples caminos (elige el mas corto: 0-5-4 = 2 en vez de 4)
    {
        int res = g.distanciaMinima(0, 4);
        bool ok = (res == 2);
        if (ok) ++pasadas;
        imprimirFila("3. Ruta minima entre varias (0 -> 4)", "2", intAStr(res), ok);
    }

    // 4. Distancia intermedia (2 -> 5 via 1)
    {
        int res = g.distanciaMinima(2, 5);
        bool ok = (res == 2);
        if (ok) ++pasadas;
        imprimirFila("4. Camino intermedio (2 -> 5)", "2", intAStr(res), ok);
    }

    // 5. Nodo en otra componente
    {
        int res = g.distanciaMinima(0, 7);
        bool ok = (res == -1);
        if (ok) ++pasadas;
        imprimirFila("5. Otra componente (0 -> 7)", "-1", intAStr(res), ok);
    }

    // 6. Grafo de 1 nodo
    {
        GrafoRed g1(1);
        int res = g1.distanciaMinima(0, 0);
        bool ok = (res == 0);
        if (ok) ++pasadas;
        imprimirFila("6. Grafo de 1 nodo (0 -> 0)", "0", intAStr(res), ok);
    }

    // 7. Vertices fuera de rango
    {
        int r1 = g.distanciaMinima(-1, 2);
        int r2 = g.distanciaMinima(0, 10);
        bool ok = (r1 == -1 && r2 == -1);
        if (ok) ++pasadas;
        imprimirFila("7. Vertices fuera de rango", "-1,-1", intAStr(r1) + "," + intAStr(r2), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(81, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "=================================================================================\n";

    return 0;
}
