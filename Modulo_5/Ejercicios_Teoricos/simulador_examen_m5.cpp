#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Pregunta {
    int numero;
    string enunciado;
    vector<string> opciones;
    char correcta;
    string explicacion;
};

// Elimina espacios y saltos de linea al inicio y al final de la entrada.
string recortarEspacios(const string& texto) {
    size_t inicio = 0;
    while (inicio < texto.size() &&
           (texto[inicio] == ' ' || texto[inicio] == '\t' ||
            texto[inicio] == '\r' || texto[inicio] == '\n')) {
        ++inicio;
    }

    size_t fin = texto.size();
    while (fin > inicio &&
           (texto[fin - 1] == ' ' || texto[fin - 1] == '\t' ||
            texto[fin - 1] == '\r' || texto[fin - 1] == '\n')) {
        --fin;
    }

    return texto.substr(inicio, fin - inicio);
}

// Lee la opcion del usuario validando que sea exactamente una letra entre 'a' y 'd'.
char leerRespuestaValida() {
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

        cout << "Entrada invalida. Ingresa una unica letra: a, b, c o d.\n";
    }
}

int indiceDeLetra(char letra) {
    return static_cast<int>(letra - 'a');
}

vector<Pregunta> crearCuestionario() {
    vector<Pregunta> cuestionario;

    {
        Pregunta p;
        p.numero = 1;
        p.enunciado =
            "(Modelo Parcial 2 FCEFyN - Recorridos en ABB) Que recorrido de "
            "un Arbol Binario de Busqueda (ABB / BST) garantiza que todos los "
            "nodos se visiten en orden estrictamente ascendente?";
        p.opciones.push_back(
            "Pre-orden (Raiz -> Izquierdo -> Derecho).");
        p.opciones.push_back(
            "In-orden (Izquierdo -> Raiz -> Derecho).");
        p.opciones.push_back(
            "Post-orden (Izquierdo -> Derecho -> Raiz).");
        p.opciones.push_back(
            "Recorrido por niveles (BFS, mediante cola).");
        p.correcta = 'b';
        p.explicacion =
            "Por la propiedad global del ABB, todo el subarbol izquierdo posee "
            "claves menores que la raiz y todo el subarbol derecho claves "
            "mayores. Al recorrer primero el subarbol izquierdo, luego la raiz "
            "y finalmente el derecho (In-orden), las claves emergen en orden "
            "estrictamente ascendente.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 2;
        p.enunciado =
            "(Modelo Parcial 2 FCEFyN - Eliminacion en ABB) Al eliminar un "
            "nodo que tiene dos hijos en un Arbol Binario de Busqueda (ABB), "
            "cual es la estrategia correcta para mantener la propiedad del "
            "arbol?";
        p.opciones.push_back(
            "Reemplazar el nodo eliminado directamente por su hijo izquierdo y "
            "enlazar el subarbol derecho como hijo de la raiz principal.");
        p.opciones.push_back(
            "Liberar ambos subarboles hijos en posorden y reinsertar todas "
            "sus claves desde cero en el arbol.");
        p.opciones.push_back(
            "Reemplazar su valor por su sucesor inorden (menor del subarbol "
            "derecho) o predecesor inorden (mayor del subarbol izquierdo) y "
            "eliminar ese nodo reemplazante, que tendra a lo sumo 1 hijo.");
        p.opciones.push_back(
            "Intercambiar el nodo a eliminar con una hoja cualquiera del "
            "ultimo nivel y liberar posteriormente esa hoja.");
        p.correcta = 'c';
        p.explicacion =
            "El predecesor inorden (clave maxima del subarbol izquierdo) y el "
            "sucesor inorden (clave minima del subarbol derecho) preservan el "
            "orden respecto de ambos subarboles. Ademas, al ser un extremo, "
            "el nodo reemplazante nunca tiene dos hijos, reduciendo su borrado "
            "al Caso 1 (hoja) o Caso 2 (un unico hijo).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 3;
        p.enunciado =
            "(Modelo Parcial 2 FCEFyN - Complejidad en Arbol AVL) Cual es la "
            "complejidad temporal de las operaciones de buscar, insertar y "
            "eliminar en un Arbol AVL con N nodos en el peor caso?";
        p.opciones.push_back(
            "O(log N), porque el invariante del factor de balance mantiene la "
            "altura acotada logaritmicamente en todo momento.");
        p.opciones.push_back(
            "O(N), porque al recibir claves en orden creciente el arbol "
            "degenera en una lista enlazada lineal.");
        p.opciones.push_back(
            "O(N log N), porque cada actualizacion obliga a recorrer y "
            "reordenar por completo todos los subarboles.");
        p.opciones.push_back(
            "O(1), porque las rotaciones permiten acceder directamente a "
            "cualquier clave sin descender desde la raiz.");
        p.correcta = 'a';
        p.explicacion =
            "En un Arbol AVL todo nodo satisface |FB| <= 1, lo que acota la "
            "altura h en O(log N). Como buscar, insertar y eliminar descienden "
            "a lo sumo por un camino raiz-hoja y realizan rotaciones locales "
            "de costo O(1) en el retorno, las tres operaciones son O(log N).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 4;
        p.enunciado =
            "(Modelo Examen Final ARK-Systems - Max-Heap y Prioridad) En el "
            "sistema de despacho de ARK-Systems, si se requiere extraer siempre "
            "el paquete de mayor prioridad en tiempo O(log n), por que un "
            "Max-Heap es la estructura mas adecuada?";
        p.opciones.push_back(
            "Porque mantiene todos los paquetes completamente ordenados en un "
            "arreglo contiguo permitiendo acceso binario en O(1).");
        p.opciones.push_back(
            "Porque ubica los paquetes de mayor prioridad en las hojas "
            "extremas derechas evitando reorganizar el arbol al extraer.");
        p.opciones.push_back(
            "Porque aplica rotaciones dobles en cada insercion para conservar "
            "factores de balance iguales a cero en todos los nodos.");
        p.opciones.push_back(
            "Porque mantiene siempre el maximo en la raiz permitiendo acceso "
            "en O(1) y reestructuracion tras la extraccion en O(log n) sin "
            "busquedas adicionales.");
        p.correcta = 'd';
        p.explicacion =
            "La propiedad de orden parcial del Max-Heap garantiza que cada "
            "padre sea mayor o igual que sus hijos, ubicando el maximo en la "
            "raiz (indice 0). Al extraer la raiz, se mueve el ultimo elemento "
            "a la cima y se aplica hundir (sift-down) en tiempo O(log n).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 5;
        p.enunciado =
            "(Modelo Examen Final ARK-Systems - Arbol vs. Grafo) En la "
            "arquitectura de ARK-Systems, cual es la razon estructural "
            "fundamental por la cual se utiliza un arbol para clasificar la "
            "prioridad historica y un grafo para representar rutas entre "
            "depositos?";
        p.opciones.push_back(
            "Porque un arbol solo admite claves enteras sin duplicados, "
            "mientras que un grafo permite pesos decimales y nombres "
            "textuales.");
        p.opciones.push_back(
            "Porque un arbol exige obligatoriamente que todo nodo interno "
            "tenga exactamente dos hijos, mientras que un grafo solo permite "
            "conexiones unidireccionales.");
        p.opciones.push_back(
            "Porque un arbol impone una jerarquia donde cada nodo (salvo la "
            "raiz) tiene un unico padre evitando ciclos, mientras que un "
            "grafo permite multiples rutas y ciclos naturales.");
        p.opciones.push_back(
            "Porque en un arbol no existen caminos entre nodos de distintos "
            "niveles, mientras que un grafo conecta todos los vertices desde "
            "una unica raiz obligatoria.");
        p.correcta = 'c';
        p.explicacion =
            "Un arbol modela jerarquias estrictas con un unico camino entre "
            "la raiz y cada nodo, impidiendo ciclos al restringir a un solo "
            "padre por nodo. Las redes de transporte entre depositos requieren "
            "caminos alternativos y posibles ciclos, propios de un grafo.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 6;
        p.enunciado =
            "(Modelo Simulacro Parcial 2 - Agenda Quirurgica) Que estructura "
            "de datos es la mas adecuada para representar la agenda de "
            "operaciones quirurgicas de un hospital donde siempre debe "
            "accederse rapidamente a la intervencion mas urgente o cercana en "
            "el tiempo?";
        p.opciones.push_back(
            "Cola de prioridad (Priority Queue), porque garantiza acceso "
            "rapido al elemento de mayor urgencia y reorganizacion eficiente "
            "ante nuevas inserciones o atenciones.");
        p.opciones.push_back(
            "Pila (Stack), porque atiende siempre la ultima cirugia cargada "
            "bajo politica LIFO independientemente de su urgencia.");
        p.opciones.push_back(
            "Lista simplemente enlazada desordenada, porque localiza y extrae "
            "la cirugia mas urgente en O(1) consultando unicamente la cabeza.");
        p.opciones.push_back(
            "Cola circular (Queue FIFO), porque despacha las cirugias "
            "estrictamente por orden de llegada sin reordenar emergencias.");
        p.correcta = 'a';
        p.explicacion =
            "Una Cola de Prioridad (implementada tipicamente sobre un Heap) "
            "permite consultar el proximo turno o emergencia en O(1) y "
            "mantener el criterio de prioridad con inserciones y extracciones "
            "en O(log n), a diferencia de pilas (LIFO) o colas comunes (FIFO).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 7;
        p.enunciado =
            "(Tipos de Arboles Binarios - Almacenamiento en Arreglo) Que "
            "propiedad estructural debe cumplir un arbol binario para poder "
            "almacenarse de forma compacta en un arreglo sin desperdiciar "
            "celdas vacias ni utilizar punteros (como hace un Heap)?";
        p.opciones.push_back(
            "Ser un arbol binario lleno (Full): cada nodo tiene exactamente 0 "
            "o 2 hijos, aunque sus ramas alcancen profundidades muy distintas.");
        p.opciones.push_back(
            "Ser un arbol binario degenerado: cada nodo interno posee un unico "
            "hijo formando una cadena secuencial sin ramificaciones.");
        p.opciones.push_back(
            "Ser un arbol binario de busqueda estricto: todo valor del "
            "subarbol izquierdo es menor y todo valor del derecho es mayor que "
            "la raiz.");
        p.opciones.push_back(
            "Ser un arbol binario completo (Complete): todos los niveles "
            "llenos salvo quiza el ultimo, con nodos cargados lo mas a la "
            "izquierda posible.");
        p.correcta = 'd';
        p.explicacion =
            "Un arbol binario completo no deja huecos intermedios en el "
            "recorrido por niveles, de modo que sus n nodos ocupan "
            "exactamente las posiciones 0..n-1 de un arreglo y los vinculos "
            "padre/hijo se calculan aritmeticamente (2i+1, 2i+2 y (i-1)/2).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 8;
        p.enunciado =
            "(Rotaciones AVL - Secuencia 50, 60, 55) Al insertar las claves "
            "50, 60 y 55 (en ese orden) en un Arbol AVL inicialmente vacio, "
            "que tipo de desbalance se produce y que nodo queda finalmente en "
            "la raiz?";
        p.opciones.push_back(
            "Caso Izq-Izq (LL); se aplica una rotacion simple a la derecha y "
            "la nueva raiz pasa a ser 50.");
        p.opciones.push_back(
            "Caso Der-Izq (RL); se aplica una rotacion doble Der-Izq y la "
            "nueva raiz pasa a ser 55.");
        p.opciones.push_back(
            "Caso Der-Der (RR); se aplica una rotacion simple a la izquierda "
            "y la nueva raiz pasa a ser 60.");
        p.opciones.push_back(
            "Caso Izq-Der (LR); se aplica una rotacion doble Izq-Der y la "
            "nueva raiz pasa a ser 50.");
        p.correcta = 'b';
        p.explicacion =
            "Con FB = H(Td) - H(Ti), tras insertar 50, 60 y 55, la raiz 50 "
            "queda con FB = +2 (subarbol derecho mas pesado) y su hijo "
            "derecho 60 queda con FB = -1 (insercion en su subarbol "
            "izquierdo). Es el caso Der-Izq (RL): se rota a derecha en 60 y "
            "luego a izquierda en 50, dejando a 55 como nueva raiz.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 9;
        p.enunciado =
            "(Comparacion de Arboles Balanceados - Localidad Temporal) Que "
            "arbol binario de busqueda NO almacena factores de balance ni "
            "bits de color en sus nodos, tiene un peor caso de O(n) para una "
            "operacion individual pero complejidad amortizada O(log n), y "
            "destaca por aprovechar la localidad temporal?";
        p.opciones.push_back(
            "Arbol AVL, porque prescinde de factores de balance reequilibrando "
            "aleatoriamente solo en consultas repetidas.");
        p.opciones.push_back(
            "Arbol Rojo-Negro, porque emplea unicamente bits de color y mueve "
            "el nodo buscado a la raiz en O(1) tras cada consulta.");
        p.opciones.push_back(
            "Arbol Splay, porque tras cada acceso lleva el nodo consultado "
            "hacia la raiz mediante pasos zig, zig-zig y zig-zag.");
        p.opciones.push_back(
            "Arbol B+, porque mantiene sus claves unicamente en las hojas y "
            "reconstruye la raiz en O(n) luego de cada busqueda.");
        p.correcta = 'c';
        p.explicacion =
            "El Arbol Splay no guarda metadatos de balanceo en los nodos. En "
            "cada busqueda, insercion o eliminacion ejecuta la operacion splay "
            "llevando el nodo accedido a la raiz; aunque una operacion aislada "
            "puede costar O(n), la secuencia completa mantiene cota amortizada "
            "O(log n) y acelera accesos repetidos a claves recientes.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 10;
        p.enunciado =
            "(Arboles B vs. B+ - Consultas de Rango) Por que los motores de "
            "bases de datos utilizan Arboles B+ en lugar de Arboles B clasicos "
            "para indices que responden consultas de rango (por ejemplo, "
            "WHERE edad BETWEEN 20 AND 30)?";
        p.opciones.push_back(
            "Porque en un Arbol B+ todos los datos residen en las hojas y "
            "estas estan enlazadas secuencialmente formando una lista "
            "enlazada.");
        p.opciones.push_back(
            "Porque en un Arbol B+ cada nodo tiene como maximo dos hijos, "
            "evitando las divisiones de nodos al insertar en disco.");
        p.opciones.push_back(
            "Porque un Arbol B+ guarda los registros completos en la raiz y "
            "nodos internos para resolver cualquier rango en nivel 0.");
        p.opciones.push_back(
            "Porque un Arbol B+ reemplaza el orden de las claves por "
            "direccionamiento hash directo dentro de cada hoja.");
        p.correcta = 'a';
        p.explicacion =
            "En un Arbol B+, los nodos internos solo almacenan claves guia "
            "(aumentando el factor de ramificacion) y todos los punteros a "
            "registros estan en las hojas, conectadas entre si mediante "
            "enlaces secuenciales. Asi, una consulta de rango ubica el limite "
            "inferior una sola vez y recorre linealmente las hojas contiguas.";
        cuestionario.push_back(p);
    }

    return cuestionario;
}

