#include <algorithm>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 05 (Integrador Total) - EJERCICIO 3 (25 pts)
// Contexto: Cableado minimo con Kruskal (Union-Find) y navegacion en tablero
// 2D mediante BFS.
//
// Reglas formales:
// - costoMSTKruskal(V, aristas): devuelve el peso minimo del MST para conectar
//   los V vertices, 0 si V <= 1, o -1 si el grafo es disconexo. Debe soportar
//   pesos negativos.
// - saltosMinimosCaballo(N, inicio, fin): menor cantidad de saltos de caballo
//   en un tablero N x N (indices 0..N-1). Retorna -1 si alguna coordenada
//   esta fuera de rango o el destino es inalcanzable.
// ============================================================================

struct Arista {
    int u;
    int v;
    int peso;
};

int costoMSTKruskal(int V, vector<Arista> aristas) {
    // IMPLEMENTE AQUI
    (void)V;
    (void)aristas;
    return -1;
}

int saltosMinimosCaballo(int N, pair<int, int> inicio, pair<int, int> fin) {
    // IMPLEMENTE AQUI
    (void)N;
    (void)inicio;
    (void)fin;
    return -1;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(38) << nombre << " | "
         << setw(12) << esperado << " | "
         << setw(12) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

int main() {
    cout << "====================================================================================\n";
    cout << "  FINAL 05 (INTEGRADOR TOTAL) - P3: MST KRUSKAL Y CABALLO BFS 2D (25 PTS)\n";
    cout << "====================================================================================\n";
    cout << left << setw(38) << "[PRUEBA]" << " | "
         << setw(12) << "[ESPERADO]" << " | "
         << setw(12) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(84, '-') << "\n";

    int pasadas = 0;
    const int total = 8;

    // 1. MST clasico de 4 nodos (costo 7)
    {
        vector<Arista> ar = {{0, 2, 2}, {2, 3, 1}, {0, 1, 4}, {1, 3, 5}, {0, 3, 6}};
        int res = costoMSTKruskal(4, ar);
        bool ok = (res == 7);
        if (ok) ++pasadas;
        imprimirFila("1. Kruskal MST 4 nodos", "7", to_string(res), ok);
    }

    // 2. MST 6 nodos (costo 15)
    {
        vector<Arista> ar = {
            {0, 1, 2}, {1, 2, 4}, {2, 3, 3}, {3, 4, 1}, {4, 5, 5},
            {0, 5, 9}, {1, 4, 6}, {2, 5, 7}, {0, 3, 8}
        };
        int res = costoMSTKruskal(6, ar);
        bool ok = (res == 15);
        if (ok) ++pasadas;
        imprimirFila("2. Kruskal MST 6 nodos", "15", to_string(res), ok);
    }

    // 3. Grafo disconexo (-1)
    {
        vector<Arista> ar = {{0, 1, 3}, {1, 2, 2}, {3, 4, 4}};
        int res = costoMSTKruskal(5, ar);
        bool ok = (res == -1);
        if (ok) ++pasadas;
        imprimirFila("3. Kruskal disconexo", "-1", to_string(res), ok);
    }

    // 4. Grafo con pesos negativos
    {
        vector<Arista> ar = {{0, 1, -5}, {1, 2, 3}, {2, 3, -2}, {0, 3, 4}, {1, 3, 1}};
        int res = costoMSTKruskal(4, ar);
        bool ok = (res == -6);
        if (ok) ++pasadas;
        imprimirFila("4. Kruskal con pesos negativos", "-6", to_string(res), ok);
    }

    // 5. Caballo (0,0) -> (0,0)
    {
        int res = saltosMinimosCaballo(8, {0, 0}, {0, 0});
        bool ok = (res == 0);
        if (ok) ++pasadas;
        imprimirFila("5. Caballo 8x8 (0,0)->(0,0)", "0", to_string(res), ok);
    }

    // 6. Caballo (0,0) -> (1,2)
    {
        int res = saltosMinimosCaballo(8, {0, 0}, {1, 2});
        bool ok = (res == 1);
        if (ok) ++pasadas;
        imprimirFila("6. Caballo 8x8 (0,0)->(1,2)", "1", to_string(res), ok);
    }

    // 7. Caballo (0,0) -> (7,7) en 8x8
    {
        int res = saltosMinimosCaballo(8, {0, 0}, {7, 7});
        bool ok = (res == 6);
        if (ok) ++pasadas;
        imprimirFila("7. Caballo 8x8 (0,0)->(7,7)", "6", to_string(res), ok);
    }

    // 8. Tablero 2x2 destino inalcanzable (-1)
    {
        int res = saltosMinimosCaballo(2, {0, 0}, {1, 1});
        bool ok = (res == -1);
        if (ok) ++pasadas;
        imprimirFila("8. Caballo 2x2 inalcanzable", "-1", to_string(res), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 25.0 / total;
    cout << string(84, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
    cout << "====================================================================================\n";

    return 0;
}
