#include <cctype>
#include <iostream>
#include <queue>
#include <stack>
#include <string>

using namespace std;

// ============================================================================
// PARTE A: MiCola<T> simulada unicamente con dos stack<T>
// (No usar queue, list ni vector)
// ============================================================================

template <class T>
class MiCola {
private:
    stack<T> pilaEntrada;
    stack<T> pilaSalida;

    // Solo vuelca los elementos de pilaEntrada hacia pilaSalida cuando pilaSalida.empty().
    void transferirSiNecesario() {
        // TODO: Implementar aquí
    }

public:
    // Encola un elemento al final de la cola simulada.
    void encolar(T elemento) {
        // TODO: Implementar aquí
    }

    // Desencola y retorna el elemento del frente.
    // Si esta vacia, imprime un mensaje de error y retorna T() (o -1 para int si se desea distinguir).
    T desencolar() {
        // TODO: Implementar aquí
        return T();
    }

    // Retorna el elemento del frente sin eliminarlo.
    T verFrente() {
        // TODO: Implementar aquí
        return T();
    }

    // Retorna true si ambas pilas estan vacias.
    bool estaVacia() const {
        // TODO: Implementar aquí
        return false;
    }
};

// ============================================================================
// PARTE B: Verificador de Palindromos con stack<char> + queue<char>
// ============================================================================

// Retorna true si 'texto' es un palindromo ignorando espacios y diferencias entre
// mayusculas y minusculas (usando tolower), comparando la lectura FIFO de queue<char>
// contra la lectura LIFO de stack<char>.
bool esPalindromo(const string& texto) {
    // TODO: Implementar aquí
    return false;
}

// ============================================================================
// PARTE C: Sistema Undo/Redo (rewind y redo) con dos stack<string>
// ============================================================================

// Deshace hasta 'n' acciones moviendolas de 'realizadas' a 'deshechas',
// controlando !realizadas.empty() para evitar segmentation fault.
void rewind(int n, stack<string>& realizadas, stack<string>& deshechas) {
    // TODO: Implementar aquí
}

// Rehace 1 accion moviendola de 'deshechas' a 'realizadas' si !deshechas.empty().
void redo(stack<string>& realizadas, stack<string>& deshechas) {
    // TODO: Implementar aquí
}

// Muestra los elementos de 's' de cima a base (por ejemplo separados por espacios o comas y cerrando con salto de linea)
// restaurando 's' exactamente a su estado original (usando una pila auxiliar o copia).
void mostrarSinDestruir(stack<string>& s) {
    // TODO: Implementar aquí
}

int main() {
    cout << "=== EJERCICIO 3: PATRONES DE PARCIAL CON STL (STACK Y QUEUE) ===" << endl << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte A: MiCola<int> con dos stack<int>
    // ------------------------------------------------------------------------
    cout << "--- PARTE A: MiCola<int> con dos pilas ---" << endl;
    MiCola<int> cola;
    cola.encolar(10);
    cola.encolar(20);
    cola.encolar(30);

    cout << "1) verFrente() tras encolar 10, 20, 30:" << endl;
    cout << "   [ESPERADO] 10" << endl;
    cout << "   [OBTENIDO] " << cola.verFrente() << endl << endl;

    int primero = cola.desencolar();
    cout << "2) Primer desencolar():" << endl;
    cout << "   [ESPERADO] 10" << endl;
    cout << "   [OBTENIDO] " << primero << endl << endl;

    cola.encolar(40);
    int segundo = cola.desencolar();
    int tercero = cola.desencolar();
    int cuarto = cola.desencolar();

    cout << "3) Siguientes 3 desencolados tras encolar 40:" << endl;
    cout << "   [ESPERADO] 20, 30, 40" << endl;
    cout << "   [OBTENIDO] " << segundo << ", " << tercero << ", " << cuarto << endl << endl;

    cout << "4) estaVacia() al finalizar:" << endl;
    cout << "   [ESPERADO] true" << endl;
    cout << "   [OBTENIDO] " << (cola.estaVacia() ? "true" : "false") << endl << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte B: esPalindromo
    // ------------------------------------------------------------------------
    cout << "--- PARTE B: Verificador de Palindromos ---" << endl;
    string frases[] = {
        "Anita lava la tina",
        "Neuquen",
        "Algoritmos",
        "La ruta natural"
    };
    bool esperadosPal[] = {true, true, false, true};

    for (int i = 0; i < 4; i++) {
        cout << i + 1 << ") \"" << frases[i] << "\":" << endl;
        cout << "   [ESPERADO] " << (esperadosPal[i] ? "true" : "false") << endl;
        cout << "   [OBTENIDO] " << (esPalindromo(frases[i]) ? "true" : "false") << endl << endl;
    }

    // ------------------------------------------------------------------------
    // Pruebas Parte C: Sistema Undo/Redo
    // ------------------------------------------------------------------------
    cout << "--- PARTE C: Sistema Undo/Redo ---" << endl;
    stack<string> realizadas;
    stack<string> deshechas;

    realizadas.push("Escribir");
    realizadas.push("Negrita");
    realizadas.push("InsertarImg");
    realizadas.push("Guardar");

    rewind(2, realizadas, deshechas);
    redo(realizadas, deshechas);

    int tamPrevio = (int)realizadas.size();

    cout << "1) Pila tras rewind(2) y redo(1) (de cima a base):" << endl;
    cout << "   [ESPERADO] InsertarImg, Negrita, Escribir" << endl;
    cout << "   [OBTENIDO] ";
    mostrarSinDestruir(realizadas);
    cout << endl;

    cout << "2) Tamano de 'realizadas' tras mostrarSinDestruir:" << endl;
    cout << "   [ESPERADO] 3 (tamano antes de mostrar: " << tamPrevio << ")" << endl;
    cout << "   [OBTENIDO] " << realizadas.size() << endl;

    return 0;
}
