#include <iostream>
#include <string>

using namespace std;

// ============================================================================
// PARTE A: PilaArreglo<T> y Balanceo de Expresiones ()[]{}
// ============================================================================

#define MAX_PILA 100

template <class T> class PilaArreglo {
private:
  T d[MAX_PILA];
  int p; // Indice del tope (-1 indica pila vacia)

public:
  // Inicializa p = -1.
  PilaArreglo() {
    // DONE: Implementar aquí
    p = -1;
  }

  // Inserta x en la cima si hay espacio disponible.
  void apilar(T x) {
    // DONE: Implementar aquí
    if (p < MAX_PILA - 1) {
      p++;
      d[p] = x;
    }

    return;
  }

  // Retorna el elemento en la cima (d[p]).
  T tope() {
    // DONE: Implementar aquí
    if (p >= 0) {
      return d[p];
    }
    return T();
  }

  // Borrado logico O(1) decrementando p si no esta vacia.
  void desapilar() {
    // DONE: Implementar aquí
    if (p >= 0) {
      p--;
    }
  }

  // Retorna true si la pila esta vacia (p == -1).
  bool pilavacia() {
    // DONE: Implementar aquí
    if (p == -1) {
      return true;
    }

    return false;
  }
};

// Verifica si una expresion tiene delimitadores (), [] y {} balanceados
// usando PilaArreglo<char> para detectar los 3 tipos de error:
// 1) Cierre con pila vacia
// 2) Desajuste de pareja en el tope
// 3) Aperturas sobrantes al finalizar el recorrido
bool estaBalanceada(const string &expr) {
  PilaArreglo<char> pila;
  for (char c : expr) {
    if (c == '(' || c == '[' || c == '{') {
      pila.apilar(c);
    } else if (c == ')' || c == ']' || c == '}') {
      if (pila.pilavacia()) {
        return false; // Error 1: cierre con pila vacia
      }
      char t = pila.tope();
      if ((c == ')' && t != '(') || (c == ']' && t != '[') ||
          (c == '}' && t != '{')) {
        return false; // Error 2: desajuste de pareja en el tope
      }
      pila.desapilar();
    }
  }
  return pila.pilavacia(); // Error 3: aperturas sobrantes si no quedo vacia
}

// ============================================================================
// PARTE B: ColaCircular<T> sobre Arreglo (Capacidad util real: MAX_COLA - 1 =
// 3)
// ============================================================================

#define MAX_COLA 4

template <class T> class ColaCircular {
private:
  T Q[MAX_COLA];
  int pi, pf; // pi: indice del frente | pf: indice del ultimo encolado

public:
  // Inicializa pi = 0 y pf = MAX_COLA - 1.
  ColaCircular() {
    // TODO: Implementar aquí
  }

  // Retorna true si la cola esta vacia: pi == (pf + 1) % MAX_COLA.
  bool colavacia() {
    // TODO: Implementar aquí
    return false;
  }

  // Retorna true si la cola esta llena: pi == (pf + 2) % MAX_COLA.
  bool colallena() {
    // TODO: Implementar aquí
    return false;
  }

  // Encola 'a' avanzando pf modularmente si la cola no esta llena.
  void encolar(T a) {
    // TODO: Implementar aquí
  }

  // Desencola avanzando pi modularmente si la cola no esta vacia.
  void desencolar() {
    // TODO: Implementar aquí
  }

  // Retorna el elemento del frente (Q[pi]).
  T tope() {
    // TODO: Implementar aquí
    return T();
  }

  // Retorna el ultimo elemento encolado (Q[pf]).
  T ultimo() {
    // TODO: Implementar aquí
    return T();
  }
};

// ============================================================================
// PARTE C: ColaDinamica O(1) con dos punteros (inicio y final) (Modelo Parcial
// 1)
// ============================================================================

struct NodoCola {
  int dato;
  NodoCola *siguiente;

  NodoCola(int a) : dato(a), siguiente(nullptr) {}
};

class ColaDinamica {
private:
  NodoCola *inicio;
  NodoCola *final;

public:
  ColaDinamica() : inicio(nullptr), final(nullptr) {}

  ~ColaDinamica() {
    while (inicio != nullptr) {
      NodoCola *aux = inicio;
      inicio = inicio->siguiente;
      delete aux;
    }
    final = nullptr;
  }

