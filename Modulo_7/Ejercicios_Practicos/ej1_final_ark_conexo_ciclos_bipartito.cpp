#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// ============================================================================
// PARTE A: Clase GrafoARK (Modelo Examen Final ARK-Systems)
// ============================================================================
// Reglas del examen:
// - Si N == 0, el grafo se considera conexo (true) y sin ciclo (false).
// - En tieneCiclo(), debe iterar sobre todos los nodos 0..N-1 para detectar
//   ciclos incluso en grafos disconexos.
class GrafoARK {
public:
    GrafoARK(int n) : N(n), adj(n) {}

    void agregarArista(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool esConexo();    // TODO: Implementar con BFS usando queue<int>
    bool tieneCiclo();  // TODO: Implementar con DFS recursivo recorriendo TODAS las componentes

private:
    int N;
    vector<vector<int>> adj;
    bool dfsCiclo(int u, int padre, vector<bool>& vis); // TODO: Controlar v != padre
};

bool GrafoARK::esConexo() {
    // Regla del examen: si N == 0, se considera conexo (retornar true).
    // Usar BFS con queue<int> desde el nodo 0 y verificar si todos los N nodos fueron visitados.
    // TODO: Implementar aquí
    return false;
}

bool GrafoARK::dfsCiclo(int u, int padre, vector<bool>& vis) {
    // Marcar u como visitado y recorrer vecinos v en adj[u].
    // Si v no esta visitado, llamar recursivamente a dfsCiclo(v, u, vis).
    // Si v ya esta visitado y v != padre, hay un ciclo (retornar true).
    // TODO: Implementar aquí
    return false;
}

bool GrafoARK::tieneCiclo() {
    // Regla del examen: si N == 0, se considera sin ciclo (retornar false).
    // Iterar sobre todos los nodos 0..N-1 para detectar ciclos en todas las componentes.
    // TODO: Implementar aquí
    return false;
}

// ============================================================================
// PARTE B: Clase GrafoBipartito (Modelo Parcial/Final FCEFyN)
// ============================================================================
class GrafoBipartito {
public:
    GrafoBipartito(int vertices) : V(vertices), adj(vertices) {}

