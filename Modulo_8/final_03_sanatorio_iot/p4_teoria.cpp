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
        "Calculo Operativo en Cola y Pila IoT",
        "Un sensor medico genera 15 eventos por segundo durante 10 segundos y los encola en una cola FIFO inicialmente vacia (sin desencolar). Por otro lado, una pila con 20 alertas recibe 5 operaciones `pop` y luego 3 `push`. ¿Cuantos elementos quedan respectivamente en la cola y en la pila?",
        {
            "150 elementos en la cola y 12 en la pila.",
            "25 elementos en la cola y 18 en la pila.",
            "150 elementos en la cola y 18 en la pila.",
            "150 elementos en la cola y 22 en la pila."
        },
        'c',
        "La cola recibe 15 * 10 = 150 eventos sin extracciones. La pila parte con 20 elementos, quita 5 (15) y apila 3 (18)."
    });

    preguntas.push_back({
        2,
        "Eliminacion en ABB con Dos Hijos",
        "Al eliminar un nodo que posee dos hijos no nulos en un Arbol Binario de Busqueda (ABB), ¿cual es el procedimiento valido que preserva el orden global del arbol?",
        {
            "Reemplazar el dato por el sucesor inorden (minimo del subarbol derecho) o el predecesor inorden (maximo del subarbol izquierdo) y eliminar ese nodo reemplazante.",
            "Reemplazar el nodo directamente por su hijo derecho y descartar el subarbol izquierdo.",
            "Intercambiar su valor con el de cualquier hoja del nivel mas profundo y eliminar dicha hoja.",
            "Desconectar ambos subarboles y reinsertarlos por niveles con una cola FIFO."
        },
        'a',
        "Tanto el sucesor como el predecesor inorden mantienen la invariante del ABB respecto de ambos subarboles y, por ser extremos, tienen como maximo un hijo."
    });

    preguntas.push_back({
        3,
        "Polimorfismo y Memoria Dinamica en C++",
        "Si se almacena un objeto derivado reservado con `new Derivada()` en un puntero `Base* p`, ¿para que sirve la palabra clave `virtual` y que problema ocurre al ejecutar `delete p;` si el destructor de `Base` NO es `virtual`?",
        {
            "`virtual` fuerza la asignacion en el Stack; sin destructor virtual el programa falla en compilacion.",
            "`virtual` habilita el enlace dinamico (polimorfismo en tiempo de ejecucion); si `~Base()` no es virtual, solo se ejecuta el destructor de `Base` y se fugan los recursos de `Derivada`.",
            "`virtual` convierte la clase en plantilla generica; sin destructor virtual se ejecuta dos veces `~Derivada()`.",
            "`virtual` impide la herencia multiple; sin destructor virtual `delete p` borra la vtable pero no la memoria de `Base`."
        },
        'b',
        "El despacho dinamico via `virtual` resuelve el metodo segun el tipo real del objeto. Si `~Base()` no es `virtual`, `delete p` invoca estaticamente solo `~Base()`, omitiendo `~Derivada()` (comportamiento indefinido / fuga)."
    });

    preguntas.push_back({
        4,
        "Comparativa de Algoritmos de Ordenamiento",
        "¿Que pareja de algoritmos garantiza complejidad temporal Theta(n log n) en el PEOR caso siendo respectivamente ESTABLE el primero e IN-PLACE con memoria auxiliar O(1) el segundo?",
        {
            "Quick Sort (estable) y Merge Sort (in-place O(1)).",
            "Insertion Sort (estable) y Shell Sort (in-place O(1)).",
            "Quick Sort (estable) y Selection Sort (in-place O(1)).",
            "Merge Sort (estable) y Heap Sort (in-place O(1))."
        },
        'd',
        "Merge Sort garantiza Theta(n log n) en todo caso y preserva el orden relativo (estable) usando O(n) auxiliar; Heap Sort garantiza Theta(n log n) en el peor caso operando in-place con O(1) espacio adicional."
    });

    preguntas.push_back({
        5,
        "Lista de Adyacencia en Grafos Dirigidos",
        "En un grafo dirigido G = (V, E) representado mediante listas de adyacencia (`adj[u]`), ¿que vertices contiene exactamente la lista asociada al vertice `u`?",
        {
            "Todos los vertices `v` tales que existe una arista saliente `u -> v`.",
            "Todos los vertices `v` tales que existe una arista entrante `v -> u`.",
            "Todos los vertices alcanzables desde `u` sin importar la cantidad de saltos.",
            "Unicamente los vertices aislados que no tienen conexion con `u`."
        },
        'a',
        "Por convencion estandar en grafos dirigidos, la lista de adyacencia del vertice `u` almacena sus vecinos de salida: aquellos vertices `v` con arco dirigido `u -> v`."
    });

    return preguntas;
}

int main() {
    vector<Pregunta> preguntas = construirCuestionario();
    vector<char> respuestas(preguntas.size(), '\0');

    cout << "====================================================================\n";
    cout << "  FINAL 03 (SANATORIO IOT) - P4: EVALUACION TEORICA (30 PTS)\n";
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
    cout << "  REVISION DEL INTENTO - FINAL 03 (SANATORIO IOT)\n";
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