void mostrarRevisionIntento(const vector<Pregunta>& preguntas,
                            const vector<char>& respuestas) {
    int correctas = 0;
    for (size_t i = 0; i < preguntas.size(); ++i) {
        if (respuestas[i] == preguntas[i].correcta) {
            ++correctas;
        }
    }

    int puntajeSobre100 = correctas * 10;
    double calificacionSobre10 = static_cast<double>(puntajeSobre100) / 10.0;
    bool aprobado = (puntajeSobre100 >= 60);

    cout << "\n============================================================\n";
    cout << "          REVISION DEL INTENTO - FCEFyN VIRTUAL\n";
    cout << "============================================================\n";
    cout << "Respuestas correctas : " << correctas << " / " << preguntas.size()
         << "\n";
    cout << "Puntaje total        : " << puntajeSobre100 << " / 100\n";
    cout << "Calificacion         : " << fixed << setprecision(1)
         << calificacionSobre10 << " / 10\n";
    cout << "Estado               : "
         << (aprobado ? "APROBADO" : "DESAPROBADO") << "\n";
    cout << "============================================================\n\n";

    for (size_t i = 0; i < preguntas.size(); ++i) {
        const Pregunta& p = preguntas[i];
        char elegida = respuestas[i];
        bool acerto = (elegida == p.correcta);

        cout << "Pregunta " << p.numero << ": "
             << (acerto ? "[CORRECTA]" : "[INCORRECTA]") << "\n";
        cout << "  Tu respuesta      : " << elegida << ") "
             << p.opciones[indiceDeLetra(elegida)] << "\n";
        cout << "  Respuesta correcta: " << p.correcta << ") "
             << p.opciones[indiceDeLetra(p.correcta)] << "\n";
        cout << "  Explicacion       : " << p.explicacion << "\n";
        cout << "------------------------------------------------------------\n";
    }
}

