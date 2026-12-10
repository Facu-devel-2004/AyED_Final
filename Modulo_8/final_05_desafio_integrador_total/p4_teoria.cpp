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
            char c = static_cast<char>(
                tolower(static_cast<unsigned char>(limpia[0])));
            if (c >= 'a' && c <= 'd') {
                return c;
            }
        }
        cout << "Entrada invalida. Ingresa a, b, c o d.\n";
    }
}

vector<Pregunta> construirCuestionario() {
    vector<Pregunta> preguntas;
    preguntas.reserve(5);

    preguntas.push_back({
        1,
        "Operaciones de Conjuntos con Bitsets",
        "Dados dos bitset<8> que representan los conjuntos A = {1, 3, 5} y B = {3, 6}, ¿que expresion calcula la diferencia A - B y que conjunto resulta?",
        {
            "A | (~B) y resulta {1, 3, 5}.",
            "A ^ B y resulta {1, 5, 6}.",
            "A & (~B) y resulta {1, 5}.",
            "~(A & B) y resulta {0, 2, 4, 7}."
        },
        'c',
        "~B enciende los bits ausentes en B; al intersectar con A mediante A & (~B) quedan unicamente los elementos de A que no pertenecen a B: {1, 5}."
    });

    preguntas.push_back({
        2,
        "Arbol B vs. Arbol B+ en Bases de Datos",
        "¿Por que los motores de bases de datos eligen Arboles B+ en lugar de Arboles B clasicos para indices que resuelven frecuentemente consultas por rango?",
        {
            "Porque en un Arbol B+ todos los registros/punteros a datos residen en las hojas y estas se enlazan secuencialmente, permitiendo recorrer el rango de forma lineal tras hallar el limite inferior.",
            "Porque un Arbol B+ solo admite dos hijos por nodo y elimina la necesidad de dividir nodos ante inserciones.",
            "Porque un Arbol B+ guarda todas las filas de datos en la raiz para evitar accesos a disco.",
            "Porque un Arbol B+ utiliza direccionamiento hash dentro de los nodos internos."
        },
        'a',
        "Al concentrar todos los datos en las hojas conectadas entre si como lista enlazada y usar claves guia en nodos internos, una consulta por rango ubica el inicio una vez y avanza secuencialmente por las hojas."
    });

    preguntas.push_back({
        3,
        "Splay vs. AVL vs. Rojo-Negro",
        "Al comparar Arbol Splay, AVL y Rojo-Negro, ¿cual NO almacena factor de balance ni bit de color en sus nodos, posee peor caso O(n) en una operacion aislada pero cota amortizada O(log n), y aprovecha la localidad temporal?",
        {
            "Arbol Rojo-Negro.",
            "Arbol Splay.",
            "Arbol AVL.",
            "Todos almacenan obligatoriamente factor de balance y color."
        },
        'b',
        "El Arbol Splay no guarda metadatos de equilibrio en sus nodos; en cada acceso aplica rotaciones zig, zig-zig o zig-zag llevando el nodo consultado a la raiz, con costo amortizado O(log n) y gran ventaja ante accesos repetidos."
    });

    preguntas.push_back({
        4,
        "Busqueda por Interpolacion",
        "¿Que distribucion de claves ordenadas exige la Busqueda por Interpolacion para alcanzar complejidad promedio O(log(log n)) y en que caso degenera a O(n)?",
        {
            "Exige claves uniformemente distribuidas para lograr O(log(log n)) y degenera a O(n) cuando las claves presentan distribucion muy asimetrica o crecimiento exponencial.",
            "Exige distribucion exponencial para lograr O(log(log n)) y degenera a O(n) cuando los datos son uniformes.",
            "Exige un arbol binario completo en Heap para O(log(log n)) y degenera a O(n) si hay claves pares.",
            "Funciona siempre en O(log(log n)) sin importar la distribucion mientras el arreglo este ordenado."
        },
        'a',
        "La formula de interpolacion estima linealmente la posicion del objetivo; si la separacion entre claves es uniforme acierta cerca del blanco en O(log(log n)), pero saltos exponenciales o muy asimetricos la degradan a O(n)."
    });

    preguntas.push_back({
        5,
        "Euleriano vs. Hamiltoniano / TSP",
        "En grafos no dirigidos conexos, ¿cual es la condicion necesaria y suficiente sobre los grados para que exista un Circuito Euleriano (verificable en O(E)), y que propiedad exige la heuristica MST+DFS (2-aproximacion) para el Problema del Viajante (TSP)?",
        {
            "Al menos dos vertices de grado impar para Circuito Euleriano; grafo bipartito para la 2-aproximacion del TSP.",
            "Todos los vertices con grado impar para Circuito Euleriano; ausencia de ciclos en el grafo para el TSP.",
            "Grado maximo menor a 3 para Circuito Euleriano; pesos unitarios para el TSP.",
            "Todos los vertices con grado par para Circuito Euleriano; desigualdad triangular en las distancias para la 2-aproximacion del TSP."
        },
        'd',
        "Un grafo no dirigido conexo posee Circuito Euleriano si y solo si todos sus vertices tienen grado par. En TSP metrico, la desigualdad triangular garantiza que tomar atajos sobre el preorden del MST no supera el doble del costo optimo."
    });

    return preguntas;
}

int main() {
    vector<Pregunta> preguntas = construirCuestionario();
    vector<char> respuestas(preguntas.size(), '\0');

    cout << "====================================================================\n";
    cout << "  FINAL 05 (INTEGRADOR TOTAL) - P4: EVALUACION TEORICA (30 PTS)\n";
    cout << "====================================================================\n";
    cout << " - 5 preguntas de opcion multiple (6 pts cada una).\n";
    cout << " - No se mostrara si acertaste hasta finalizar el intento.\n";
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

        char r = leerRespuesta();
        if (r == '\0') {
            cout << "\nEntrada finalizada prematuramente. Intento cancelado.\n";
            return 1;
        }
        respuestas[i] = r;
        cout << "\n";
    }

    int correctas = 0;
    for (size_t i = 0; i < preguntas.size(); ++i) {
        if (respuestas[i] == preguntas[i].correcta) {
            ++correctas;
        }
    }
    int puntaje = correctas * 6;

    cout << "====================================================================\n";
    cout << "  REVISION DEL INTENTO - FINAL 05 (INTEGRADOR TOTAL)\n";
    cout << "====================================================================\n";
    cout << "Respuestas correctas : " << correctas << " / " << preguntas.size() << "\n";
    cout << "PUNTAJE TEORIA       : " << puntaje << " / 30\n";
    cout << "====================================================================\n\n";

    for (size_t i = 0; i < preguntas.size(); ++i) {
        const Pregunta& p = preguntas[i];
        char elegida = respuestas[i];
        bool ok = (elegida == p.correcta);
        size_t idxE = static_cast<size_t>(elegida - 'a');
        size_t idxC = static_cast<size_t>(p.correcta - 'a');

        cout << "Pregunta " << p.numero << " [" << p.tema << "] - "
             << (ok ? "[CORRECTA]" : "[INCORRECTA]") << "\n";
        cout << "  Tu respuesta       : " << elegida << ") " << p.opciones[idxE] << "\n";
        cout << "  Respuesta correcta : " << p.correcta << ") " << p.opciones[idxC] << "\n";
        cout << "  Justificacion      : " << p.explicacion << "\n";
        cout << "--------------------------------------------------------------------\n";
    }

    return 0;
}
