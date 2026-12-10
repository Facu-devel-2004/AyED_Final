#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <system_error>

using namespace std;

// ============================================================================
// PARTE A: Nodo<T> y Lista<T> con Nodo Centinela (Diseno de Catedra)
// ============================================================================

template <class T> class Nodo {
private:
  T dato;
  Nodo *next;

public:
  Nodo() { next = nullptr; }
  Nodo(T a) {
    dato = a;
    next = nullptr;
  }

  void set_dato(T a) { dato = a; }
  void set_next(Nodo *n) { next = n; }
  T get_dato() { return dato; }
  Nodo *get_next() { return next; }
  bool es_vacio() { return next == nullptr; }
};

template <class T> class Lista {
private:
  Nodo<T> *czo;

  // Helper recursivo para insercion ordenada.
  // Contemplar los 4 casos:
  // 1) Lista vacia (esvacia())
  // 2) d < czo->get_dato() y ant == nullptr (nueva cabeza)
  // 3) d < czo->get_dato() y ant != nullptr (en el medio, entre ant y czo)
  // 4) d >= czo->get_dato() (al final antes del centinela si
  // (czo->get_next())->get_next() == nullptr,
  //    o avanzar recursivamente con resto()->addO(d, czo))
  void addO(T d, Nodo<T> *ant) {
    // DONE: Implementar aquí
    if (esvacia()) {
      add(d);
      return;
    }

    if (d < czo->get_dato() && ant == nullptr) {
      add(d);
      return;
    }

    if (d < czo->get_dato() && ant != nullptr) {
      Nodo<T> *nuevo = new Nodo<T>(d);
      nuevo->set_next(czo);
      ant->set_next(nuevo);
      return;
    }

    if (d >= czo->get_dato() && !resto()->esvacia()) {
      return resto()->addO(d, czo);
    } else {
      Nodo<T> *nuevo = new Nodo<T>(d);
      nuevo->set_next(czo->get_next());
      czo->set_next(nuevo);
      return;
    }
  }

  // Helper recursivo para eliminar la primera aparicion de d.
  // Si d == cabeza(): si ant == nullptr llamar a borrar(); si no, puentear con
  // ant->set_next(czo->get_next()) y liberar czo. Si no coincide y !esvacia(),
  // avanzar con resto()->borrarD(d, czo).
  void borrarD(T d, Nodo<T> *ant) {
    // DONE: Implementar aquí
    if (esvacia()) {
      return;
    }

    if (d == cabeza() && ant == nullptr) {
      borrar();
      return;
    }

    if (d == cabeza() && ant != nullptr) {
      ant->set_next(czo->get_next());
      borrar();
      return;
    }

    if (d != cabeza()) {
      return resto()->borrarD(d, czo);
    }
  }

public:
  Lista() { czo = new Nodo<T>(); }
  Lista(Nodo<T> *n) { czo = n; }

  // Destructor: debe borrar todos los nodos con datos y luego liberar el
  // centinela czo.
  ~Lista() {
    // DONE: Implementar aquí
    while (!esvacia()) {
      borrar();
    };
    delete czo;
    czo = nullptr;
  }

  bool esvacia() { return czo->es_vacio(); }

  T cabeza() {
    if (esvacia()) {
      cout << "Error: lista vacia" << endl;
      return T();
    }
    return czo->get_dato();
  }

  Lista<T> *resto() { return new Lista<T>(czo->get_next()); }

  // Inserta al inicio delante de czo en O(1).
  void add(T d) {
    // DONE: Implementar aquí
    Nodo<T> *nuevo = new Nodo<T>(d);
    nuevo->set_next(czo);
    czo = nuevo;
  }

  // Retorna la cantidad de elementos validos de forma recursiva.
  int size() {
    // DONE: Implementar aquí
    if (!esvacia()) {
      return 1 + resto()->size();
    }
    return 0;
  }

  // Retorna de forma recursiva el ultimo dato valido antes del centinela.
  T last() {
    // DONE: Implementar aquí
    if (esvacia()) {
      return T();
    }

    if (!resto()->esvacia()) {
      return resto()->last();
    }

    return cabeza();
  }

  // Elimina el primer nodo en O(1).
  void borrar() {
    // DONE: Implementar aquí
    if (esvacia()) {
      return;
    }

    Nodo<T> *aux = czo;
    czo = czo->get_next();
    delete aux;
  }

  // Elimina el ultimo nodo valido de forma recursiva usando el truco del
  // centinela: cuando (czo->get_next())->get_next() == nullptr, elimina el
  // centinela y convierte a czo en el nuevo centinela.
  void borrar_last() {
    // DONE:Implementar aquí
    if (esvacia()) {
      return;
    }

    if (!resto()->esvacia()) {
      return resto()->borrar_last();
    }

    delete czo->get_next();
    czo->set_next(nullptr);
    return;
  }

  // Concatena los elementos de l1 al inicio de this de forma recursiva en el
  // camino de retorno para conservar el orden de l1.
  void concat(Lista<T> *l1) {
    // DONE: Implementar aquí
    if (l1->esvacia()) {
      return;
    }

    // Aprovechamos la vuelta recursiva de LIFO.
    this->concat(l1->resto());
    this->add(l1->cabeza());
  }

  // Busqueda recursiva de d en la lista.
  bool esta(T d) {
    // DONE: Implementar aquí
    if (esvacia()) {
      return false;
    }

    if (cabeza() == d) {
      return true;
    } else {
      return resto()->esta(d);
    }
  }

  // Inserta d manteniendo orden ascendente (invoca a addO(d, nullptr)).
  void addOrdenado(T d) {
    // DONE: Implementar aquí
    addO(d, nullptr);
  }

  // Elimina la primera ocurrencia de d (invoca a borrarD(d, nullptr)).
  void borrarDato(T d) {
    // DONE: Implementar aquí
    borrarD(d, nullptr);
  }

  string toPrint3() {
    ostringstream stm;
    Nodo<T> *aux = czo;
    while (aux->get_next() != nullptr) {
      stm << aux->get_dato();
      if (aux->get_next()->get_next() != nullptr) {
        stm << " ";
      }
      aux = aux->get_next();
    }
    return stm.str();
  }
};

