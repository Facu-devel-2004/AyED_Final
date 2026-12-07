#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>

using namespace std;

template <class T>
class Nodo {
public:
    T dato;
    Nodo* izq;
    Nodo* der;
    explicit Nodo(const T& x) : dato(x), izq(nullptr), der(nullptr) {}
};

template <class T>
class ABB {
private:
    Nodo<T>* raiz = nullptr;

    Nodo<T>* insertarRec(Nodo<T>* p, const T& x) {
        // TODO: Implementar aquí (no insertar duplicados)
        return nullptr;
    }

    bool containsRec(const Nodo<T>* p, const T& x) const {
        // TODO: Implementar aquí
        return false;
    }

    const Nodo<T>* minNode(const Nodo<T>* p) const {
        // TODO: Implementar aquí
        return nullptr;
    }

    const Nodo<T>* maxNode(const Nodo<T>* p) const {
        // TODO: Implementar aquí
        return nullptr;
    }

    int alturaRec(const Nodo<T>* p) const {
        // TODO: Implementar aquí (convencion por nodos: vacio = 0, hoja = 1)
        return 0;
    }

    int tamRec(const Nodo<T>* p) const {
        // TODO: Implementar aquí
        return 0;
    }

    void inordenRec(const Nodo<T>* p, vector<T>& out) const {
        // TODO: Implementar aquí
    }

    void preordenRec(const Nodo<T>* p, vector<T>& out) const {
        // TODO: Implementar aquí
    }

    void posordenRec(const Nodo<T>* p, vector<T>& out) const {
        // TODO: Implementar aquí
    }

    Nodo<T>* eraseRec(Nodo<T>* p, const T& x) {
        // TODO: Implementar aquí (3 casos: hoja, 1 hijo, y 2 hijos con sucesor inorden minNode(p->der))
        return nullptr;
    }

    void clearRec(Nodo<T>* p) {
        // TODO: Implementar aquí (liberacion en posorden)
    }

public:
    ABB() = default;
    ~ABB() { clear(); }

    bool isEmpty() const { return raiz == nullptr; }

    void insert(const T& x) {
        // TODO: Implementar aquí
    }

    bool contains(const T& x) const {
        // TODO: Implementar aquí
        return false;
    }

    const T& min() const {
        // TODO: Implementar aquí (lanzar runtime_error("ABB vacio") si esta vacio)
        static const T dummy{};
        return dummy;
    }

    const T& max() const {
        // TODO: Implementar aquí (lanzar runtime_error("ABB vacio") si esta vacio)
        static const T dummy{};
        return dummy;
    }

    int height() const {
        // TODO: Implementar aquí
        return 0;
    }

    int size() const {
        // TODO: Implementar aquí
        return 0;
    }

    vector<T> inorden() const {
        // TODO: Implementar aquí
        return {};
    }

    vector<T> preorden() const {
        // TODO: Implementar aquí
        return {};
    }

    vector<T> posorden() const {
        // TODO: Implementar aquí
        return {};
    }

    void erase(const T& x) {
        // TODO: Implementar aquí
    }

    void clear() {
        // TODO: Implementar aquí
    }
};

void imprimirVector(const vector<int>& v) {
    if (v.empty()) {
        cout << "(vacio)";
        return;
    }
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) cout << " ";
        cout << v[i];
    }
}

string strBool(bool b) {
    return b ? "true" : "false";
}

int main() {
    cout << "=== EJERCICIO 1: ABB COMPLETO (Figura 4.28) ===" << endl;

    ABB<int> arbol;
    vector<int> datos = {10, 5, 15, 3, 8, 13, 18, 10}; // incluye duplicado 10
    for (size_t i = 0; i < datos.size(); ++i) {
        arbol.insert(datos[i]);
    }

    cout << "\n--- Consultas iniciales ---" << endl;
    cout << "size()       -> [ESPERADO] 7  | [OBTENIDO] " << arbol.size() << endl;
    cout << "height()     -> [ESPERADO] 3  | [OBTENIDO] " << arbol.height() << endl;

    cout << "min()        -> [ESPERADO] 3  | [OBTENIDO] ";
    try {
        cout << arbol.min() << endl;
    } catch (const exception& e) {
        cout << "Excepcion: " << e.what() << endl;
    }

    cout << "max()        -> [ESPERADO] 18 | [OBTENIDO] ";
    try {
        cout << arbol.max() << endl;
    } catch (const exception& e) {
        cout << "Excepcion: " << e.what() << endl;
    }

    cout << "contains(8)  -> [ESPERADO] true  | [OBTENIDO] " << strBool(arbol.contains(8)) << endl;
    cout << "contains(99) -> [ESPERADO] false | [OBTENIDO] " << strBool(arbol.contains(99)) << endl;

    cout << "\n--- Recorridos iniciales ---" << endl;
    cout << "inorden()    -> [ESPERADO] 3 5 8 10 13 15 18 | [OBTENIDO] ";
    imprimirVector(arbol.inorden());
    cout << endl;

    cout << "preorden()   -> [ESPERADO] 10 5 3 8 15 13 18 | [OBTENIDO] ";
    imprimirVector(arbol.preorden());
    cout << endl;

    cout << "posorden()   -> [ESPERADO] 3 8 5 13 18 15 10 | [OBTENIDO] ";
    imprimirVector(arbol.posorden());
    cout << endl;

    cout << "\n--- Secuencia de borrado (13, 15, 5, 10) ---" << endl;
    arbol.erase(13); // Caso 1: hoja
    arbol.erase(15); // Caso 2: un hijo
    arbol.erase(5);  // Caso 3: dos hijos
    arbol.erase(10); // Caso 3: raiz con dos hijos

    cout << "inorden()    -> [ESPERADO] 3 8 18 | [OBTENIDO] ";
    imprimirVector(arbol.inorden());
    cout << endl;
    cout << "size()       -> [ESPERADO] 3      | [OBTENIDO] " << arbol.size() << endl;

    return 0;
}
