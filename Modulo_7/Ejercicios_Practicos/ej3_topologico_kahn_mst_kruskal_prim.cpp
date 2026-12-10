#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>
#include <limits>

using namespace std;

// ============================================================================
// PARTE A: Ordenamiento Topologico (Algoritmo de Kahn)
// ============================================================================
vector<int> ordenTopologicoKahn(int V, const vector<vector<int>>& adj) {
    // 1. Calcular el grado de entrada inG[v] para cada vertice 0..V-1.
    // 2. Encolar los nodos con inG[v] == 0.
    // 3. Procesar la cola reduciendo grados de entrada de los vecinos.
    // 4. Si resultado.size() < V, existe ciclo: retornar vector vacio {}.
    // TODO: Implementar aquí
    return {};
}

// ============================================================================
// PARTE B: Kruskal con Union-Find (DSU)
// ============================================================================
struct AristaKruskal {
    int u;
    int v;
    int peso;
};

class UnionFind {
public:
    UnionFind(int n) : padre(n), rango(n, 0) {
        for (int i = 0; i < n; ++i) {
            padre[i] = i;
        }
    }

    int find(int x) {
        // Buscar representante con compresion de caminos.
        // TODO: Implementar aquí
        return 0;
    }

    bool unir(int a, int b) {
        // Union por rango.
        // Retornar true si unio componentes distintas, false si ya estaban en la misma.
        // TODO: Implementar aquí
        return false;
    }

private:
    vector<int> padre;
    vector<int> rango;
};

int kruskalMST(int V, vector<AristaKruskal> aristas, vector<AristaKruskal>& mstOut) {
    // Ordenar aristas por peso ascendente.
    // Recorrer aristas usando UnionFind para seleccionar hasta V - 1 aristas sin ciclos,
    // guardandolas en mstOut, y retornar el peso total del MST.
    // TODO: Implementar aquí
    return 0;
}

// ============================================================================
// PARTE C: Prim (Voraz por Vertices)
// ============================================================================
using ParPesoNodo = pair<int, int>; // {peso, nodo}

int primMST(int V, const vector<vector<ParPesoNodo>>& adj, int inicio) {
    // Usar priority_queue<ParPesoNodo, vector<ParPesoNodo>, greater<ParPesoNodo>>
    // (o busqueda lineal de minimo en V - S), partiendo desde 'inicio'.
    // Retornar el costo total del MST.
    // TODO: Implementar aquí
    return 0;
}

// ============================================================================
// PRUEBAS AUTOMATIZADAS
// ============================================================================
void imprimirVector(const vector<int>& vec) {
    if (vec.empty()) {
        cout << "{} (vacio)";
        return;
    }
    for (int i = 0; i < (int)vec.size(); ++i) {
        if (i > 0) cout << " ";
        cout << vec[i];
    }
}

int main() {
    cout << "=== PRUEBA 1: Ordenamiento Topologico (Kahn) ===\n";
    {
        // DAG exacto de catedra: A=0, B=1, C=2, D=3, E=4
        // Aristas: 0->1, 0->2, 0->3, 1->2, 1->3, 2->3, 3->4
        int V = 5;
        vector<vector<int>> adj(V);
        adj[0].push_back(1);
        adj[0].push_back(2);
        adj[0].push_back(3);
        adj[1].push_back(2);
        adj[1].push_back(3);
        adj[2].push_back(3);
        adj[3].push_back(4);

        vector<int> orden = ordenTopologicoKahn(V, adj);
        vector<int> esperado = {0, 1, 2, 3, 4};

        cout << "DAG de catedra: [ESPERADO: 0 1 2 3 4] | [OBTENIDO: ";
        imprimirVector(orden);
        cout << "]" << (orden == esperado ? " -> OK" : " -> FALLO") << "\n";

        // Digrafo con ciclo: 0->1, 1->2, 2->0
        vector<vector<int>> adjCiclo(3);
        adjCiclo[0].push_back(1);
        adjCiclo[1].push_back(2);
        adjCiclo[2].push_back(0);

        vector<int> ordenCiclo = ordenTopologicoKahn(3, adjCiclo);
        cout << "Digrafo con ciclo: [ESPERADO: {} (vacio)] | [OBTENIDO: ";
        imprimirVector(ordenCiclo);
        cout << "]" << (ordenCiclo.empty() ? " -> OK" : " -> FALLO") << "\n";
    }

    cout << "\n=== PRUEBA 2: Kruskal MST ===\n";
    {
        // Grafo exacto de clase: A=0, B=1, C=2, D=3
        int V = 4;
        vector<AristaKruskal> aristas = {
            {0, 1, 1},
            {1, 2, 2},
            {0, 2, 3},
            {1, 3, 4},
            {2, 3, 5}
        };
        vector<AristaKruskal> mstOut;
        int costo = kruskalMST(V, aristas, mstOut);

        cout << "Aristas en MST: [ESPERADO: 3] | [OBTENIDO: " << mstOut.size() << "]"
             << (mstOut.size() == 3 ? " -> OK" : " -> FALLO") << "\n";
        cout << "Costo total MST: [ESPERADO: 7] | [OBTENIDO: " << costo << "]"
             << (costo == 7 ? " -> OK" : " -> FALLO") << "\n";
    }

    cout << "\n=== PRUEBA 3: Prim MST ===\n";
    {
        // Grafo exacto de clase: nodos 0..5
        int V = 6;
        vector<vector<ParPesoNodo>> adj(V);
        auto agregarNoDirigida = [&](int u, int v, int peso) {
            adj[u].push_back({peso, v});
            adj[v].push_back({peso, u});
        };

        agregarNoDirigida(0, 1, 6);
        agregarNoDirigida(0, 2, 1);
        agregarNoDirigida(0, 3, 5);
        agregarNoDirigida(1, 2, 5);
        agregarNoDirigida(1, 4, 3);
        agregarNoDirigida(2, 3, 5);
        agregarNoDirigida(2, 4, 6);
        agregarNoDirigida(2, 5, 4);
        agregarNoDirigida(3, 5, 2);
        agregarNoDirigida(4, 5, 5);

        int costoPrim = primMST(V, adj, 0);
        cout << "Costo total Prim MST (inicio 0): [ESPERADO: 15] | [OBTENIDO: " << costoPrim << "]"
             << (costoPrim == 15 ? " -> OK" : " -> FALLO") << "\n";
    }

    return 0;
}