// ============================================================================
// PARTE B: Lista Doblemente Enlazada (ListaDoble)
// ============================================================================

struct NodoDoble {
  int dato;
  NodoDoble *adelante;
  NodoDoble *atras;

  NodoDoble(int d) : dato(d), adelante(nullptr), atras(nullptr) {}
};

class ListaDoble {
private:
  NodoDoble *cabeza;

public:
  ListaDoble() : cabeza(nullptr) {}

  ~ListaDoble() {
    NodoDoble *actual = cabeza;
    while (actual != nullptr) {
      NodoDoble *sig = actual->adelante;
      delete actual;
      actual = sig;
    }
    cabeza = nullptr;
  }

  void insertarCabeza(int d) {
    NodoDoble *nuevo = new NodoDoble(d);
    nuevo->adelante = cabeza;
    if (cabeza != nullptr) {
      cabeza->atras = nuevo;
    }
    cabeza = nuevo;
  }

  NodoDoble *buscar(int d) {
    NodoDoble *aux = cabeza;
    while (aux != nullptr) {
      if (aux->dato == d) {
        return aux;
      }
      aux = aux->adelante;
    }
    return nullptr;
  }

  void imprimirAdelante() {
    if (cabeza == nullptr) {
      cout << "(vacia)" << endl;
      return;
    }
    NodoDoble *aux = cabeza;
    while (aux != nullptr) {
      cout << aux->dato;
      if (aux->adelante != nullptr) {
        cout << " ";
      }
      aux = aux->adelante;
    }
    cout << endl;
  }

  void imprimirAtras() {
    if (cabeza == nullptr) {
      cout << "(vacia)" << endl;
      return;
    }
    NodoDoble *aux = cabeza;
    while (aux->adelante != nullptr) {
      aux = aux->adelante;
    }
    while (aux != nullptr) {
      cout << aux->dato;
      if (aux->atras != nullptr) {
        cout << " ";
      }
      aux = aux->atras;
    }
    cout << endl;
  }

  // Inserta un nuevo nodo con valor 'entrada' inmediatamente despues de
  // 'anterior', ajustando correctamente hasta 4 punteros (adelante y atras).
  void insertaDespues(NodoDoble *anterior, int entrada) {
    // DONE: Implementar aquí
    if (anterior == nullptr) {
      return;
    }

    NodoDoble *nuevo = new NodoDoble(entrada);
    NodoDoble *siguiente = anterior->adelante;
    nuevo->adelante = siguiente;
    if (siguiente != nullptr) {
      siguiente->atras = nuevo;
    }

    anterior->adelante = nuevo;
    nuevo->atras = anterior;
  }

