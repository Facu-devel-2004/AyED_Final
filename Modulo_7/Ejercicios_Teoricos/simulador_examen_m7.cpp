#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Pregunta {
    int numero;
    string tema;
    string enunciado;
    vector<string> opciones;
    char correcta;
    string explicacion;
};

string recortarEspacios(const string& texto) {
    size_t inicio = 0;
    while (inicio < texto.size() &&
           isspace(static_cast<unsigned char>(texto[inicio]))) {
        ++inicio;
    }

    size_t fin = texto.size();
    while (fin > inicio &&
           isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        --fin;
    }

    return texto.substr(inicio, fin - inicio);
}

char leerRespuesta() {
    string linea;
    while (true) {
        cout << "Tu respuesta (a/b/c/d): ";
        if (!getline(cin, linea)) {
            return '\0';
        }

        string limpia = recortarEspacios(linea);
        if (limpia.size() == 1) {
            char opcion = static_cast<char>(
                tolower(static_cast<unsigned char>(limpia[0])));
            if (opcion >= 'a' && opcion <= 'd') {
                return opcion;
            }
        }

        cout << "Entrada inválida. Por favor, ingresá una única letra: a, b, c o d.\n";
    }
}

vector<Pregunta> construirCuestionario() {
    vector<Pregunta> preguntas;
    preguntas.reserve(10);

    preguntas.push_back({
        1,
        "Modelo Parcial 2 FCEFyN",
        "¿Cuáles son los dos componentes fundamentales que definen formalmente una estructura de grafo G = (V, E)?",
        {
            "Cabeza y Cola.",
            "Niveles y Hojas.",
            "Vértices (o Nodos) y Aristas (o Arcos).",
            "Claves y Valores."
        },
        'c',
        "Formalmente un grafo se define como G = (V, E), donde V es el conjunto de vértices (o nodos) y E es el conjunto de aristas (o arcos en dígrafos) que conectan pares de vértices."
    });

    preguntas.push_back({
        2,
        "Representación en Memoria",
        "Si se modela una red logística muy dispersa (|E| << |V|^2) con miles de depósitos y se necesita iterar frecuentemente sobre los vecinos de cada nodo, ¿qué representación es la más eficiente en memoria y recorrido, y cuál es su costo espacial?",
        {
            "Lista de Adyacencia, con complejidad espacial O(|V| + |E|).",
            "Matriz de Adyacencia, con complejidad espacial O(|V|^2).",
            "Lista simplemente enlazada global de aristas, con complejidad espacial O(|V|^2).",
            "Pila estática de vértices adyacentes, con complejidad espacial O(|V|)."
        },
        'a',
        "En grafos dispersos (|E| << |V|^2), la Lista de Adyacencia almacena solo las aristas existentes en O(|V| + |E|) y permite recorrer los vecinos de u en O(grado(u)), evitando el costo espacial O(|V|^2) y el recorrido O(|V|) por nodo de la matriz."
    });

    preguntas.push_back({
        3,
        "BFS — Camino Mínimo No Ponderado",
        "En un grafo no ponderado (todas las aristas tienen costo 1), ¿qué algoritmo garantiza encontrar el camino con la menor cantidad de aristas desde un origen s hacia cualquier otro nodo alcanzable y qué estructura auxiliar utiliza?",
        {
            "DFS (Búsqueda en Profundidad) con una pila LIFO.",
            "Algoritmo de Prim con conjuntos disjuntos (Union-Find).",
            "Algoritmo de Kahn con vector de grados de entrada.",
            "BFS (Búsqueda en Anchura) con una cola FIFO."
        },
        'd',
        "BFS explora el grafo por capas crecientes de distancia desde el origen s gracias a la cola FIFO; la primera vez que descubre un vértice garantiza haber llegado mediante la menor cantidad de aristas."
    });

    preguntas.push_back({
        4,
        "Detección de Ciclos en No Dirigidos",
        "Al aplicar DFS recursivo para detectar si un grafo no dirigido tiene al menos un ciclo (dfsCiclo(u, padre, vis)), ¿qué condición exacta confirma la existencia de un ciclo al inspeccionar un vecino v de u?",
        {
            "vis[v] == true && v == padre",
            "vis[v] == true && v != padre",
            "adj[u].empty()",
            "grado(u) > 2"
        },
        'b',
        "En grafos no dirigidos cada arista (u, v) aparece en ambas direcciones; volver al padre inmediato no forma ciclo. Un ciclo se confirma cuando se alcanza un vecino v ya visitado distinto del padre (arista de retroceso)."
    });

    preguntas.push_back({
        5,
        "DAGs y Ordenamiento Topológico",
        "¿Cuál es la condición indispensable para que un grafo dirigido admita un Ordenamiento Topológico válido (por ejemplo, mediante el algoritmo de Kahn)?",
        {
            "Debe ser no dirigido y conexo.",
            "Debe tener pesos no negativos en todas sus aristas.",
            "Debe ser un Grafo Dirigido Acíclico (DAG).",
            "Todos sus vértices deben tener grado par."
        },
        'c',
        "Un ordenamiento topológico exige que para toda arista dirigida u -> v, u preceda a v. La existencia de cualquier ciclo dirigido crea una dependencia circular imposible de ordenar linealmente, por lo que solo existe en DAGs."
    });

    preguntas.push_back({
        6,
        "Árbol de Expansión Mínima — Kruskal",
        "¿Qué estructura de datos auxiliar utiliza el algoritmo de Kruskal para comprobar eficientemente en tiempo casi constante si agregar una arista (u, v) formaría un ciclo?",
        {
            "Conjuntos Disjuntos (Union-Find).",
            "Cola FIFO.",
            "Tabla Hash abierta.",
            "Matriz de distancias."
        },
        'a',
        "Kruskal evalúa las aristas ordenadas por peso creciente y utiliza Conjuntos Disjuntos (Union-Find con compresión de caminos y unión por rango) para verificar en tiempo casi constante si find(u) != find(v) antes de unir sus componentes."
    });

    preguntas.push_back({
        7,
        "Restricción de Dijkstra",
        "¿En cuál de las siguientes situaciones el algoritmo de Dijkstra NO garantiza encontrar el camino más corto correcto?",
        {
            "Cuando el grafo es dirigido.",
            "Cuando el grafo contiene aristas con pesos negativos.",
            "Cuando el grafo tiene ciclos de peso positivo.",
            "Cuando el grafo se representa con listas de adyacencia."
        },
        'b',
        "Dijkstra es un algoritmo voraz que fija como definitiva la distancia del nodo no visitado con menor d[u]. Si existen aristas con pesos negativos, un camino posterior podría reducir una distancia ya fijada, invalidando esa invariante."
    });

    preguntas.push_back({
        8,
        "Bellman-Ford vs. Floyd-Warshall",
        "¿Qué algoritmo resuelve el problema de caminos mínimos entre todos los pares de vértices mediante Programación Dinámica en O(|V|^3) tiempo y O(|V|^2) espacio?",
        {
            "Dijkstra.",
            "Bellman-Ford.",
            "Prim.",
            "Floyd-Warshall."
        },
        'd',
        "Floyd-Warshall aplica Programación Dinámica sobre una matriz de distancias |V| x |V| con tres bucles anidados (k en el ciclo externo, luego i y j), calculando los caminos mínimos entre todos los pares en O(|V|^3) tiempo y O(|V|^2) espacio."
    });

    preguntas.push_back({
        9,
        "Euler vs. Hamilton",
        "Respecto a un grafo no dirigido conexo, ¿cuál de las siguientes afirmaciones sobre circuitos eulerianos y ciclos hamiltonianos es VERDADERA?",
        {
            "Un circuito euleriano recorre cada vértice exactamente una vez y determinar su existencia es NP-Completo; un ciclo hamiltoniano existe si y solo si todos los vértices tienen grado par.",
            "Un circuito euleriano existe únicamente en grafos completos, mientras que todo grafo conexo con todos sus vértices de grado par tiene necesariamente un ciclo hamiltoniano.",
            "Un circuito euleriano recorre cada arista exactamente una vez y existe si y solo si todos los vértices tienen grado par; determinar si existe un ciclo hamiltoniano es un problema NP-Completo.",
            "Tanto la existencia de un circuito euleriano como la de un ciclo hamiltoniano pueden decidirse en tiempo lineal O(|V| + |E|) verificando únicamente los grados de los vértices."
        },
        'c',
        "Un circuito euleriano recorre cada arista una única vez y, en grafos no dirigidos conexos, existe si y solo si todos los vértices tienen grado par (criterio local en tiempo polinomial). Decidir si existe un ciclo hamiltoniano (visitar cada vértice una vez) es NP-Completo."
    });

    preguntas.push_back({
        10,
        "Aproximación del TSP",
        "Para que la heurística MST + DFS (2-aproximación) sobre el Problema del Viajante garantice una solución de costo a lo sumo el doble del óptimo en tiempo O(n^2), ¿qué propiedad deben satisfacer las distancias entre ciudades?",
        {
            "Pesos todos iguales en todas las aristas.",
            "Desigualdad triangular.",
            "Grafo bipartito.",
            "Ausencia de ciclos en el grafo de distancias."
        },
        'b',
        "La 2-aproximación construye un MST y toma atajos sobre el recorrido DFS en preorden para no repetir vértices. La desigualdad triangular (d(u, w) <= d(u, v) + d(v, w)) garantiza que los atajos nunca aumentan el costo, asegurando Costo <= 2 * Costo(MST) <= 2 * Optimo."
    });

    return preguntas;
}