int main() {
    vector<Pregunta> preguntas = crearCuestionario();
    vector<char> respuestas;
    respuestas.reserve(preguntas.size());

    cout << "============================================================\n";
    cout << "  SIMULADOR DE EXAMEN FINAL LIBRE - AyED (FCEFyN - UNC)\n";
    cout << "  Modulo 5: Estructuras No Lineales Jerarquicas - Arboles\n";
    cout << "============================================================\n";
    cout << "Responde las 10 preguntas ingresando a, b, c o d.\n";
    cout << "Al finalizar veras tu puntaje y la revision completa.\n\n";

    for (size_t i = 0; i < preguntas.size(); ++i) {
        const Pregunta& p = preguntas[i];
        cout << "------------------------------------------------------------\n";
        cout << "Pregunta " << p.numero << " de " << preguntas.size() << ":\n";
        cout << p.enunciado << "\n\n";

        for (size_t j = 0; j < p.opciones.size(); ++j) {
            char letra = static_cast<char>('a' + j);
            cout << "  " << letra << ") " << p.opciones[j] << "\n";
        }
        cout << "\n";

        char respuesta = leerRespuestaValida();
        if (respuesta == '\0') {
            cout << "\nEntrada finalizada antes de completar el examen.\n";
            return 1;
        }
        respuestas.push_back(respuesta);
        cout << "\n";
    }

    mostrarRevisionIntento(preguntas, respuestas);
    return 0;
}
