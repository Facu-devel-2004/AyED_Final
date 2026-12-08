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

// Elimina espacios, tabulaciones y saltos de linea al inicio y al final.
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

// Lee la opcion del usuario validando que sea una unica letra entre 'a' y 'd'.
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
            "(Modelo Examen FCEFyN - Funcion Hash) Cual de las siguientes "
            "afirmaciones describe mejor el concepto de \"funcion hash\" en "
            "el contexto de una tabla hash?";
        p.opciones.push_back(
            "Un algoritmo de ordenamiento que reorganiza las claves de un "
            "arreglo antes de buscarlas.");
        p.opciones.push_back(
            "Una funcion que convierte una clave de entrada en un indice o "
            "posicion dentro del arreglo de la tabla hash.");
        p.opciones.push_back(
            "Una regla matematica que garantiza la inexistencia total de "
            "colisiones para cualquier conjunto posible de claves.");
        p.opciones.push_back(
            "Un metodo de compresion sin perdida que reduce el tamanio en "
            "bytes de cada registro almacenado.");
        p.correcta = 'b';
        p.explicacion =
            "Una funcion de dispersion h(clave) mapea de forma determinista una "
            "clave de dominio amplio (enteros, strings, etc.) a un indice "
            "entero valido dentro de [0, M - 1] en el arreglo de la tabla. "
            "Por el Principio del Palomar, las colisiones no pueden eliminarse "
            "en el caso general.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 2;
        p.enunciado =
            "(Modelo Examen FCEFyN - Ventaja Principal de Tabla Hash) Cual es "
            "la principal ventaja de utilizar una Tabla Hash para operaciones "
            "de busqueda, insercion y borrado?";
        p.opciones.push_back(
            "Permite recuperar todos los elementos almacenados en orden "
            "estrictamente ascendente sin costo adicional.");
        p.opciones.push_back(
            "Es la estructura optima para hallar el elemento minimo y el maximo "
            "en tiempo O(1).");
        p.opciones.push_back(
            "Ofrece una complejidad temporal promedio de O(1) para las "
            "operaciones de busqueda, insercion y borrado.");
        p.opciones.push_back(
            "Utiliza siempre menos memoria que un arreglo contiguo al "
            "prescindir de espacio libre entre claves.");
        p.correcta = 'c';
        p.explicacion =
            "Con una buena funcion hash y un factor de carga controlado "
            "mediante rehashing, la tabla hash calcula directamente la "
            "posicion esperada sin recorrer la coleccion ni descender por un "
            "arbol, logrando O(1) esperado en busqueda, insercion y borrado.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 3;
        p.enunciado =
            "(Busqueda Binaria - Prerrequisitos Estructurales) Que "
            "prerrequisitos estructurales exige obligatoriamente la Busqueda "
            "Binaria para garantizar un tiempo de ejecucion O(log n)?";
        p.opciones.push_back(
            "Datos ordenados y acceso aleatorio en tiempo O(1) (como en un "
            "arreglo contiguo o vector).");
        p.opciones.push_back(
            "Una lista simplemente enlazada con sus nodos ordenados, sin "
            "necesidad de acceso directo por indice.");
        p.opciones.push_back(
            "Una tabla hash con factor de carga estrictamente menor a 0.5 y "
            "funcion de dispersion uniforme.");
        p.opciones.push_back(
            "Que los valores numericos almacenados sigan una distribucion "
            "uniforme en todo el rango de claves.");
        p.correcta = 'a';
        p.explicacion =
            "Para descartar la mitad del espacio de busqueda en cada paso "
            "requiere que los elementos esten ordenados y que acceder al punto "
            "medio A[medio] cueste O(1). Sobre una lista enlazada, llegar al "
            "nodo central toma O(n), degradando la busqueda total a O(n).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 4;
        p.enunciado =
            "(Busqueda por Interpolacion - Complejidad Temporal) Cual es la "
            "complejidad temporal en caso promedio y en el peor caso de la "
            "Busqueda por Interpolacion?";
        p.opciones.push_back(
            "O(log n) en caso promedio y O(log n) en el peor caso, "
            "independientemente de la distribucion.");
        p.opciones.push_back(
            "O(1) en caso promedio y O(log n) en el peor caso cuando la clave "
            "esta en un extremo.");
        p.opciones.push_back(
            "O(log n) en caso promedio y O(n log n) en el peor caso por el "
            "calculo de la formula.");
        p.opciones.push_back(
            "O(log(log n)) en caso promedio con datos uniformemente "
            "distribuidos, y O(n) en el peor caso con distribucion muy "
            "asimetrica.");
        p.correcta = 'd';
        p.explicacion =
            "Cuando las claves ordenadas se distribuyen de manera uniforme, la "
            "estimacion lineal acierta cerca del objetivo y reduce el rango en "
            "O(log(log n)). Si los valores crecen de forma muy asimetrica o "
            "exponencial, pos avanza de a un indice y se degrada a O(n).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 5;
        p.enunciado =
            "(Diseno de Tabla Hash - Factor de Carga en Dispersion Cerrada) "
            "En una tabla hash con dispersion cerrada (direccionamiento "
            "abierto), cual es el limite critico recomendado para el factor "
            "de carga lambda = N / M y por que?";
        p.opciones.push_back(
            "lambda <= 1.0, porque mientras exista al menos una celda libre "
            "la cantidad de sondeos permanece constante en O(1).");
        p.opciones.push_back(
            "lambda < 0.5, porque el numero esperado de intentos crece "
            "aproximadamente como 1 / (1 - lambda) y se dispara al acercarse "
            "a 1.");
        p.opciones.push_back(
            "lambda > 1.5, porque al almacenar multiples claves por cubeta se "
            "aprovecha mejor la localidad de cache.");
        p.opciones.push_back(
            "lambda = 0.95, ya que es el umbral en el que el doble hashing "
            "elimina por completo el agrupamiento primario y secundario.");
        p.correcta = 'b';
        p.explicacion =
            "En direccionamiento abierto todas las claves residen en el mismo "
            "arreglo (por lo que lambda nunca puede superar 1.0). Al crecer "
            "lambda por encima de 0.5, los sondeos crecen segun 1 / (1 - "
            "lambda) (por ej. ~10 intentos en 0.9 y ~20 en 0.95), por lo que "
            "se recomienda rehashing antes de alcanzar 0.5.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 6;
        p.enunciado =
            "(Resolucion de Colisiones - Exploracion Lineal) Que fenomeno "
            "patologico degrada el rendimiento de la Exploracion Lineal "
            "((h(k) + i) % M) cuando la tabla comienza a poblarse?";
        p.opciones.push_back(
            "Desbordamiento de la pila de llamadas (stack overflow) al "
            "encadenar punteros recursivamente.");
        p.opciones.push_back(
            "Incapacidad de visitar todas las celdas de la tabla cuando el "
            "tamanio M es un numero primo.");
        p.opciones.push_back(
            "Agrupamiento primario (Primary Clustering), formando bloques "
            "contiguos de celdas ocupadas que alargan las cadenas de sondeo.");
        p.opciones.push_back(
            "Sobrescritura automatica del valor h(k) de las claves ya "
            "insertadas en caso de colision.");
        p.correcta = 'c';
        p.explicacion =
            "Al avanzar secuencialmente de a una celda (+1, +2, +3...), las "
            "colisiones forman racimos contiguos de celdas ocupadas. Un racimo "
            "grande tiene mayor probabilidad de recibir nuevas inserciones, "
            "creciendo rapidamente y degradando busquedas e inserciones.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 7;
        p.enunciado =
            "(Borrado en Dispersion Cerrada - Marca Logica / Tumba) Por que "
            "al eliminar una clave en una tabla hash con direccionamiento "
            "abierto se utiliza una marca logica de borrado (tumba / DELETED) "
            "en lugar de marcar la celda como VACIO?";
        p.opciones.push_back(
            "Para no cortar prematuramente las cadenas de sondeo de otras "
            "claves que colisionaron previamente y se almacenaron mas "
            "adelante.");
        p.opciones.push_back(
            "Para impedir de forma definitiva que futuras inserciones vuelvan "
            "a reutilizar esa posicion de memoria.");
        p.opciones.push_back(
            "Para evitar una doble liberacion de memoria dinamica (double "
            "free) en las listas enlazadas de cada cubeta.");
        p.opciones.push_back(
            "Para conservar el orden alfabetico de las claves en la tabla sin "
            "necesidad de ejecutar un rehashing.");
        p.correcta = 'a';
        p.explicacion =
            "En direccionamiento abierto, una busqueda se detiene al hallar "
            "una celda VACIO. Si una clave intermedia de una cadena de sondeo "
            "se marcara como VACIO, las claves ubicadas mas adelante serian "
            "inalcanzables. La marca BORRADO indica seguir sondeando al "
            "buscar, pero permite reutilizar la celda al insertar.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 8;
        p.enunciado =
            "(Contenedores Asociativos STL - Consultas por Rango y Orden) Si "
            "necesitas almacenar claves unicas realizando busquedas rapidas, "
            "inserciones frecuentes y ademas necesitas realizar consultas por "
            "rango ([k1, k2]) o recorrer las claves en orden ascendente, que "
            "estructura es la mas adecuada?";
        p.opciones.push_back(
            "unordered_set (implementado sobre Tabla Hash).");
        p.opciones.push_back(
            "Lista simplemente enlazada no ordenada.");
        p.opciones.push_back(
            "stack (pila LIFO sobre deque).");
        p.opciones.push_back(
            "set (implementado sobre Arbol Rojo-Negro balanceado).");
        p.correcta = 'd';
        p.explicacion =
            "Una tabla hash (unordered_set) no preserva orden alguno entre "
            "claves, por lo que no soporta recorridos ordenados ni consultas "
            "por rango en tiempo logaritmico. En cambio, set (Arbol "
            "Rojo-Negro) mantiene las claves ordenadas con O(log n) en "
            "busqueda/insercion y recorrido In-orden ascendente.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 9;
        p.enunciado =
            "(Bitsets - Operaciones Bitwise) Dados dos bitset<8> que "
            "representan conjuntos A y B, que expresion calcula la diferencia "
            "de conjuntos A - B (elementos que pertenecen a A pero NO a B)?";
        p.opciones.push_back("A | (~B)");
        p.opciones.push_back("A & (~B)");
        p.opciones.push_back("A ^ B");
        p.opciones.push_back("~(A & B)");
        p.correcta = 'b';
        p.explicacion =
            "El operador ~B invierte todos los bits de B (1 donde el elemento "
            "no esta en B). Al hacer A & (~B), solo quedan en 1 los bits que "
            "estaban encendidos en A y apagados en B, equivalente a A \\ B. "
            "Notar que A ^ B corresponde a la diferencia simetrica.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 10;
        p.enunciado =
            "(Metodos de bitset<N> en C++) Que metodo de la clase bitset<N> "
            "devuelve la cardinalidad del conjunto (cantidad de bits "
            "encendidos en 1) y cual verifica si un bit esta encendido "
            "realizando comprobacion de rango (out_of_range)?";
        p.opciones.push_back(
            "size() para la cardinalidad y operator[] para verificacion con "
            "comprobacion de rango (out_of_range).");
        p.opciones.push_back(
            "all() para la cardinalidad y flip(k) para verificacion con "
            "comprobacion de rango (out_of_range).");
        p.opciones.push_back(
            "count() para la cardinalidad y test(k) para verificacion con "
            "comprobacion de rango (out_of_range).");
        p.opciones.push_back(
            "any() para la cardinalidad y reset(k) para verificacion con "
            "comprobacion de rango (out_of_range).");
        p.correcta = 'c';
        p.explicacion =
            "En bitset<N>, size() devuelve la capacidad total N (no los bits "
            "en 1), mientras que count() cuenta los bits encendidos "
            "(cardinalidad). Por otro lado, test(k) verifica el bit k lanzando "
            "out_of_range si k >= N, a diferencia de operator[] que no valida "
            "limites.";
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
    cout << "  Modulo 6: Busqueda, Tablas Hash, Conjuntos y Bitsets\n";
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
