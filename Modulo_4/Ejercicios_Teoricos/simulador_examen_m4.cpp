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
            "(Notaciones Asintoticas) Si un algoritmo ejecuta exactamente n^3 "
            "operaciones en absolutamente todas las entradas de tamano n (como "
            "la multiplicacion clasica de matrices cuadradas N x N), cual es "
            "la notacion asintotica mas precisa y rigurosa para describir su "
            "complejidad temporal?";
        p.opciones.push_back(
            "O(n^2), porque la cota superior descarta un grado polinomial "
            "cuando los tres ciclos estan anidados.");
        p.opciones.push_back(
            "Omega(n^4), porque establece un piso minimo estricto por encima "
            "del crecimiento cubico observado.");
        p.opciones.push_back(
            "Theta(n^3), porque sus cotas asintoticas superior e inferior "
            "coinciden exactamente en orden cubico.");
        p.opciones.push_back(
            "O(5n^3), porque debe conservar el coeficiente constante "
            "multiplicativo para distinguirla del caso lineal.");
        p.correcta = 'c';
        p.explicacion =
            "Cuando la cota superior O(n^3) y la cota inferior Omega(n^3) "
            "coinciden (como ocurre en tres ciclos anidados de longitud N sin "
            "cortes tempranos), la notacion mas precisa es la cota ajustada "
            "Theta(n^3). Ademas, nunca deben dejarse constantes dentro de la "
            "notacion asintotica.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 2;
        p.enunciado =
            "(Errores Comunes de Analisis) Cual de las siguientes expresiones "
            "o afirmaciones representa un uso CORRECTO de la notacion "
            "asintotica?";
        p.opciones.push_back(
            "\"Este algoritmo de busqueda tiene complejidad O(1) en el mejor "
            "caso, garantizando un techo minimo\".");
        p.opciones.push_back(
            "\"El algoritmo requiere exactamente O(5n^2) operaciones, "
            "manteniendo el coeficiente dominante para mayor precision\".");
        p.opciones.push_back(
            "\"Un algoritmo O(n log n) siempre es mas rapido en tiempo de "
            "ejecucion que uno O(n^2) para n = 5\".");
        p.opciones.push_back(
            "\"En el analisis asintotico se descartan constantes "
            "multiplicativas y terminos de menor orden, empleando Theta cuando "
            "coinciden las cotas\".");
        p.correcta = 'd';
        p.explicacion =
            "Las tres primeras opciones reproducen errores tipicos de examen: "
            "usar Big O para el mejor caso (corresponde Omega), conservar "
            "constantes multiplicativas dentro de O(5n^2) y olvidar que la "
            "comparacion asintotica aplica para n -> inf (para n = 5 un "
            "metodo cuadratico simple suele ser mas veloz). La opcion d "
            "describe el criterio correcto.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 3;
        p.enunciado =
            "(Conteo de Bucles) Cual es la complejidad temporal del siguiente "
            "fragmento de codigo en C++?\n"
            "  for (int i = 0; i < n; i++) {\n"
            "      for (int j = 0; j < i; j++) {\n"
            "          sum++;\n"
            "      }\n"
            "  }";
        p.opciones.push_back(
            "Theta(n), porque el indice interno j depende directamente de i y "
            "solo avanza en una pasada lineal.");
        p.opciones.push_back(
            "Theta(n^2), porque la suma triangular de iteraciones internas es "
            "n(n - 1) / 2, de orden cuadratico.");
        p.opciones.push_back(
            "Theta(n log n), porque en cada iteracion del ciclo externo el "
            "limite del ciclo interno se reduce a la mitad.");
        p.opciones.push_back(
            "Theta(n^3), porque al combinarse dos ciclos anidados dependientes "
            "el termino dominante se eleva al cubo.");
        p.correcta = 'b';
        p.explicacion =
            "Para i = 0, 1, 2, ..., n - 1, el ciclo interno ejecuta "
            "0 + 1 + 2 + ... + (n - 1) = n(n - 1)/2 iteraciones exactas "
            "(independientes de los datos de entrada). El termino dominante es "
            "(1/2)n^2, por lo que la cota exacta es Theta(n^2).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 4;
        p.enunciado =
            "(Cuadraticos y Costo de Swaps) Si se necesita ordenar un arreglo "
            "pequeno de estructuras muy pesadas en bytes, donde copiar o "
            "intercambiar elementos en memoria resulta extremadamente costoso "
            "frente a comparar sus claves, que algoritmo cuadratico garantiza "
            "a lo sumo O(n) intercambios incluso en el peor caso?";
        p.opciones.push_back(
            "Selection Sort, porque busca la posicion del minimo en cada "
            "pasada y efectua como maximo un intercambio por iteracion externa.");
        p.opciones.push_back(
            "Bubble Sort (con bandera), porque al detectar elementos "
            "adyacentes desordenados reduce a un unico intercambio las "
            "inversiones totales.");
        p.opciones.push_back(
            "Insertion Sort, porque desplaza elementos de a una posicion "
            "evitando completamente las escrituras cuando la entrada esta "
            "invertida.");
        p.opciones.push_back(
            "Shell Sort, porque al utilizar incrementos decrecientes ejecuta "
            "siempre menos de n movimientos totales en cualquier arreglo.");
        p.correcta = 'a';
        p.explicacion =
            "Selection Sort realiza siempre Theta(n^2) comparaciones, pero en "
            "cada pasada externa (n - 1 pasadas) ejecuta a lo sumo 1 swap para "
            "ubicar el minimo definitivo, acotando las escrituras a O(n). "
            "Tanto Bubble Sort como Insertion Sort realizan O(n^2) movimientos "
            "en el peor caso.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 5;
        p.enunciado =
            "(Shell Sort y Secuencias de Gap) Por que Shell Sort implementado "
            "con la secuencia de incrementos gap = n/2, n/4, ..., 1 "
            "(potencias de 2) puede degradarse a O(n^2) en el peor caso?";
        p.opciones.push_back(
            "Porque cada pasada de insercion reserva un arreglo auxiliar de "
            "tamano O(n) que duplica el trabajo de copiado.");
        p.opciones.push_back(
            "Porque la division entera por 2 impide que la brecha alcance el "
            "valor gap = 1 en arreglos de tamano impar.");
        p.opciones.push_back(
            "Porque los elementos en posiciones pares e impares no se comparan "
            "ni se mezclan entre si hasta la pasada final gap = 1.");
        p.opciones.push_back(
            "Porque al elegir siempre el primer elemento como pivote el arbol "
            "de llamadas recursivas degenera en una cadena lineal.");
        p.correcta = 'c';
        p.explicacion =
            "Cuando todos los gaps iniciales son pares (potencias de 2), las "
            "sublistas de indices pares e impares permanecen completamente "
            "aisladas hasta gap = 1. Si los mayores estan en posiciones pares "
            "y los menores en impares, la ultima pasada enfrenta un escenario "
            "cuadratico O(n^2). Secuencias como Hibbard (2^k - 1) o gap / 2.2 "
            "evitan ese problema.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 6;
        p.enunciado =
            "(Estabilidad y Espacio en Merge Sort) Respecto a Merge Sort, "
            "cual de las siguientes afirmaciones es VERDADERA?";
        p.opciones.push_back(
            "Ordena in-place usando O(1) de memoria auxiliar, aunque su peor "
            "caso puede degradarse a O(n^2).");
        p.opciones.push_back(
            "Garantiza complejidad Theta(n log n) en todos los casos y es "
            "estable, pero NO es in-place porque requiere O(n) de memoria "
            "adicional.");
        p.opciones.push_back(
            "Es un algoritmo inestable por defecto cuyo mejor caso desciende a "
            "O(n) cuando el arreglo ya viene ordenado.");
        p.opciones.push_back(
            "Concentra su trabajo pesado al dividir mediante un pivote durante "
            "la ida y omite la etapa de combinacion en el retorno.");
        p.correcta = 'b';
        p.explicacion =
            "Merge Sort divide siempre el arreglo por la mitad y fusiona en el "
            "retorno, garantizando Theta(n log n) en mejor, promedio y peor "
            "caso, y preservando la estabilidad cuando merge() usa <=. Su "
            "desventaja principal es necesitar arreglos temporales de tamano "
            "O(n) (no es in-place).";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 7;
        p.enunciado =
            "(Heap Sort - Modelo Examen ARK) En un Max-Heap implementado de "
            "forma implicita dentro de un arreglo (indexado desde 0), cual es "
            "la complejidad temporal de construir el heap inicial (Fase 1), la "
            "complejidad total del algoritmo (Fase 1 + Fase 2 de extracciones) "
            "y cuanta memoria auxiliar requiere Heap Sort?";
        p.opciones.push_back(
            "Construccion en O(n^2), ordenamiento total en O(n^2) en el peor "
            "caso y espacio auxiliar O(n).");
        p.opciones.push_back(
            "Construccion en O(log n), ordenamiento total garantizado en "
            "Theta(n) y espacio auxiliar O(n).");
        p.opciones.push_back(
            "Construccion en O(n log n), ordenamiento total con peor caso "
            "O(n^2) y espacio auxiliar O(log n).");
        p.opciones.push_back(
            "Construccion en O(n), ordenamiento total garantizado en "
            "Theta(n log n) y espacio auxiliar O(1) (in-place).");
        p.correcta = 'd';
        p.explicacion =
            "En Fase 1 (buildMaxHeap bottom-up desde n/2 - 1 hasta 0) la "
            "construccion cuesta O(n). En Fase 2 se extraen n - 1 maximos "
            "aplicando heapify en O(log n) cada vez, resultando en Theta(n log n) "
            "garantizado en todos los casos y con espacio extra O(1) in-place.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 8;
        p.enunciado =
            "(Peor Caso y Mejoras de Quick Sort) Cual de las siguientes "
            "situaciones provoca el peor caso O(n^2) en Quick Sort clasico "
            "(eligiendo siempre el ultimo elemento como pivote) y que "
            "optimizacion lo previene?";
        p.opciones.push_back(
            "Un arreglo ya ordenado o ordenado de forma inversa, lo cual se "
            "mitiga eligiendo el pivote mediante Mediana de Tres.");
        p.opciones.push_back(
            "Un arreglo con valores aleatorios uniformemente distribuidos, lo "
            "cual se mitiga reemplazando la particion por busqueda lineal.");
        p.opciones.push_back(
            "Un arreglo cuya longitud es potencia exacta de dos, lo cual se "
            "mitiga tomando siempre el primer elemento como pivote fijo.");
        p.opciones.push_back(
            "Un arreglo desordenado de menos de 20 elementos, lo cual se "
            "mitiga seleccionando el maximo absoluto como pivote.");
        p.correcta = 'a';
        p.explicacion =
            "Si el arreglo ya esta ordenado o invertido y se toma un extremo "
            "como pivote, cada particion produce subarreglos de tamano 0 y "
            "n - 1 (tiempo O(n^2) y pila O(n)). Elegir el pivote por Mediana "
            "de Tres (comparando primero, medio y ultimo) evita particiones "
            "extremas en entradas ordenadas.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 9;
        p.enunciado =
            "(Comparacion de Algoritmos Adaptativos) Dado un arreglo que ya se "
            "encuentra completamente ordenado de menor a mayor, que par de "
            "algoritmos presenta un mejor caso lineal O(n) gracias a su "
            "comportamiento adaptativo?";
        p.opciones.push_back(
            "Selection Sort y Heap Sort.");
        p.opciones.push_back(
            "Insertion Sort y Bubble Sort (con bandera de corte temprano).");
        p.opciones.push_back(
            "Merge Sort y Quick Sort clasico.");
        p.opciones.push_back(
            "Selection Sort y Merge Sort.");
        p.correcta = 'b';
        p.explicacion =
            "En una entrada ya ordenada, Bubble Sort con bandera detecta cero "
            "intercambios en la primera pasada (n - 1 comparaciones) y corta "
            "en O(n). Insertion Sort realiza n - 1 comparaciones sin "
            "desplazamientos internos, logrando tambien O(n). Selection, Heap, "
            "Merge y Quick Sort no tienen mejor caso lineal.";
        cuestionario.push_back(p);
    }

    {
        Pregunta p;
        p.numero = 10;
        p.enunciado =
            "(Seleccion por Parametros - Tabla 7) Un sistema embebido critico "
            "de tiempo real cuenta con memoria RAM muy restringida y debe "
            "ordenar grandes volumenes de datos (n >= 100,000) garantizando un "
            "tiempo acotado sin riesgo de peor caso cuadratico ni "
            "desbordamiento de pila. Que algoritmo de ordenamiento es el mas "
            "adecuado?";
        p.opciones.push_back(
            "Quick Sort recursivo clasico (tomando el ultimo elemento como "
            "pivote), por garantizar O(n log n) en el peor caso.");
        p.opciones.push_back(
            "Merge Sort estandar, por ejecutarse completamente in-place con "
            "espacio extra O(1) en arreglos contiguos.");
        p.opciones.push_back(
            "Heap Sort, porque garantiza Theta(n log n) en todos los casos "
            "usando solo O(1) de memoria adicional (in-place).");
        p.opciones.push_back(
            "Bubble Sort con bandera de corte temprano, por ofrecer cota "
            "asintotica inferior y superior Theta(n) para cualquier entrada "
            "grande.");
        p.correcta = 'c';
        p.explicacion =
            "Para n >= 100,000 se descartan algoritmos cuadraticos como Bubble "
            "Sort. Merge Sort exige O(n) de memoria extra (inviable en RAM "
            "muy restringida) y Quick Sort clasico tiene riesgo de peor caso "
            "O(n^2) y pila O(n). Heap Sort garantiza Theta(n log n) en peor "
            "caso con espacio O(1) in-place.";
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
    cout << "  Modulo 4: Analisis de Algoritmos y Metodos de Ordenamiento\n";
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