  // Elimina el primer nodo cuyo dato sea igual a 'entrada',
  // manejando los casos de cabeza, nodo intermedio y ultimo nodo.
  void eliminar(int entrada) {
    // DONE: Implementar aquí
    if (cabeza == nullptr) {
      return;
    }

    if (cabeza->dato == entrada) {
      NodoDoble *aux1 = cabeza;
      aux1 = aux1->adelante;
      delete cabeza;
      cabeza = aux1;
      if (cabeza != nullptr) {
        cabeza->atras = nullptr;
      }
      return;
    }

    if (cabeza->dato != entrada) {
      NodoDoble *aux2 = cabeza;

      do {
        aux2 = aux2->adelante;
        if (aux2 == nullptr) {
          return;
        }

        if (aux2->adelante == nullptr && aux2->dato == entrada) {
          NodoDoble *Anterior = aux2->atras;
          Anterior->adelante = nullptr;
          delete aux2;
          return;
        }
      } while (aux2->dato != entrada);

      NodoDoble *anterior = aux2->atras;
      NodoDoble *siguiente = aux2->adelante;

      anterior->adelante = siguiente;
      siguiente->atras = anterior;

      delete aux2;
    }
  }
};

int main() {
  cout << "=== EJERCICIO 1: LISTAS CON CENTINELA Y LISTA DOBLE ===" << endl
       << endl;

  // ------------------------------------------------------------------------
  // Pruebas Parte A: Lista<T> con Nodo Centinela
  // ------------------------------------------------------------------------
  cout << "--- PARTE A: Lista<int> con Nodo Centinela ---" << endl;
  Lista<int> lista;
  lista.addOrdenado(30);
  lista.addOrdenado(10);
  lista.addOrdenado(50);
  lista.addOrdenado(20);
  lista.addOrdenado(40);

  cout << "1) addOrdenado(30, 10, 50, 20, 40) -> toPrint3():" << endl;
  cout << "   [ESPERADO] 10 20 30 40 50" << endl;
  cout << "   [OBTENIDO] " << lista.toPrint3() << endl << endl;

  cout << "2) size():" << endl;
  cout << "   [ESPERADO] 5" << endl;
  cout << "   [OBTENIDO] " << lista.size() << endl << endl;

  cout << "3) last():" << endl;
  cout << "   [ESPERADO] 50" << endl;
  cout << "   [OBTENIDO] " << lista.last() << endl << endl;

  cout << "4) esta(30) y esta(99):" << endl;
  cout << "   [ESPERADO] esta(30)=true, esta(99)=false" << endl;
  cout << "   [OBTENIDO] esta(30)=" << (lista.esta(30) ? "true" : "false")
       << ", esta(99)=" << (lista.esta(99) ? "true" : "false") << endl
       << endl;

  lista.borrarDato(30);
  lista.borrar_last();
  cout << "5) Tras borrarDato(30) y borrar_last():" << endl;
  cout << "   [ESPERADO] 10 20 40" << endl;
  cout << "   [OBTENIDO] " << lista.toPrint3() << endl << endl;

  Lista<int> otra;
  otra.add(2);
  otra.add(1); // otra queda: 1 2
  lista.concat(&otra);
  cout << "6) Tras concat([1, 2]):" << endl;
  cout << "   [ESPERADO] 1 2 10 20 40" << endl;
  cout << "   [OBTENIDO] " << lista.toPrint3() << endl << endl;

  otra.borrar();
  cout << "7) Tras otra.borrar() en [1, 2]:" << endl;
  cout << "   [ESPERADO] 2" << endl;
  cout << "   [OBTENIDO] " << otra.toPrint3() << endl << endl;

  // ------------------------------------------------------------------------
  // Pruebas Parte B: ListaDoble
  // ------------------------------------------------------------------------
  cout << "--- PARTE B: ListaDoble ---" << endl;
  ListaDoble ld;
  ld.insertarCabeza(30);
  ld.insertarCabeza(20);
  ld.insertarCabeza(10); // Lista: 10 <-> 20 <-> 30

  NodoDoble *nodo20 = ld.buscar(20);
  ld.insertaDespues(nodo20, 25);

  cout << "1) imprimirAdelante() tras insertaDespues(20, 25):" << endl;
  cout << "   [ESPERADO] 10 20 25 30" << endl;
  cout << "   [OBTENIDO] ";
  ld.imprimirAdelante();
  cout << endl;

  cout << "2) imprimirAtras() tras insertaDespues(20, 25):" << endl;
  cout << "   [ESPERADO] 30 25 20 10" << endl;
  cout << "   [OBTENIDO] ";
  ld.imprimirAtras();
  cout << endl;

  ld.eliminar(10);
  ld.eliminar(25);
  ld.eliminar(30);

  cout << "3) imprimirAdelante() tras eliminar 10, 25 y 30:" << endl;
  cout << "   [ESPERADO] 20" << endl;
  cout << "   [OBTENIDO] ";
  ld.imprimirAdelante();
  cout << endl;

  cout << "4) imprimirAtras() tras eliminar 10, 25 y 30:" << endl;
  cout << "   [ESPERADO] 20" << endl;
  cout << "   [OBTENIDO] ";
  ld.imprimirAtras();

  return 0;
}
