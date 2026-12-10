#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <utility>

using namespace std;

// ============================================================================
// CONSTANTES Y TIPOS COMUNES
// ============================================================================
const int INF = numeric_limits<int>::max();
using AristaP = pair<int, int>; // {destino, peso}
using GrafoPonderado = vector<vector<AristaP>>;

// ============================================================================
// PARTE A: Dijkstra + Reconstruccion de Camino
// ============================================================================
vector<int> dijkstra(int origen, const GrafoPonderado& adj, vector<int>& padre) {
    // Usar priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>
    // con pares {distancia, nodo}.
    // Inicializar dist(N, INF) y padre(N, -1), y aplicar relajacion de aristas.
    // TODO: Implementar aquí
    return {};
}

vector<int> reconstruirCamino(int origen, int destino, const vector<int>& padre) {
    // Reconstruir la secuencia de vertices desde 'origen' hasta 'destino' usando 'padre'.
    // Retornar {} si 'destino' es inalcanzable desde 'origen'.
    // TODO: Implementar aquí
    return {};
}

// ============================================================================
// PARTE B: Aplicacion de Examen (Ruta Minima con 2 Paradas en Cualquier Orden)
// ============================================================================
int sumarDistancias(int d1, int d2, int d3) {
    if (d1 == INF || d2 == INF || d3 == INF) {
        return INF;
    }
    long long suma = (long long)d1 + d2 + d3;
    if (suma >= INF) {
        return INF;
    }
    return (int)suma;
}

int resolverParadasCualquierOrden(int origen, int destino, int p1, int p2, const GrafoPonderado& adj) {
    // Comparar el costo de:
    //   Ruta 1: origen -> p1 -> p2 -> destino
    //   Ruta 2: origen -> p2 -> p1 -> destino
    // Usar sumarDistancias(...) y retornar el minimo (o INF si ambas son imposibles).
    // TODO: Implementar aquí
    return -1;
}

// ============================================================================
// PARTE C: Floyd-Warshall (Todos a Todos en O(V^3))
// ============================================================================
void floydWarshall(int V, vector<vector<int>>& D) {
    // Usar el bucle k externo (vertice intermedio), luego i, luego j.
    // Proteger D[i][k] != INF && D[k][j] != INF antes de sumar para evitar overflow.
    // TODO: Implementar aquí
}

// ============================================================================
// PRUEBAS AUTOMATIZADAS
// ============================================================================
void imprimirDistancia(int d) {
    if (d == INF) cout << "INF";
    else cout << d;
}

void imprimirCamino(const vector<int>& camino) {
    if (camino.empty()) {
        cout << "{} (vacio)";
        return;
    }
    for (int i = 0; i < (int)camino.size(); ++i) {
        if (i > 0) cout << " -> ";
        cout << camino[i];
    }
}

