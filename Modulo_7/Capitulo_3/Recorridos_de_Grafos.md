# Recorridos de Grafos (BFS y DFS)

A diferencia de los arboles, los grafos pueden tener ciclos y multiples caminos entre dos nodos; por ello, todo recorrido exige mantener una estructura de nodos visitados (`vector<bool>` o `set<string>`) para procesar cada vertice una sola vez y evitar bucles infinitos.

## Busqueda en Anchura (BFS - Breadth-First Search)

Explora el grafo por capas o niveles de distancia desde un vertice origen s; primero visita los vecinos a 1 arista de distancia, luego los vecinos a 2 aristas, y asi sucesivamente.

- _Estructura Auxiliar:_
  Cola FIFO y arreglo visitado (o un vector de distancias dist(N, -1) que simultaneamente marca visitados y guarda la cantidad minima de aristas desde s).

- _Complejidad:_
  Tiempo O(|V| + |E|), espacio O(|V|).

```cpp
vector<int> bfsDistancias(int origen, const vector<vector<int>>& adj) {
  int n = adj.size();
  vector<int> dist(n, -1);    //Todos no estan visitados
  queue<int> q;

  dist[origen] = 0;
  q.push(origen);

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    for(int v : adj[u]){
      if(dist[v] == -1){
        dist[v] = dist[u] + 1;    //Distancia minima de arista.
        q.push(v);
      }
    }
  }
  return dist.
}

```

## Busqueda en Profundidad (DFS -- Depth-First Search)

Avanza a lo largo de cada rama tan profundo como sea posible hasta llegar a un vertice sin vecinos sin visitar, en el momento en el cual retrocede (backtraking) para explorar ramas alternativas.

- _Estructura Auxiliar:_
  Pila LIFO (pila de llamadas recursivas) o explicita (`stack<int>`), mas el vector visitado.

- _Complejidad (con lista de adyacencia):_
  Tiempo O(|V| + |E|), espacio O(|V|).

```cpp
void dfsRec(int u, const vector<vector<int>>& adj, vector<bool>& visitado){
  visitado[u] = true;
  cout << i << " ";

  //Solamente marco como visitado al grafo.
  for (int v : adj[u]) {
    if (!visitado[v]){
      dfsRec(v, adj, visitado);
    }
  }
}

//Para grafos disconexos: asegura recorrer todas las componentes conexas.
void dfsCompleto(const vector<vector<int>>& adj) {
  int n = adj.size();
  vector<bool> visitado(n, false);
  for (int u = 0; u < n; u++) {
    if (!visitado[u]){
      dfsRec(u, adj, visitado)
    }
  }
}

```

## Cuando elegir BFS vs. DFS

- _BFS:_
  - Camino mas corto en grafos no ponderados.
  - Exploracion de vecinidad / Grafor anchos y pocos profundos.

- _DFS:_
  - Deteccion de ciclos.
  - Componentes conexas / Existencia de camino legano.
  - Ordenamiento topologico en DAGs.
  - Grafos muy profundos y delgados.