  void imprimir() {
    if (inicio == nullptr) {
      cout << "(vacia)" << endl;
      return;
    }
    NodoCola *aux = inicio;
    while (aux != nullptr) {
      cout << aux->dato;
      if (aux->siguiente != nullptr) {
        cout << " -> ";
      }
      aux = aux->siguiente;
    }
    cout << endl;
  }

  // Encola al final en O(1) actualizando 'inicio' y 'final'.
  void encolar(int valor) {
    // TODO: Implementar aquí
  }

  // Desencola del frente en O(1). Retorna -1 si esta vacia y actualiza final =
  // nullptr si queda vacia.
  int desencolar() {
    // TODO: Implementar aquí
    return 0;
  }

  // Retorna true si inicio == nullptr.
  bool estaVacia() {
    // TODO: Implementar aquí
    return false;
  }
};

int main() {
  cout << "=== EJERCICIO 2: PILA ARREGLO, BALANCEO Y COLAS ===" << endl << endl;

  // ------------------------------------------------------------------------
  // Pruebas Parte A: Balanceo de Expresiones ()[]{}
  // ------------------------------------------------------------------------
  cout << "--- PARTE A: Balanceo con PilaArreglo<char> ---" << endl;
  string casos[] = {"{[()]}", "{[(])}", "]()", "(([]", "a + (b * [c - {d}])"};
  bool esperados[] = {true, false, false, false, true};

  for (int i = 0; i < 5; i++) {
    cout << i + 1 << ") \"" << casos[i] << "\":" << endl;
    cout << "   [ESPERADO] " << (esperados[i] ? "true" : "false") << endl;
    cout << "   [OBTENIDO] " << (estaBalanceada(casos[i]) ? "true" : "false")
         << endl
         << endl;
  }

  // ------------------------------------------------------------------------
  // Pruebas Parte B: ColaCircular<int> (MAX_COLA = 4)
  // ------------------------------------------------------------------------
  cout << "--- PARTE B: ColaCircular<int> (MAX_COLA = 4) ---" << endl;
  ColaCircular<int> cc;

  cout << "1) Cola inicial vacia -> colavacia():" << endl;
  cout << "   [ESPERADO] true" << endl;
  cout << "   [OBTENIDO] " << (cc.colavacia() ? "true" : "false") << endl
       << endl;

  cc.encolar(15);
  cc.encolar(2);
  cc.encolar(3);
  cout << "2) Tras encolar 15, 2, 3 -> colallena():" << endl;
  cout << "   [ESPERADO] true" << endl;
  cout << "   [OBTENIDO] " << (cc.colallena() ? "true" : "false") << endl
       << endl;

  cc.desencolar();
  cc.desencolar();
  cc.desencolar();
  cout << "3) Tras desencolar 3 veces -> colavacia():" << endl;
  cout << "   [ESPERADO] true" << endl;
  cout << "   [OBTENIDO] " << (cc.colavacia() ? "true" : "false") << endl
       << endl;

  cc.encolar(44);
  cc.encolar(55);
  cout << "4) Tras encolar 44 y 55 (vuelta circular) -> tope() y ultimo():"
       << endl;
  cout << "   [ESPERADO] tope=44, ultimo=55" << endl;
  cout << "   [OBTENIDO] tope=" << cc.tope() << ", ultimo=" << cc.ultimo()
       << endl
       << endl;

  // ------------------------------------------------------------------------
  // Pruebas Parte C: ColaDinamica O(1)
  // ------------------------------------------------------------------------
  cout << "--- PARTE C: ColaDinamica O(1) ---" << endl;
  ColaDinamica cd;
  cd.encolar(10);
  cd.encolar(20);
  cd.encolar(30);
  int atendido = cd.desencolar();
  cd.encolar(40);

  cout << "1) Valor retornado al desencolar primero:" << endl;
  cout << "   [ESPERADO] 10" << endl;
  cout << "   [OBTENIDO] " << atendido << endl << endl;

  cout << "2) Estado final de la cola tras encolar 40:" << endl;
  cout << "   [ESPERADO] 20 -> 30 -> 40" << endl;
  cout << "   [OBTENIDO] ";
  cd.imprimir();

  return 0;
}
