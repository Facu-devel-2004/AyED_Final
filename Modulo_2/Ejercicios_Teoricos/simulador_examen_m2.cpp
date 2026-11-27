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
            "Cual es la condicion indispensable para evitar un desbordamiento "
            "de pila (Stack Overflow) en una funcion recursiva?";
        p.opciones.push_back(
            "Declarar todas las variables locales como static para que no "
            "ocupen espacio en la pila de llamadas.");
        p.opciones.push_back(
            "Contar con al menos un caso base que detenga la recursion y "
            "asegurar que cada llamada recursiva converja hacia el reduciendo "
            "el problema.");
        p.opciones.push_back(
            "Utilizar exclusivamente recursion indirecta entre dos funciones "
            "para repartir los registros de activacion.");
        p.opciones.push_back(
            "Reemplazar toda sentencia if por un ciclo while antes de invocar "
            "la llamada recursiva.");
        p.correcta = 'b';
        p.explicacion =
            "Toda funcion recursiva requiere un caso base (condicion de "
            "parada sin nueva llamada) y un caso recursivo que acerque los "
            "parametros a ese caso base en cada paso. Sin ambos, las llamadas "
            "se apilan indefinidamente hasta agotar la pila (Stack Overflow).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 2;
        p.enunciado =
            "Que estructura de datos utiliza internamente el sistema para "
            "gestionar los registros de activacion (Stack Frames) de las "
            "llamadas recursivas?";
        p.opciones.push_back(
            "Una cola con politica FIFO (First In, First Out), liberando "
            "primero la llamada mas antigua.");
        p.opciones.push_back(
            "Una lista circular que recorre los registros de activacion de "
            "forma secuencial.");
        p.opciones.push_back(
            "Una pila con politica LIFO (Last In, First Out), donde el ultimo "
            "registro apilado es el primero en desapilarse al retornar.");
        p.opciones.push_back(
            "Un arbol binario ordenado segun la direccion de retorno de cada "
            "invocacion.");
        p.correcta = 'c';
        p.explicacion =
            "El Call Stack funciona estrictamente bajo politica LIFO: cada "
            "invocacion apila su Stack Frame (parametros, variables locales y "
            "direccion de retorno), y al finalizar la llamada mas reciente se "
            "desapila primero para reanudar a quien la invoco.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 3;
        p.enunciado =
            "Dada la funcion:\n"
            "  void f(int n) {\n"
            "      if (n > 0) {\n"
            "          f(n - 1);\n"
            "          cout << n << \" \";\n"
            "      }\n"
            "  }\n"
            "Si se invoca f(4);, cual es la salida exacta por pantalla?";
        p.opciones.push_back("1 2 3 4");
        p.opciones.push_back("4 3 2 1");
        p.opciones.push_back("0 1 2 3 4");
        p.opciones.push_back("4 3 2 1 0");
        p.correcta = 'a';
        p.explicacion =
            "En el camino de ida se apilan f(4), f(3), f(2), f(1) y f(0). "
            "f(0) no entra al if y retorna sin imprimir. Como el cout esta "
            "despues de la llamada recursiva, se ejecuta al desapilar en orden "
            "LIFO: primero n=1, luego 2, 3 y finalmente 4.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 4;
        p.enunciado =
            "Dada la funcion:\n"
            "  void f(char *p) {\n"
            "      if (*p != '\\0') {\n"
            "          f(p + 1);\n"
            "          cout << *p;\n"
            "      }\n"
            "  }\n"
            "Si se declara char cad[] = \"C++\"; y se invoca f(cad);, que "
            "imprime y en que fase de la pila se ejecuta el cout?";
        p.opciones.push_back("Imprime C++ en el camino de ida (apilado).");
        p.opciones.push_back(
            "Imprime C++ en el camino de retorno (desapilado).");
        p.opciones.push_back("Imprime ++C en el camino de ida (apilado).");
        p.opciones.push_back(
            "Imprime ++C en el camino de retorno (desapilado).");
        p.correcta = 'd';
        p.explicacion =
            "Los marcos avanzan por la cadena apilando 'C', '+', '+' hasta "
            "alcanzar '\\0' (caso base implicito). Al estar cout << *p "
            "despues de f(p + 1), se ejecuta en el retorno (desapilado) desde "
            "el ultimo caracter hacia el primero, imprimiendo \"++C\".";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 5;
        p.enunciado =
            "En la funcion recursiva mayor(int v[], int n), que sucede con la "
            "complejidad temporal en el peor caso si se omite la variable "
            "auxiliar int may y se llama a mayor(v, n - 1) dos veces dentro de "
            "un operador ternario?";
        p.opciones.push_back(
            "Se mantiene en O(n), porque el compilador almacena "
            "automaticamente en cache el resultado de la primera invocacion.");
        p.opciones.push_back(
            "Se degrada de O(n) a O(n log n) al dividir el vector en "
            "subproblemas independientes.");
        p.opciones.push_back(
            "Se degrada de O(n) a O(2^n), porque en el peor caso cada "
            "invocacion dispara dos llamadas recursivas identicas.");
        p.opciones.push_back(
            "Mejora de O(n) a O(log n) al reducir el tamano del Stack Frame "
            "eliminando una variable local.");
        p.correcta = 'c';
        p.explicacion =
            "Si v[n] es menor o igual que el maximo previo (vector ordenado "
            "descendentemente), el ternario evalua mayor(v, n - 1) en la "
            "condicion y vuelve a invocar mayor(v, n - 1) en la rama falsa. "
            "La recurrencia pasa de T(n) = T(n-1) + c a T(n) = 2*T(n-1) + c, "
            "degradando el tiempo de O(n) a O(2^n).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 6;
        p.enunciado =
            "En las Torres de Hanoi con n = 6 discos, cuantos movimientos "
            "exactos se realizan segun la formula 2^n - 1?";
        p.opciones.push_back("31");
        p.opciones.push_back("63");
        p.opciones.push_back("64");
        p.opciones.push_back("127");
        p.correcta = 'b';
        p.explicacion =
            "La relacion de recurrencia M(n) = 2*M(n-1) + 1 con M(1) = 1 tiene "
            "como solucion cerrada M(n) = 2^n - 1. Para n = 6, resulta "
            "2^6 - 1 = 64 - 1 = 63 movimientos.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 7;
        p.enunciado =
            "Cual es la complejidad temporal y cual es la complejidad espacial "
            "(uso maximo simultaneo del Call Stack) del algoritmo recursivo de "
            "Torres de Hanoi para n discos?";
        p.opciones.push_back("Temporal O(2^n) y Espacial O(n).");
        p.opciones.push_back("Temporal O(2^n) y Espacial O(2^n).");
        p.opciones.push_back("Temporal O(n^2) y Espacial O(n).");
        p.opciones.push_back("Temporal O(n log n) y Espacial O(log n).");
        p.correcta = 'a';
        p.explicacion =
            "El arbol de llamadas de Hanoi ejecuta 2^n - 1 movimientos, por lo "
            "que su tiempo es O(2^n). Sin embargo, las llamadas se ejecutan en "
            "profundidad y reutilizan la pila al retornar, manteniendo como "
            "maximo una rama de altura n activa en el Call Stack: espacio O(n).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 8;
        p.enunciado =
            "Respecto a la recursividad en C++, cual de las siguientes "
            "afirmaciones es VERDADERA?";
        p.opciones.push_back(
            "Una funcion recursiva siempre es mas rapida y consume menos "
            "memoria que su equivalente iterativa.");
        p.opciones.push_back(
            "La funcion main() debe ser obligatoriamente recursiva para poder "
            "utilizar el Call Stack.");
        p.opciones.push_back(
            "Una funcion recursiva no puede recibir punteros ni parametros por "
            "referencia.");
        p.opciones.push_back(
            "Toda funcion recursiva puede reescribirse de forma iterativa, "
            "aunque en problemas como arboles o Torres de Hanoi la recursion "
            "suele resultar mas clara y directa.");
        p.correcta = 'd';
        p.explicacion =
            "Computacionalmente recursion e iteracion son equivalentes (toda "
            "recursion puede simularse iterativamente con una pila explicita). "
            "La recursion suele tener mayor overhead de memoria y llamadas, "
            "pero aporta claridad natural en estructuras jerarquicas y "
            "problemas divididos en subproblemas.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 9;
        p.enunciado =
            "Cual es el problema principal de calcular el n-esimo termino de "
            "Fibonacci con la implementacion recursiva directa "
            "return fib(n - 1) + fib(n - 2);?";
        p.opciones.push_back(
            "Carece de casos base posibles, por lo que entra siempre en "
            "recursion infinita.");
        p.opciones.push_back(
            "Produce recomputacion exponencial redundante de los mismos "
            "subproblemas, con complejidad temporal O(2^n).");
        p.opciones.push_back(
            "Impide utilizar valores de retorno enteros al combinar dos "
            "llamadas recursivas en una misma suma.");
        p.opciones.push_back(
            "Consume memoria espacial O(2^n) simultanea en el Call Stack "
            "durante su ejecucion.");
        p.correcta = 'b';
        p.explicacion =
            "Aunque fib tiene casos base claros (n == 0 y n == 1) y usa "
            "espacio O(n) en la pila, las ramas se solapan y recalculan los "
            "mismos valores una y otra vez, generando un costo temporal "
            "exponencial O(2^n) frente al O(n) iterativo.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 10;
        p.enunciado =
            "En el patron de diseno de clases recursivas evaluado en examenes "
            "(como ListaRecursiva o ColaDeTareasUrgentes), para que se utiliza "
            "un metodo privado auxiliar (helper)?";
        p.opciones.push_back(
            "Para exponer directamente los punteros internos de los nodos al "
            "codigo cliente en main().");
        p.opciones.push_back(
            "Para evitar la creacion de registros de activacion en el Call "
            "Stack durante las llamadas recursivas.");
        p.opciones.push_back(
            "Para mantener una interfaz publica limpia ocultando parametros de "
            "estado interno (como punteros a nodos o estructuras temporales "
            "auxiliares) necesarios en cada llamada recursiva.");
        p.opciones.push_back(
            "Porque en C++ los metodos public de una clase no pueden invocarse "
            "recursivamente a si mismos.");
        p.correcta = 'c';
        p.explicacion =
            "El metodo publico expone una firma simple al usuario de la clase "
            "(respetando el encapsulamiento) y delega la recursion en un "
            "helper privado que recibe el estado interno requerido en cada "
            "paso, como el nodo actual o una cola auxiliar para restaurar datos.";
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
    cout << "  Modulo 2: Recursividad y Pila de Ejecucion (Call Stack)\n";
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