    void agregarArista(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool esBipartito();

private:
    int V;
    vector<vector<int>> adj;
    bool esBipartitoRec(int u, int colorActual, vector<int>& colores);
};

bool GrafoBipartito::esBipartitoRec(int u, int colorActual, vector<int>& colores) {
    // Asignar colorActual (0 o 1) al vertice u.
    // Para cada vecino v:
    // - Si no esta coloreado (colores[v] == -1), intentar colorearlo con 1 - colorActual.
    // - Si ya tiene el mismo color (colores[v] == colorActual), retornar false.
    // TODO: Implementar aquí
    return false;
}

bool GrafoBipartito::esBipartito() {
    // Inicializar vector<int> colores(V, -1) (o int colores[V] en -1).
    // Llamar a esBipartitoRec para cada vertice no coloreado (para cubrir grafos disconexos).
    // TODO: Implementar aquí
    return false;
}

// ============================================================================
// PRUEBAS AUTOMATIZADAS
// ============================================================================
void ejecutarPruebaARK(int id, const string& desc, GrafoARK& g, const string& esperado) {
    string conexoStr = g.esConexo() ? "C" : "NC";
    string cicloStr = g.tieneCiclo() ? "CIC" : "NCIC";
    string obtenido = conexoStr + " " + cicloStr;

    cout << "Prueba A" << id << " (" << desc << "): "
         << "[ESPERADO: " << esperado << "] | [OBTENIDO: " << obtenido << "]"
         << (obtenido == esperado ? " -> OK" : " -> FALLO") << "\n";
}

void ejecutarPruebaBipartito(int id, const string& desc, GrafoBipartito& g, bool esperado) {
    bool obtenido = g.esBipartito();
    cout << "Prueba B" << id << " (" << desc << "): "
         << "[ESPERADO: " << (esperado ? "true" : "false") << "] | "
         << "[OBTENIDO: " << (obtenido ? "true" : "false") << "]"
         << (obtenido == esperado ? " -> OK" : " -> FALLO") << "\n";
}

int main() {
    cout << "=== PARTE A: GrafoARK (Final ARK-Systems) ===\n";

    // 1. N=0 -> Esperado: C NCIC
    {
        GrafoARK g(0);
        ejecutarPruebaARK(1, "N=0 (grafo vacio)", g, "C NCIC");
    }

    // 2. N=4, (0,1),(1,2),(2,3) -> Esperado: C NCIC
    {
        GrafoARK g(4);
        g.agregarArista(0, 1);
        g.agregarArista(1, 2);
        g.agregarArista(2, 3);
        ejecutarPruebaARK(2, "N=4 arbol lineal", g, "C NCIC");
    }

    // 3. N=4, (0,1),(1,2),(2,0),(2,3) -> Esperado: C CIC
    {
        GrafoARK g(4);
        g.agregarArista(0, 1);
        g.agregarArista(1, 2);
        g.agregarArista(2, 0);
        g.agregarArista(2, 3);
        ejecutarPruebaARK(3, "N=4 conexo con triangulo", g, "C CIC");
    }

    // 4. N=5, (0,1),(2,3) -> Esperado: NC NCIC
    {
        GrafoARK g(5);
        g.agregarArista(0, 1);
        g.agregarArista(2, 3);
        ejecutarPruebaARK(4, "N=5 disconexo sin ciclos", g, "NC NCIC");
    }

    // 5. N=6, (0,1),(1,2),(2,3),(3,1),(3,4),(4,5) -> Esperado: C CIC
    {
        GrafoARK g(6);
        g.agregarArista(0, 1);
        g.agregarArista(1, 2);
        g.agregarArista(2, 3);
        g.agregarArista(3, 1);
        g.agregarArista(3, 4);
        g.agregarArista(4, 5);
        ejecutarPruebaARK(5, "N=6 conexo con ciclo", g, "C CIC");
    }

    // 6. N=5 disconexo con ciclo en la 2da componente: (0,1) y triangulo (2,3),(3,4),(4,2) -> Esperado: NC CIC
    {
        GrafoARK g(5);
        g.agregarArista(0, 1);
        g.agregarArista(2, 3);
        g.agregarArista(3, 4);
        g.agregarArista(4, 2);
        ejecutarPruebaARK(6, "N=5 disconexo con ciclo en 2da comp.", g, "NC CIC");
    }

    cout << "\n=== PARTE B: GrafoBipartito (Modelo Parcial/Final FCEFyN) ===\n";

    // 1. Grafo bipartito cuadrado 0-1-2-3-0 -> Esperado: true
    {
        GrafoBipartito g(4);
        g.agregarArista(0, 1);
        g.agregarArista(1, 2);
        g.agregarArista(2, 3);
        g.agregarArista(3, 0);
        ejecutarPruebaBipartito(1, "Cuadrado 0-1-2-3-0 (ciclo par)", g, true);
    }

    // 2. Triangulo 0-1-2-0 -> Esperado: false
    {
        GrafoBipartito g(3);
        g.agregarArista(0, 1);
        g.agregarArista(1, 2);
        g.agregarArista(2, 0);
        ejecutarPruebaBipartito(2, "Triangulo 0-1-2-0 (ciclo impar)", g, false);
    }

    // 3. Grafo disconexo con arbol (0-1) y ciclo impar (2-3-4-2) -> Esperado: false
    {
        GrafoBipartito g(5);
        g.agregarArista(0, 1);
        g.agregarArista(2, 3);
        g.agregarArista(3, 4);
        g.agregarArista(4, 2);
        ejecutarPruebaBipartito(3, "Disconexo: arbol (0-1) + ciclo impar (2-3-4-2)", g, false);
    }

    return 0;
}
