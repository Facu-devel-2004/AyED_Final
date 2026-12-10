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
        "Quick Sort: Peor Caso y Optimizaciones",
        "Cuando Quick Sort elige sistematicamente el ultimo elemento como pivote, ¿que entrada dispara el peor caso O(n^2) y como se mitiga en implementaciones practicas?",
        {
            "Arreglos con elementos aleatorios uniformes; se mitiga aumentando el tamano de la particion minima a 100.",
            "Arreglos ya ordenados o inversamente ordenados; se mitiga eligiendo el pivote con Mediana de Tres e hibridando subarreglos menores a ~20 elementos con Insertion Sort.",
            "Arreglos de tamano potencia de dos; se mitiga reemplazando la particion por un Max-Heap en cada nivel.",
            "Arreglos con exactamente la mitad de elementos repetidos; se mitiga eliminando el caso base de la recursion."
        },
        'b',
        "Con pivote en el extremo, un arreglo ya ordenado o inverso genera particiones (n-1) y 0 en cada nivel (O(n^2)). Mediana de Tres evita pivotes extremos y cambiar a Insertion Sort en subarreglos pequenos reduce el overhead recursivo."
    });

    preguntas.push_back({
        2,
        "Tablas Hash con Dispersion Cerrada",
        "En una Tabla Hash con dispersion cerrada (direccionamiento abierto), ¿por que se recomienda mantener el factor de carga lambda < 0.5 y por que al eliminar una clave se coloca una marca logica BORRADO (tumba) en vez de VACIO?",
        {
            "Porque con lambda >= 0.5 la funcion hash produce division por cero y marcar VACIO libera memoria dinamica del arreglo.",
            "Porque la longitud esperada de sondeos crece rapidamente como 1 / (1 - lambda), y marcar VACIO cortaria prematuramente las cadenas de sondeo de claves insertadas despues de una colision.",
            "Porque con lambda < 0.5 la tabla ordena automaticamente las claves y la marca BORRADO impide futuros rehashing.",
            "Porque direccionamiento abierto permite almacenar infinitas claves por celda siempre que no supere 0.5."
        },
        'b',
        "En direccionamiento abierto las colisiones sondean celdas siguientes dentro del mismo arreglo. Si lambda se acerca a 1 los sondeos se disparan, y si al borrar se dejara VACIO una busqueda posterior se detendria antes de alcanzar claves desplazadas."
    });

    preguntas.push_back({
        3,
        "Rotaciones en Arboles AVL",
        "Utilizando la convencion FB = H(Td) - H(Ti), si en un Arbol AVL inicialmente vacio se insertan en orden las claves 50, 60 y 55, ¿que caso de desbalance ocurre, que rotacion se aplica y que nodo queda en la raiz?",
        {
            "Caso LL; rotacion simple a la derecha; raiz final 50.",
            "Caso RR; rotacion simple a la izquierda; raiz final 60.",
            "Caso LR; rotacion doble Izquierda-Derecha; raiz final 50.",
            "Caso RL; rotacion doble Derecha-Izquierda; raiz final 55."
        },
        'd',
        "Tras insertar 50, 60 y 55, la raiz 50 queda con FB = +2 y su hijo derecho 60 con FB = -1 (desbalance Der-Izq / RL). Se rota a derecha sobre 60 y luego a izquierda sobre 50, dejando a 55 como nueva raiz."
    });

    preguntas.push_back({
        4,
        "Dijkstra vs. Bellman-Ford con Pesos Negativos",
        "¿Por que falla el algoritmo de Dijkstra ante aristas de peso negativo y como detecta Bellman-Ford la existencia de un ciclo de peso negativo?",
        {
            "Dijkstra falla porque su decision voraz asume que las distancias fijadas nunca pueden reducirse posteriormente; Bellman-Ford realiza una pasada adicional tras |V| - 1 iteraciones y si alguna arista aun relaja, confirma ciclo negativo.",
            "Dijkstra falla porque usa DFS recursivo y entra en bucle infinito; Bellman-Ford los detecta si la matriz de adyacencia no es simetrica.",
            "Dijkstra falla solo en grafos no dirigidos; Bellman-Ford los detecta verificando si existe alguna arista negativa en el grafo.",
            "Dijkstra falla por usar Union-Find; Bellman-Ford detecta ciclos negativos tras exactamente 2 pasadas sobre las aristas."
        },
        'a',
        "Al extraer un nodo del Min-Heap, Dijkstra lo da por definitivo suponiendo costos monotono-crecientes. En Bellman-Ford, todo camino simple optimo tiene a lo sumo |V| - 1 aristas; cualquier relajacion en la pasada |V|-esima prueba un ciclo negativo alcanzable."
    });

    preguntas.push_back({
        5,
        "Torres de Hanoi: Tiempo vs. Call Stack",
        "Para resolver las Torres de Hanoi con n discos, ¿cuales son respectivamente la complejidad temporal total y la complejidad espacial simultanea maxima en la pila de ejecucion (Call Stack)?",
        {
            "O(n^2) en tiempo y O(n^2) en espacio.",
            "O(2^n) en tiempo y O(2^n) en espacio.",
            "O(2^n) en tiempo y O(n) en espacio.",
            "O(n log n) en tiempo y O(log n) en espacio."
        },
        'c',
        "La recurrencia T(n) = 2T(n - 1) + 1 genera 2^n - 1 movimientos (O(2^n) en tiempo), pero la profundidad maxima del arbol de recursion activa simultaneamente en el Call Stack es n marcos (O(n) en espacio)."
    });

    return preguntas;
}

int main() {
    vector<Pregunta> preguntas = construirCuestionario();
    vector<char> respuestas(preguntas.size(), '\0');

    cout << "====================================================================\n";
    cout << "  FINAL 04 (DESAFIO INFRAESTRUCTURA) - P4: TEORIA (30 PTS)\n";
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
    cout << "  REVISION DEL INTENTO - FINAL 04 (DESAFIO INFRAESTRUCTURA)\n";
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