int main() {
    cout << "=== PRUEBA 1: Dijkstra + Reconstruccion de Camino ===\n";
    // Traza exacta de catedra: nodos 0..4, origen 0
    GrafoPonderado g1(5);
    g1[0].push_back({1, 10});
    g1[0].push_back({3, 30});
    g1[0].push_back({4, 100});
    g1[1].push_back({2, 50});
    g1[3].push_back({2, 20});
    g1[3].push_back({4, 60});
    g1[2].push_back({4, 10});

    {
        vector<int> padre;
        vector<int> dist = dijkstra(0, g1, padre);
        vector<int> esperadoDist = {0, 10, 50, 30, 60};

        cout << "Distancias desde 0: [ESPERADO: 0 10 50 30 60] | [OBTENIDO: ";
        if (dist.empty()) {
            cout << "{} (vacio)";
        } else {
            for (int i = 0; i < (int)dist.size(); ++i) {
                if (i > 0) cout << " ";
                imprimirDistancia(dist[i]);
            }
        }
        cout << "]" << (dist == esperadoDist ? " -> OK" : " -> FALLO") << "\n";

        vector<int> camino = reconstruirCamino(0, 4, padre);
        vector<int> esperadoCamino = {0, 3, 2, 4};

        cout << "Camino 0 -> 4: [ESPERADO: 0 -> 3 -> 2 -> 4] | [OBTENIDO: ";
        imprimirCamino(camino);
        cout << "]" << (camino == esperadoCamino ? " -> OK" : " -> FALLO") << "\n";
    }

    cout << "\n=== PRUEBA 2: Ruta Minima con 2 Paradas en Cualquier Orden ===\n";
    {
        GrafoPonderado g2(5);
        auto agregarNoDirigida = [&](GrafoPonderado& g, int u, int v, int w) {
            g[u].push_back({v, w});
            g[v].push_back({u, w});
        };

        agregarNoDirigida(g2, 0, 1, 4);
        agregarNoDirigida(g2, 1, 2, 3);
        agregarNoDirigida(g2, 2, 4, 5);
        agregarNoDirigida(g2, 0, 3, 2);
        agregarNoDirigida(g2, 3, 1, 1);
        agregarNoDirigida(g2, 3, 4, 10);

        int costoParadas = resolverParadasCualquierOrden(0, 4, 2, 3, g2);
        cout << "Ruta 0 -> {2,3} -> 4: [ESPERADO: 11] | [OBTENIDO: ";
        imprimirDistancia(costoParadas);
        cout << "]" << (costoParadas == 11 ? " -> OK" : " -> FALLO") << "\n";

        // Caso con destino desconectado (nodo 5 aislado)
        GrafoPonderado g2Desc(6);
        agregarNoDirigida(g2Desc, 0, 1, 4);
        agregarNoDirigida(g2Desc, 1, 2, 3);
        agregarNoDirigida(g2Desc, 2, 4, 5);
        agregarNoDirigida(g2Desc, 0, 3, 2);
        agregarNoDirigida(g2Desc, 3, 1, 1);
        agregarNoDirigida(g2Desc, 3, 4, 10);

        int costoInalc = resolverParadasCualquierOrden(0, 5, 2, 3, g2Desc);
        cout << "Ruta con destino desconectado: [ESPERADO: INF] | [OBTENIDO: ";
        imprimirDistancia(costoInalc);
        cout << "]" << (costoInalc == INF ? " -> OK" : " -> FALLO") << "\n";
    }

    cout << "\n=== PRUEBA 3: Floyd-Warshall (sobre grafo de Prueba 1) ===\n";
    {
        int V = 5;
        vector<vector<int>> D(V, vector<int>(V, INF));
        for (int i = 0; i < V; ++i) {
            D[i][i] = 0;
            for (int j = 0; j < (int)g1[i].size(); ++j) {
                int v = g1[i][j].first;
                int w = g1[i][j].second;
                if (w < D[i][v]) D[i][v] = w;
            }
        }

        floydWarshall(V, D);

        cout << "D[0][4]: [ESPERADO: 60]  | [OBTENIDO: ";
        imprimirDistancia(D[0][4]);
        cout << "]" << (D[0][4] == 60 ? " -> OK" : " -> FALLO") << "\n";

        cout << "D[0][2]: [ESPERADO: 50]  | [OBTENIDO: ";
        imprimirDistancia(D[0][2]);
        cout << "]" << (D[0][2] == 50 ? " -> OK" : " -> FALLO") << "\n";

        cout << "D[3][4]: [ESPERADO: 30]  | [OBTENIDO: ";
        imprimirDistancia(D[3][4]);
        cout << "]" << (D[3][4] == 30 ? " -> OK" : " -> FALLO") << "\n";

        cout << "D[4][0]: [ESPERADO: INF] | [OBTENIDO: ";
        imprimirDistancia(D[4][0]);
        cout << "]" << (D[4][0] == INF ? " -> OK" : " -> FALLO") << "\n";
    }

    return 0;
}
