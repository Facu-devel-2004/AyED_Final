#include <array>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Pregunta {
    std::string enunciado;
    std::array<std::string, 4> opciones;
    char correcta;
    std::string explicacion;
};

static std::string recortarEspacios(const std::string& texto) {
    size_t inicio = 0;
    while (inicio < texto.size() &&
           std::isspace(static_cast<unsigned char>(texto[inicio]))) {
        ++inicio;
    }
    size_t fin = texto.size();
    while (fin > inicio &&
           std::isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        --fin;
    }
    return texto.substr(inicio, fin - inicio);
}

static char leerRespuesta(bool& eofAlcanzado) {
    std::string linea;
    while (true) {
        std::cout << "Tu respuesta (a, b, c o d): ";
        if (!std::getline(std::cin, linea)) {
            eofAlcanzado = true;
            return '\0';
        }
        std::string limpia = recortarEspacios(linea);
        if (limpia.size() == 1) {
            char c = static_cast<char>(
                std::tolower(static_cast<unsigned char>(limpia[0])));
            if (c == 'a' || c == 'b' || c == 'c' || c == 'd') {
                return c;
            }
        }
        std::cout << "Entrada invalida. Por favor, ingresa unicamente a, b, c o d.\n";
    }
}

static size_t indiceDeOpcion(char letra) {
    return static_cast<size_t>(letra - 'a');
}