int main() {
    vector<Pregunta> preguntas = construirCuestionario();
    vector<char> respuestasUsuario(preguntas.size(), '\0');

    cout << "====================================================================\n";
    cout << "   SIMULADOR DE EXAMEN FINAL LIBRE - AyED (FCEFyN - UNC)\n";
    cout << "   Módulo 7: Teoría y Algoritmos de Grafos\n";
    cout << "====================================================================\n";
    cout << "Instrucciones:\n";
    cout << " - Respondé las 10 preguntas ingresando a, b, c o d.\n";
    cout << " - No se mostrará si acertaste hasta finalizar el intento.\n";
    cout << " - Puntaje mínimo de aprobación: 60 / 100 (6.00 / 10.00).\n";
    cout << "====================================================================\n\n";

    for (size_t i = 0; i < preguntas.size(); ++i) {
        const Pregunta& p = preguntas[i];
        cout << "--------------------------------------------------------------------\n";
        cout << "Pregunta " << p.numero << " de " << preguntas.size()
             << " [" << p.tema << "]\n";
        cout << "--------------------------------------------------------------------\n";
        cout << p.enunciado << "\n\n";

        for (size_t j = 0; j < p.opciones.size(); ++j) {
            char letra = static_cast<char>('a' + j);
            cout << "  " << letra << ") " << p.opciones[j] << "\n";
        }
        cout << "\n";

        char respuesta = leerRespuesta();
        if (respuesta == '\0') {
            cout << "\nEntrada finalizada prematuramente. Intento cancelado.\n";
            return 1;
        }
        respuestasUsuario[i] = respuesta;
        cout << "\n";
    }

    int aciertos = 0;
    for (size_t i = 0; i < preguntas.size(); ++i) {
        if (respuestasUsuario[i] == preguntas[i].correcta) {
            ++aciertos;
        }
    }

    int puntajeSobre100 = aciertos * 10;
    double calificacionSobre10 = static_cast<double>(puntajeSobre100) / 10.0;
    bool aprobado = (puntajeSobre100 >= 60);

    cout << "====================================================================\n";
    cout << "             REVISIÓN DEL INTENTO - FCEFyN VIRTUAL\n";
    cout << "====================================================================\n";
    cout << "Respuestas correctas : " << aciertos << " / " << preguntas.size() << "\n";
    cout << "Puntaje total        : " << puntajeSobre100 << " / 100\n";
    cout << "Calificación         : " << fixed << setprecision(2)
         << calificacionSobre10 << " / 10.00\n";
    cout << "Estado               : " << (aprobado ? "APROBADO" : "DESAPROBADO") << "\n";
    cout << "====================================================================\n\n";

    for (size_t i = 0; i < preguntas.size(); ++i) {
        const Pregunta& p = preguntas[i];
        char elegida = respuestasUsuario[i];
        bool esCorrecta = (elegida == p.correcta);

        size_t idxElegida = static_cast<size_t>(elegida - 'a');
        size_t idxCorrecta = static_cast<size_t>(p.correcta - 'a');

        cout << "Pregunta " << p.numero << " [" << p.tema << "] - "
             << (esCorrecta ? "[CORRECTA]" : "[INCORRECTA]") << "\n";
        cout << "  Enunciado          : " << p.enunciado << "\n";
        cout << "  Tu respuesta       : " << elegida << ") "
             << p.opciones[idxElegida] << "\n";
        cout << "  Respuesta correcta : " << p.correcta << ") "
             << p.opciones[idxCorrecta] << "\n";
        cout << "  Explicación        : " << p.explicacion << "\n";
        cout << "--------------------------------------------------------------------\n";
    }

    return 0;
}
