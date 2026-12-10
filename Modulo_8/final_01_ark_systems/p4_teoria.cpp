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
        "Arbol vs. Grafo en ARK-Systems",
        "¿Cual es la razon estructural por la cual ARK-Systems modela el registro historico de prioridades con un Arbol y la red de rutas entre depositos con un Grafo?",
        {
            "Porque un arbol impide que dos nodos compartan aristas multiples al restringir cada nodo no-raiz a un unico padre (sin ciclos), mientras que un grafo admite multiples rutas y ciclos.",
            "Porque un arbol solo permite almacenar numeros enteros positivos, mientras que un grafo admite cadenas de texto y estructuras compuestas.",
            "Porque en un arbol todas las busquedas se resuelven en O(1), mientras que en un grafo cualquier recorrido tiene complejidad cuadratica O(V^2).",
            "Porque un arbol siempre posee exactamente dos hijos por nodo y no admite inserciones dinamicas en tiempo de ejecucion."
        },
        'a',
        "Un arbol impone jerarquia aciclica con un unico padre por nodo (salvo la raiz), mientras que una red logistica requiere caminos alternativos y posibles ciclos, propios de un grafo."
    });

    preguntas.push_back({
        2,
        "Max-Heap y Extraccion de Prioridad",
        "¿Por que un Max-Heap resulta ideal para extraer reiteradamente el paquete mas urgente en tiempo O(log n)?",
        {
            "Porque ordena todos los elementos en orden estrictamente descendente dentro de una lista doblemente enlazada.",
            "Porque garantiza el maximo en la raiz en O(1) y reestablece la propiedad del monticulo tras extraerlo mediante hundimiento (sift-down) en O(log n).",
            "Porque mantiene factor de balance cero en todos sus nodos aplicando rotaciones simples y dobles en cada insercion.",
            "Porque calcula un indice hash para cada prioridad permitiendo extraer y reordenar sin comparaciones."
        },
        'b',
        "La propiedad de orden parcial del Max-Heap ubica el maximo en la raiz (acceso O(1)); al reemplazarlo por el ultimo elemento y hundirlo (sift-down), la altura logaritmica acota la restauracion en O(log n)."
    });

    preguntas.push_back({
        3,
        "Traza de Punteros en Lista Enlazada",
        "Dada la lista enlazada [10] -> [20] -> [30] -> NULL, donde cabeza apunta a [10], segundo a [20] y tercero a [30], ¿que secuencia queda al ejecutar:\n  cabeza->proximo = tercero;\n  tercero->proximo = segundo;\n  segundo->proximo = nullptr;",
        {
            "[10] -> [20] -> [30] -> NULL",
            "[30] -> [20] -> [10] -> NULL",
            "[10] -> [30] -> [20] -> NULL",
            "[10] -> [30] -> NULL (el nodo [20] queda desconectado)"
        },
        'c',
        "Al enlazar cabeza->proximo a tercero ([30]), luego tercero->proximo a segundo ([20]) y cerrar segundo->proximo con nullptr, el nuevo orden desde cabeza es [10] -> [30] -> [20] -> NULL."
    });

    preguntas.push_back({
        4,
        "Complejidad en Lista Simplemente Enlazada",
        "Si una lista simplemente enlazada solo mantiene un puntero a la cabeza (sin puntero al final ni al nodo anterior), ¿cual es la complejidad temporal de eliminar el ultimo elemento?",
        {
            "O(1), porque puede accederse directamente a cabeza->proximo.",
            "O(log n), mediante busqueda binaria sobre los enlaces.",
            "O(n^2), porque requiere reconstruir todos los enlaces previos.",
            "O(n), porque debe recorrerse secuencialmente desde la cabeza para ubicar al anteultimo nodo."
        },
        'd',
        "Para liberar el ultimo nodo y asignar nullptr al puntero siguiente del anteultimo, es obligatorio recorrer la lista desde la cabeza hasta el anteultimo nodo en tiempo lineal O(n)."
    });

    preguntas.push_back({
        5,
        "Notacion Asintotica O, Omega y Theta",
        "Un algoritmo realiza exactamente n(n - 1) / 2 comparaciones para TODA entrada de tamano n >= 1. ¿Que afirmacion sobre sus cotas asintoticas es correcta?",
        {
            "Pertenece unicamente a O(n^2), pero no a Omega(n^2) ni a Theta(n^2).",
            "Pertenece simultaneamente a O(n^2), Omega(n^2) y por lo tanto a Theta(n^2).",
            "Pertenece a Theta(n) porque el termino lineal -n/2 domina para entradas grandes.",
            "Pertenece a O(n log n) pero no a Theta(n^2)."
        },
        'b',
        "Como (1/2)n^2 - (1/2)n crece cuadraticamente tanto como cota superior (O(n^2)) como inferior (Omega(n^2)) en todas las entradas, la cota ajustada exacta es Theta(n^2)."
    });

    return preguntas;
}

int main() {
    vector<Pregunta> preguntas = construirCuestionario();
    vector<char> respuestas(preguntas.size(), '\0');

    cout << "====================================================================\n";
    cout << "  FINAL 01 (ARK-SYSTEMS) - P4: EVALUACION TEORICA (30 PTS)\n";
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
    cout << "  REVISION DEL INTENTO - FINAL 01 (ARK-SYSTEMS)\n";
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
