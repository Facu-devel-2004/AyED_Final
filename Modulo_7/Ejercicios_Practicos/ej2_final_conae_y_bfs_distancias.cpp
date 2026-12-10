#include <iostream>
#include <map>
#include <vector>
#include <list>
#include <string>
#include <set>
#include <queue>
#include <utility>

using namespace std;

// ============================================================================
// PARTE A: RedDeSensores (Modelo Examen Final CONAE-Marte)
// ============================================================================
class RedDeSensores {
public:
    void agregarConexion(const string& a, const string& b) {
        // Agregar conexion bidireccional (en ambos sentidos) en grafo.
        // TODO: Implementar aquí
    }

    bool estanConectados(const string& a, const string& b) {
        // Verificar grafo.find(a) == grafo.end() antes de consultar los vecinos de 'a'.
        // TODO: Implementar aquí
        return false;
    }

    int alcanzablesDesde(const string& inicio) {
        // Usar set<string> visitados y llamar a dfs(inicio, visitados).
        // Retornar la cantidad de nodos alcanzables (visitados.size()).
        // TODO: Implementar aquí
        return 0;
    }

private:
    map<string, vector<string>> grafo;

    void dfs(const string& actual, set<string>& visitados) {
        // Insertar 'actual' en visitados.
        // Si 'actual' no esta en grafo, solo queda insertado en visitados y retorna.
        // Recorrer vecinos y llamar recursivamente si no fueron visitados.
        // TODO: Implementar aquí
    }
};

// ============================================================================
// PARTE B: GrafoDistanciaBFS (Modelo Parcial 2 FCEFyN)
// ============================================================================
class GrafoDistanciaBFS {
public:
    GrafoDistanciaBFS(int vertices) : V(vertices) {
        adj = new list<int>[V];
    }

    ~GrafoDistanciaBFS() {
        delete[] adj;
    }

    void agregarArista(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int distanciaMinima(int origen, int destino) {
        // Usar BFS con queue<int> y vector<int> dist(V, -1).
        // Validar rangos de vertices (retornar -1 si origen o destino son invalidos).
        // Retornar 0 si origen == destino, o -1 si destino es inalcanzable.
        // TODO: Implementar aquí
        return -1;
    }

private:
    int V;
    list<int>* adj;
};

// ============================================================================
// PARTE C: Saltos Minimos de un Caballo (BFS en Grilla 2D)
// ============================================================================
struct Estado {
    int x;
    int y;
    int dist;
};

int saltosMinimosCaballo(int N, pair<int, int> inicio, pair<int, int> fin) {
    // Usar los 8 movimientos del caballo:
    // int dx[] = {-2, -1, 1, 2, 2, 1, -1, -2};
    // int dy[] = {-1, -2, -2, -1, 1, 2, 2, 1};
    // Usar queue<Estado> y vector<vector<bool>> visitado(N, vector<bool>(N, false)).
    // TODO: Implementar aquí
    return -1;
}

// ============================================================================
// PRUEBAS AUTOMATIZADAS
// ============================================================================
void verificarBool(const string& nombre, bool obtenido, bool esperado) {
    cout << nombre << ": [ESPERADO: " << (esperado ? "true" : "false")
         << "] | [OBTENIDO: " << (obtenido ? "true" : "false") << "]"
         << (obtenido == esperado ? " -> OK" : " -> FALLO") << "\n";
}

void verificarInt(const string& nombre, int obtenido, int esperado) {
    cout << nombre << ": [ESPERADO: " << esperado
         << "] | [OBTENIDO: " << obtenido << "]"
         << (obtenido == esperado ? " -> OK" : " -> FALLO") << "\n";
}

int main() {
    cout << "=== PARTE A: RedDeSensores (Final CONAE-Marte) ===\n";
    {
        RedDeSensores red;
        red.agregarConexion("A", "B");
        verificarBool("estanConectados(\"A\", \"B\")", red.estanConectados("A", "B"), true);
        verificarBool("estanConectados(\"A\", \"C\")", red.estanConectados("A", "C"), false);

        red.agregarConexion("M1", "M2");
        verificarBool("estanConectados(\"M2\", \"M1\") (bidireccional)", red.estanConectados("M2", "M1"), true);

        red.agregarConexion("CPU", "Sensor1");
        red.agregarConexion("Sensor1", "Sensor2");
        red.agregarConexion("Sensor2", "Actuador");
        red.agregarConexion("X", "Y");

        verificarInt("alcanzablesDesde(\"CPU\")", red.alcanzablesDesde("CPU"), 4);
        verificarInt("alcanzablesDesde(\"X\")", red.alcanzablesDesde("X"), 2);
        verificarInt("alcanzablesDesde(\"Desconocido\")", red.alcanzablesDesde("Desconocido"), 1);
    }

    cout << "\n=== PARTE B: GrafoDistanciaBFS (Parcial 2 FCEFyN) ===\n";
    {
        GrafoDistanciaBFS g(7);
        g.agregarArista(0, 1);
        g.agregarArista(1, 2);
        g.agregarArista(2, 3);
        g.agregarArista(4, 5);
        g.agregarArista(1, 4);
        // Nodo 6 queda aislado

        verificarInt("distanciaMinima(0, 0)", g.distanciaMinima(0, 0), 0);
        verificarInt("distanciaMinima(0, 3)", g.distanciaMinima(0, 3), 3);
        verificarInt("distanciaMinima(0, 5)", g.distanciaMinima(0, 5), 3);
        verificarInt("distanciaMinima(0, 6) (aislado)", g.distanciaMinima(0, 6), -1);
        verificarInt("distanciaMinima(0, 99) (fuera de rango)", g.distanciaMinima(0, 99), -1);
    }

    cout << "\n=== PARTE C: Saltos Minimos de un Caballo (Grilla 8x8) ===\n";
    {
        verificarInt("Caballo (0,0) -> (0,0)", saltosMinimosCaballo(8, {0, 0}, {0, 0}), 0);
        verificarInt("Caballo (0,0) -> (1,2)", saltosMinimosCaballo(8, {0, 0}, {1, 2}), 1);
        verificarInt("Caballo (0,0) -> (7,7)", saltosMinimosCaballo(8, {0, 0}, {7, 7}), 6);
    }

    return 0;
}
