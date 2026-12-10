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
        "Disciplina FIFO en Cola de Comandos",
        "La consola de mision encola secuencialmente en una cola FIFO los comandos:\n  1) \"Reiniciar antena\"\n  2) \"Verificar senial\"\n  3) \"Reestablecer frecuencia\"\n¿Cual se ejecuta primero al desencolar?",
        {
            "\"Reestablecer frecuencia\", porque fue el ultimo comando en ingresar.",
            "\"Verificar senial\", por ocupar la posicion central de la cola.",
            "\"Reiniciar antena\", porque una cola respeta la politica FIFO (First-In, First-Out).",
            "Depende del orden alfabetico de los textos de los comandos."
        },
        'c',
        "Una cola (queue) sigue la disciplina FIFO: el primer elemento en ingresar (\"Reiniciar antena\") es obligatoriamente el primero en salir al desencolar."
    });

    preguntas.push_back({
        2,
        "Insercion en Lista Enlazada con Puntero Directo",
        "En una lista simplemente enlazada se dispone de un puntero `actual` que ya apunta al segundo nodo. ¿Que operaciones minimas se requieren para insertar un `nuevo` paquete inmediatamente despues de ese segundo nodo y cual es su complejidad temporal?",
        {
            "Asignar `nuevo->next = actual->next;` y luego `actual->next = nuevo;`, con complejidad O(1).",
            "Recorrer toda la lista desde la cabeza para ubicar el ultimo nodo y enlazar al final, en O(n).",
            "Asignar primero `actual->next = nuevo;` y luego `nuevo->next = actual->next;`, con complejidad O(1).",
            "Reemplazar el dato del segundo nodo y desplazar todos los nodos posteriores una posicion, en O(n)."
        },
        'a',
        "Con el puntero `actual` ya posicionado, solo se actualizan dos punteros en O(1), enlazando primero `nuevo->next = actual->next` para no perder la referencia al resto de la lista."
    });

    preguntas.push_back({
        3,
        "Punteros Nulos en C++11",
        "¿Que ocurre en tiempo de ejecucion al desreferenciar e intentar escribir a traves de un puntero nulo mediante `int* ptr = nullptr; *ptr = 10;`?",
        {
            "El compilador reserva automaticamente un entero en el Heap y le asigna el valor 10.",
            "Se almacena el valor 10 en la direccion 0 sin afectar la ejecucion del programa.",
            "El puntero cambia su tipo a `int` implicito y guarda 10 en el Stack.",
            "Produce comportamiento indefinido que tipicamente desencadena una violacion de segmento (Segmentation Fault)."
        },
        'd',
        "`nullptr` no apunta a ninguna direccion de memoria valida asignada al proceso; intentar escribir en `*ptr` genera una falla de acceso a memoria (Segmentation Fault)."
    });

    preguntas.push_back({
        4,
        "Recorridos en Arbol Binario de Busqueda",
        "¿Que recorrido sobre un Arbol Binario de Busqueda (ABB) sin claves repetidas garantiza visitar y listar todos sus nodos en orden estrictamente ascendente?",
        {
            "Preorden (Raiz, Izquierdo, Derecho).",
            "Inorden (Izquierdo, Raiz, Derecho).",
            "Posorden (Izquierdo, Derecho, Raiz).",
            "Recorrido por niveles (BFS con cola FIFO)."
        },
        'b',
        "Por definicion del ABB, todo el subarbol izquierdo contiene claves menores que la raiz y todo el derecho claves mayores; el recorrido Inorden procesa primero menores, luego raiz y luego mayores."
    });

    preguntas.push_back({
        5,
        "Funcion Hash y Tablas de Dispersion",
        "¿Que afirmacion describe correctamente el rol de una funcion hash y la ventaja principal de una Tabla Hash?",
        {
            "Ordena las claves en un arreglo contiguo permitiendo busqueda binaria en O(log n) en todo caso.",
            "Garantiza la ausencia absoluta de colisiones para cualquier universo de claves posible.",
            "Transforma una clave en un indice valido del arreglo, logrando complejidad promedio O(1) en busqueda, insercion y borrado.",
            "Mantiene automaticamente las claves ordenadas para resolver consultas por rango en O(1)."
        },
        'c',
        "La funcion hash mapea deterministamente cada clave a un indice de la tabla; con un factor de carga controlado, las operaciones basicas operan en tiempo promedio O(1)."
    });

    return preguntas;
}

int main() {
    vector<Pregunta> preguntas = construirCuestionario();
    vector<char> respuestas(preguntas.size(), '\0');

    cout << "====================================================================\n";
    cout << "  FINAL 02 (CONAE-MARTE) - P4: EVALUACION TEORICA (30 PTS)\n";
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
    cout << "  REVISION DEL INTENTO - FINAL 02 (CONAE-MARTE)\n";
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