int main() {
    const std::vector<Pregunta> preguntas = {
        {
            "En C++, ¿qué operador permite acceder al valor almacenado en la dirección de memoria a la que apunta un puntero?",
            {
                "&",
                ".",
                "*",
                "->"
            },
            'c',
            "El operador unario * (indirección o desreferenciación) accede al dato almacenado en la dirección guardada por el puntero. & obtiene una dirección, . accede a miembros de un objeto/estructura directa, y -> accede a un miembro específico a través de un puntero."
        },
        {
            "En C++11, ¿qué sucede si se ejecuta el siguiente fragmento de código?\n\n"
            "    int* ptr = nullptr;\n"
            "    *ptr = 10;",
            {
                "Comportamiento indefinido en tiempo de ejecución, provocando típicamente una violación de segmento (segmentation fault).",
                "Error de compilación, porque nullptr no puede asignarse a un puntero de tipo int*.",
                "Se reserva automáticamente memoria dinámica en el Heap para almacenar el valor 10.",
                "Se inicializa el puntero con la dirección de la constante 10 sin generar errores."
            },
            'a',
            "nullptr es un literal de puntero nulo válido en tiempo de compilación, pero desreferenciarlo (*ptr = 10) intenta escribir en una dirección inválida, produciendo comportamiento indefinido y normalmente una violación de segmento en tiempo de ejecución."
        },
        {
            "Con respecto a la gestión de memoria dinámica en C++ mediante new y delete, indique cuál de las siguientes afirmaciones es FALSA:",
            {
                "El operador new reserva memoria en el Heap en tiempo de ejecución y devuelve la dirección del bloque asignado.",
                "Cuando se reserva un arreglo dinámico con new T[n], la liberación correspondiente debe realizarse con delete[].",
                "Después de ejecutar delete ptr;, asignar ptr = nullptr; es una buena práctica para evitar punteros colgantes (dangling pointers).",
                "El compilador libera automáticamente la memoria reservada con new en cuanto la variable puntero sale de su ámbito (scope)."
            },
            'd',
            "Al salir del ámbito solo se destruye la variable puntero ubicada en el Stack; la memoria reservada con new en el Heap NO se libera automáticamente. Si no se invoca delete (o delete[]), se produce una fuga de memoria (memory leak)."
        },
        {
            "Dadas las siguientes definiciones y la reserva de un arreglo dinámico de 4 elementos:\n\n"
            "    typedef struct {\n"
            "        int dia, mes, anio;\n"
            "    } FECHA;\n\n"
            "    typedef struct {\n"
            "        char nombre[20];\n"
            "        FECHA nac;\n"
            "        long int dni;\n"
            "    } persona;\n\n"
            "    persona *ps = new persona[4];\n\n"
            "¿Cuál de las siguientes expresiones accede correctamente al campo dia del TERCER elemento del arreglo?",
            {
                "(ps + 2)->nac->dia",
                "(ps + 2)->nac.dia",
                "*ps[2].nac.dia",
                "(ps + 3)->nac.dia"
            },
            'b',
            "El tercer elemento tiene índice 2, cuya dirección es (ps + 2). Como (ps + 2) es un puntero a persona, se usa -> para acceder a nac; como nac es una estructura FECHA por valor (no un puntero), se usa . para acceder a dia."
        },
        {
            "¿Cuál es la sintaxis correcta del prototipo de una función ordenar que recibe un arreglo de enteros, su tamaño y un puntero a función compara que toma dos parámetros int y devuelve bool?",
            {
                "void ordenar(int v[], int n, bool *compara(int, int));",
                "void ordenar(int v[], int n, bool compara*(int, int));",
                "void ordenar(int v[], int n, bool (*compara)(int, int));",
                "void ordenar(int v[], int n, (*bool) compara(int, int));"
            },
            'c',
            "Los paréntesis en (*compara) son obligatorios porque () tiene mayor precedencia que *. Sin ellos, bool *compara(int, int) declara una función que retorna un puntero bool* en lugar de un puntero a una función que retorna bool."
        },
        {
            "Si un puntero int *p apunta a la dirección base 1000 (en decimal) de un arreglo de enteros en una arquitectura donde sizeof(int) == 4, ¿a qué dirección de memoria hace referencia p + 3?",
            {
                "1003",
                "1012",
                "1004",
                "1016"
            },
            'b',
            "La aritmética de punteros escala el desplazamiento por el tamaño del tipo apuntado: direccion = base + n * sizeof(T). Por lo tanto, 1000 + 3 * 4 = 1012."
        },
        {
            "Dada la jerarquía de herencia pública class Circulo4 : public Punto3, al instanciar y luego destruir un objeto automático Circulo4 c; en el Stack, ¿cuál es el orden exacto de ejecución de constructores y destructores?",
            {
                "Constructor Circulo4 -> Constructor Punto3 -> Destructor Circulo4 -> Destructor Punto3.",
                "Constructor Punto3 -> Constructor Circulo4 -> Destructor Punto3 -> Destructor Circulo4.",
                "Constructor Circulo4 -> Constructor Punto3 -> Destructor Punto3 -> Destructor Circulo4.",
                "Constructor Punto3 -> Constructor Circulo4 -> Destructor Circulo4 -> Destructor Punto3."
            },
            'd',
            "Primero se construye la clase base (Punto3) y luego la derivada (Circulo4). Al salir del ámbito, la destrucción sigue el orden inverso (LIFO): primero ~Circulo4() y finalmente ~Punto3()."
        },
        {
            "¿Qué garantiza el calificador const al final del encabezado de un método de clase, como en double obtieneRadio() const;?",
            {
                "Que el método no modificará los atributos (el estado interno) del objeto sobre el que se invoca.",
                "Que el valor double retornado no puede asignarse a una variable local modificable.",
                "Que el método solo puede ser invocado una vez por cada instancia creada.",
                "Que el método se ejecuta obligatoriamente en tiempo de compilación en lugar de en tiempo de ejecución."
            },
            'a',
            "El calificador const al final de un método hace que el puntero implícito this apunte a un objeto constante (const Clase* const), impidiendo modificar atributos del objeto y permitiendo invocar el método sobre objetos const."
        },
        {
            "Teniendo un puntero persona *p (donde nac es un miembro de tipo FECHA por valor dentro de persona) y una función void printfecha(FECHA *f);, ¿cómo se pasa correctamente la dirección del subcampo nac a dicha función?",
            {
                "printfecha(p->nac);",
                "printfecha(*p.nac);",
                "printfecha(&(p->nac));",
                "printfecha(&p.nac);"
            },
            'c',
            "Como p es un puntero a persona, se accede al campo nac (de tipo FECHA) mediante p->nac y luego se toma su dirección con & para obtener un FECHA*. p.nac falla porque p es puntero, y p->nac sin & pasa una copia por valor."
        },
        {
            "Al recorrer un arreglo de punteros a clase base Sensor* sensores[3] que apunta a instancias de SensorTemperatura y SensorPresion, ¿qué mecanismo permite que la llamada sensores[i]->leer() ejecute el método de la clase derivada correspondiente en tiempo de ejecución?",
            {
                "La sobrecarga de funciones (overloading) resuelta en tiempo de compilación.",
                "El polimorfismo mediante ligadura dinámica (late binding) habilitada por funciones miembro virtual.",
                "La composición de clases combinada con el operador de resolución de ámbito ::.",
                "El pasaje de argumentos predeterminados en el constructor de la clase base."
            },
            'b',
            "Declarar leer() como virtual en la clase base Sensor habilita la ligadura dinámica (late binding): a través del puntero base, C++ despacha en tiempo de ejecución la implementación sobrescrita de la clase derivada real."
        }
    };

    const size_t totalPreguntas = preguntas.size();
    std::vector<char> respuestasUsuario(totalPreguntas, '\0');

    std::cout << "====================================================================\n";
    std::cout << "  SIMULACRO DE EXAMEN TEORICO - MODULO 1 (AyED - FCEFyN - UNC)\n";
    std::cout << "====================================================================\n";
    std::cout << "  Cantidad de preguntas : " << totalPreguntas << " (10 puntos c/u)\n";
    std::cout << "  Criterio de aprobacion: >= 60% (6.0 / 10.0)\n";
    std::cout << "  Modo examen           : La correccion se mostrara al finalizar.\n";
    std::cout << "====================================================================\n\n";

    bool eofAlcanzado = false;
    for (size_t i = 0; i < totalPreguntas; ++i) {
        std::cout << "--------------------------------------------------------------------\n";
        std::cout << "Pregunta " << (i + 1) << " de " << totalPreguntas << "\n";
        std::cout << "--------------------------------------------------------------------\n";
        std::cout << preguntas[i].enunciado << "\n\n";

        for (size_t j = 0; j < 4; ++j) {
            char letra = static_cast<char>('a' + j);
            std::cout << "  " << letra << ") " << preguntas[i].opciones[j] << "\n";
        }
        std::cout << "\n";

        respuestasUsuario[i] = leerRespuesta(eofAlcanzado);
        if (eofAlcanzado) {
            std::cout << "\nEntrada finalizada prematuramente. Abortando simulacro.\n";
            return 1;
        }
        std::cout << "\n";
    }

    int correctas = 0;
    for (size_t i = 0; i < totalPreguntas; ++i) {
        if (respuestasUsuario[i] == preguntas[i].correcta) {
            ++correctas;
        }
    }

    const double puntaje100 = (static_cast<double>(correctas) * 100.0) /
                              static_cast<double>(totalPreguntas);
    const double calificacion10 = puntaje100 / 10.0;
    const bool aprobado = puntaje100 >= 60.0;

    std::cout << "====================================================================\n";
    std::cout << "              REVISION DEL INTENTO - FCEFyN VIRTUAL                 \n";
    std::cout << "====================================================================\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "  Respuestas correctas : " << correctas << " / " << totalPreguntas << "\n";
    std::cout << "  Puntaje total        : " << std::setprecision(0) << puntaje100
              << " / 100 (" << puntaje100 << "%)\n";
    std::cout << "  Calificacion         : " << std::setprecision(1) << calificacion10
              << " / 10.0\n";
    std::cout << "  Estado               : "
              << (aprobado ? "APROBADO (>= 60%)" : "DESAPROBADO (< 60%)") << "\n";
    std::cout << "====================================================================\n\n";

    // Tabla resumen
    std::cout << "+----------+----------+----------+--------------+--------+\n";
    std::cout << "| Pregunta | Tu resp. | Correcta | Estado       | Puntos |\n";
    std::cout << "+----------+----------+----------+--------------+--------+\n";
    for (size_t i = 0; i < totalPreguntas; ++i) {
        bool ok = (respuestasUsuario[i] == preguntas[i].correcta);
        std::cout << "| " << std::left << std::setw(8) << ("P" + std::to_string(i + 1))
                  << " | " << std::setw(8) << std::string(1, respuestasUsuario[i])
                  << " | " << std::setw(8) << std::string(1, preguntas[i].correcta)
                  << " | " << std::setw(12) << (ok ? "[CORRECTA]" : "[INCORRECTA]")
                  << " | " << std::right << std::setw(6) << (ok ? "10/10" : "0/10")
                  << " |\n";
    }
    std::cout << "+----------+----------+----------+--------------+--------+\n\n";

    // Detalle pregunta por pregunta
    std::cout << "==================== DETALLE DE LA REVISION ====================\n\n";
    for (size_t i = 0; i < totalPreguntas; ++i) {
        bool ok = (respuestasUsuario[i] == preguntas[i].correcta);
        size_t idxCorrecta = indiceDeOpcion(preguntas[i].correcta);
        size_t idxUsuario = indiceDeOpcion(respuestasUsuario[i]);

        std::cout << "Pregunta " << (i + 1) << ": "
                  << (ok ? "[CORRECTA]" : "[INCORRECTA]") << "\n";
        std::cout << "  Tu respuesta    : " << respuestasUsuario[i] << ") "
                  << preguntas[i].opciones[idxUsuario] << "\n";
        std::cout << "  Opcion correcta : " << preguntas[i].correcta << ") "
                  << preguntas[i].opciones[idxCorrecta] << "\n";
        std::cout << "  Explicacion     : " << preguntas[i].explicacion << "\n\n";
    }

    return 0;
}
