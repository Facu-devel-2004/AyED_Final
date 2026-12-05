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
            "(Modelo Final CONAE-Marte) Los comandos \"Reiniciar antena\", "
            "\"Verificar senal\" y \"Reestablecer frecuencia\" llegan en ese "
            "orden a una cola FIFO. Cual se ejecuta primero?";
        p.opciones.push_back(
            "\"Reestablecer frecuencia\", ya que es el ultimo comando en haber "
            "ingresado al sistema.");
        p.opciones.push_back(
            "\"Verificar senal\", por ocupar la posicion intermedia en la "
            "secuencia de recepcion.");
        p.opciones.push_back(
            "\"Reiniciar antena\", porque en una cola FIFO el primer elemento "
            "en ingresar es el primero en salir.");
        p.opciones.push_back(
            "Cualquiera de los tres de forma arbitraria, ya que la cola no "
            "preserva el orden de llegada.");
        p.correcta = 'c';
        p.explicacion =
            "Una cola respeta estrictamente la politica FIFO (First-In, "
            "First-Out): las inserciones ocurren por el final y las "
            "extracciones por el frente, por lo que el primer comando en llegar "
            "(\"Reiniciar antena\") es el primero en ejecutarse.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 2;
        p.enunciado =
            "(Modelo Final CONAE-Marte) En una lista simplemente enlazada que "
            "almacena paquetes de telemetria, si se desea insertar un nuevo "
            "nodo inmediatamente despues del segundo nodo y ya se dispone del "
            "puntero anterior a ese segundo nodo, que acciones son necesarias y "
            "cual es su complejidad?";
        p.opciones.push_back(
            "Enlazar el nuevo nodo al sucesor de anterior y luego actualizar "
            "el puntero siguiente de anterior hacia el nuevo nodo, en tiempo "
            "O(1).");
        p.opciones.push_back(
            "Recorrer toda la lista desde la cabeza hasta el final para "
            "reindexar los punteros de cada paquete, en tiempo O(n).");
        p.opciones.push_back(
            "Conocer previamente la cantidad total de nodos almacenados para "
            "reservar un bloque contiguo nuevo y copiar los elementos, en "
            "tiempo O(n).");
        p.opciones.push_back(
            "Retroceder desde el ultimo nodo hasta el segundo utilizando "
            "enlaces inversos y actualizar cuatro punteros, en tiempo O(n).");
        p.correcta = 'a';
        p.explicacion =
            "Al contar ya con el puntero al nodo previo (anterior), no hace "
            "falta recorrer la lista ni conocer su tamano. Basta con asignar "
            "nuevo->siguiente = anterior->siguiente y luego "
            "anterior->siguiente = nuevo en ese orden estricto, lo cual toma "
            "tiempo constante O(1).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 3;
        p.enunciado =
            "(Modelo Parcial) En una lista simplemente enlazada que mantiene "
            "unicamente un puntero a la cabeza (czo o head), cual es la "
            "complejidad temporal de eliminar el ultimo elemento almacenado?";
        p.opciones.push_back(
            "O(1), porque se accede de forma directa al ultimo nodo mediante "
            "la cabeza sin necesidad de recorrer la estructura.");
        p.opciones.push_back(
            "O(n), porque se debe recorrer la lista desde la cabeza hasta "
            "alcanzar el penultimo o ultimo nodo antes de desconectarlo.");
        p.opciones.push_back(
            "O(log n), porque es posible aplicar busqueda binaria sobre los "
            "punteros de enlace hasta encontrar NULL.");
        p.opciones.push_back(
            "O(n^2), porque cada nodo debe compararse con todos los demas "
            "antes de liberar memoria.");
        p.correcta = 'b';
        p.explicacion =
            "Con un solo puntero al comienzo (czo/head), los enlaces avanzan "
            "en un unico sentido. Para eliminar el ultimo elemento (como en "
            "borrar_last()) es indispensable recorrer la lista linealmente hasta "
            "el final, por lo que la complejidad es O(n) y no O(1).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 4;
        p.enunciado =
            "(Modelo Parcial - Conteo en Pila) Una pila contiene inicialmente "
            "20 elementos. Si se realizan 5 operaciones pop seguidas de 3 "
            "operaciones push, cuantos elementos quedan en la pila?";
        p.opciones.push_back("18");
        p.opciones.push_back("22");
        p.opciones.push_back("12");
        p.opciones.push_back("15");
        p.correcta = 'a';
        p.explicacion =
            "Cada pop desapila un elemento del tope y cada push apila uno "
            "nuevo. Partiendo de 20 elementos: tras 5 pop quedan 20 - 5 = 15, "
            "y luego de 3 push resultan 15 + 3 = 18 elementos en la pila.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 5;
        p.enunciado =
            "(Modelo Parcial - Conteo en Cola IoT) Un sistema IoT encola "
            "eventos en una cola FIFO a razon de 15 eventos por segundo y "
            "mantiene la cola sin vaciar durante 10 segundos. Cuantos eventos "
            "se almacenan en total y que principio rige su extraccion?";
        p.opciones.push_back(
            "25 eventos, extraidos bajo disciplina LIFO (Last-In, First-Out).");
        p.opciones.push_back(
            "150 eventos, extraidos bajo disciplina LIFO (Last-In, First-Out).");
        p.opciones.push_back(
            "15 eventos, extraidos por prioridad numerica ascendente.");
        p.opciones.push_back(
            "150 eventos, extraidos bajo disciplina FIFO (First-In, First-Out).");
        p.correcta = 'd';
        p.explicacion =
            "A una tasa de 15 eventos/segundo durante 10 segundos sin extraer "
            "ninguno se acumulan 15 * 10 = 150 eventos. Por tratarse de una "
            "cola, su extraccion posterior respeta el principio FIFO "
            "(el primero en llegar es el primero en atenderse).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 6;
        p.enunciado =
            "Cual de los siguientes escenarios se modela de forma natural "
            "mediante una Pila (LIFO)?";
        p.opciones.push_back(
            "Una cola de impresion compartida donde los documentos se imprimen "
            "en el orden en que fueron enviados.");
        p.opciones.push_back(
            "El mecanismo de \"Deshacer\" (Undo) de un editor de texto, donde "
            "la ultima accion realizada es la primera en revertirse.");
        p.opciones.push_back(
            "La fila de atencion de clientes en la caja de un supermercado.");
        p.opciones.push_back(
            "Un planificador de tareas que despacha trabajos estrictamente por "
            "orden de llegada.");
        p.correcta = 'b';
        p.explicacion =
            "En la funcionalidad Undo (Deshacer), la modificacion mas reciente "
            "debe revertirse primero, lo que coincide exactamente con la "
            "politica LIFO de una pila. Los otros tres casos responden a una "
            "cola FIFO.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 7;
        p.enunciado =
            "En una cola circular implementada sobre un arreglo de tamano "
            "MAX = 8 con indices pi y pf sin contador auxiliar (sacrificando una "
            "celda), cual es la cantidad maxima de elementos que puede "
            "almacenar y que expresion verifica si esta llena?";
        p.opciones.push_back("8 elementos, verificando pi == (pf + 1) % 8.");
        p.opciones.push_back("6 elementos, verificando pi == (pf + 2) % 8.");
        p.opciones.push_back("7 elementos, verificando pi == (pf + 2) % 8.");
        p.opciones.push_back("7 elementos, verificando pi == (pf + 1) % 8.");
        p.correcta = 'c';
        p.explicacion =
            "Sin contador auxiliar se deja siempre una celda libre para "
            "distinguir cola llena de cola vacia (pi == (pf + 1) % MAX). Por "
            "ello la capacidad util es MAX - 1 = 7 elementos y la condicion de "
            "cola llena ocurre un paso antes de alcanzar a pi: "
            "pi == (pf + 2) % 8.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 8;
        p.enunciado =
            "En el destructor ~Lista() de la lista con nodo centinela de la "
            "catedra, luego de ejecutar while (!esvacia()) borrar();, por que "
            "es obligatorio ejecutar ademas delete czo;?";
        p.opciones.push_back(
            "Porque borrar() solo marca los datos como nulos sin invocar nunca "
            "a delete sobre ningun nodo.");
        p.opciones.push_back(
            "Porque el puntero czo apunta al primer nodo con datos validos que "
            "el ciclo while siempre omite.");
        p.opciones.push_back(
            "Porque en C++ la sentencia delete es necesaria para resetear "
            "variables primitivas almacenadas en el stack.");
        p.opciones.push_back(
            "Porque al finalizar el ciclo la lista queda vacia pero czo sigue "
            "apuntando al nodo centinela alojado en memoria dinamica, el cual "
            "debe liberarse para evitar una fuga de memoria (memory leak).");
        p.correcta = 'd';
        p.explicacion =
            "Cada iteracion de borrar() libera un nodo con dato valido hasta "
            "que esvacia() se vuelve verdadero. En ese estado, czo apunta al "
            "nodo centinela reservado con new en el constructor, por lo que "
            "delete czo; evita perder ese bloque en memoria dinamica.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 9;
        p.enunciado =
            "Respecto a los adaptadores stack y queue de la STL de C++, cual "
            "de las siguientes afirmaciones es VERDADERA?";
        p.opciones.push_back(
            "Soportan iteradores de acceso aleatorio (begin() y end()) y "
            "permiten recorrer todos sus elementos con un bucle for.");
        p.opciones.push_back(
            "No soportan iteradores y su metodo pop() tiene tipo de retorno "
            "void, por lo que debe consultarse el elemento con top() (en stack) "
            "o front() (en queue) antes de eliminarlo.");
        p.opciones.push_back(
            "Su metodo pop() retorna directamente el elemento eliminado por "
            "valor, permitiendo escribir int x = pila.pop();.");
        p.opciones.push_back(
            "Se implementan obligatoriamente sobre arreglos estaticos de "
            "tamano fijo y no admiten cambiar su contenedor subyacente.");
        p.correcta = 'b';
        p.explicacion =
            "stack y queue son adaptadores que restringen la interfaz de un "
            "contenedor subyacente: no ofrecen iteradores para no violar las "
            "politicas LIFO/FIFO, y pop() devuelve void por seguridad ante "
            "excepciones; primero se lee con top() o front() y luego se "
            "llama a pop().";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 10;
        p.enunciado =
            "Que contenedor de secuencia de la STL ofrece simultaneamente "
            "iteradores de acceso aleatorio (operador []) e "
            "insercion/eliminacion eficiente en ambos extremos (push_front, "
            "pop_front, push_back, pop_back), siendo el contenedor subyacente "
            "predeterminado de queue y stack?";
        p.opciones.push_back("vector");
        p.opciones.push_back("list");
        p.opciones.push_back("deque");
        p.opciones.push_back("forward_list");
        p.correcta = 'c';
        p.explicacion =
            "deque (doble cola implementada mediante bloques no contiguos) "
            "soporta iteradores de acceso aleatorio con operador [] y "
            "operaciones O(1) en ambos extremos (frente y final), por lo que "
            "es el contenedor subyacente por defecto tanto de stack como de "
            "queue.";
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
    cout << "  Modulo 3: Estructuras de Datos Lineales y STL\n";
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
