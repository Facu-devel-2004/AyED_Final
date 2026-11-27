#include <iostream>
#include <queue>

using namespace std;

// ============================================================================
// PARTE A: ColaDeTareasUrgentes (Modelo Parcial 1 FCEFyN)
// ============================================================================

struct Tarea {
    int codigo;
    int urgencia;
};

class ColaDeTareasUrgentes : public queue<Tarea> {
private:
    // Helper privado recursivo que recorre la cola original moviendo los elementos
    // a la cola temporal, cuenta las tareas con urgencia >= nivelUrgencia y luego
    // restaura la cola original preservando el orden exacto.
    int contarUrgentesHelper(queue<Tarea>& colaOriginal, queue<Tarea>& colaTemporal, int nivelUrgencia) {
      // TODO: Implementar aquí
      int tamO = colaOriginal.size();
      int tamT = colaTemporal.size();

      for(int i = 0; i < colaOriginal.size())
      return 0;
    }

public:
    void agregarTarea(int codigo, int urgencia) {
        this->push({codigo, urgencia});
    }

    // Debe contar cuántas tareas tienen urgencia >= nivelUrgencia usando contarUrgentesHelper
    // y una cola temporal auxiliar para que, al terminar, la cola original conserve
    // exactamente los mismos elementos y en el mismo orden.
    int contarUrgentesRecursivo(int nivelUrgencia) {
        // TODO: Implementar aquí
        return 0;
    }
};

// ============================================================================
// PARTE B: ListaRecursiva (Práctica de nodos enlazados con helpers recursivos)
// ============================================================================

struct Nodo {
    int dato;
    Nodo* siguiente;
    Nodo(int valor) : dato(valor), siguiente(nullptr) {}
};

class ListaRecursiva {
private:
    Nodo* cabeza;

    // Imprime los datos de inicio a fin en el camino de ida (separados por espacios).
    void mostrarRec(Nodo* actual) {
        // TODO: Implementar aquí
    }

    // Imprime los datos de fin a inicio en el camino de retorno (separados por espacios).
    void mostrarInversoRec(Nodo* actual) {
        // TODO: Implementar aquí
    }

    // Retorna la suma recursiva de todos los nodos a partir de actual.
    int sumarRec(Nodo* actual) {
        // TODO: Implementar aquí
        return 0;
    }

    // Retorna la cantidad de nodos a partir de actual.
    int contarRec(Nodo* actual) {
        // TODO: Implementar aquí
        return 0;
    }

    // Busca el primer nodo cuyo dato sea igual a valor y retorna su puntero (o nullptr si no está).
    Nodo* buscarRec(Nodo* actual, int valor) {
        // TODO: Implementar aquí
        return nullptr;
    }

    // Libera los nodos en el camino de retorno con delete actual;
    // para evitar fugas de memoria y accesos inválidos.
    void limpiarRec(Nodo* actual) {
        // TODO: Implementar aquí
    }

public:
    ListaRecursiva() : cabeza(nullptr) {}

    ~ListaRecursiva() {
        limpiarRec(cabeza);
        cabeza = nullptr;
    }

    void agregarAlInicio(int valor) {
        Nodo* nuevo = new Nodo(valor);
        nuevo->siguiente = cabeza;
        cabeza = nuevo;
    }

    void mostrar() {
        mostrarRec(cabeza);
        cout << endl;
    }

    void mostrarInverso() {
        mostrarInversoRec(cabeza);
        cout << endl;
    }

    int sumar() {
        return sumarRec(cabeza);
    }

    int contar() {
        return contarRec(cabeza);
    }

    bool buscar(int valor) {
        return buscarRec(cabeza, valor) != nullptr;
    }
};

int main() {
    cout << "=== EJERCICIO 3: PATRON DE EXAMEN CON HELPERS RECURSIVOS ===" << endl << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte A: ColaDeTareasUrgentes
    // ------------------------------------------------------------------------
    cout << "--- PARTE A: ColaDeTareasUrgentes ---" << endl;
    ColaDeTareasUrgentes cola;
    cola.agregarTarea(101, 2);
    cola.agregarTarea(102, 5);
    cola.agregarTarea(103, 4);
    cola.agregarTarea(104, 1);

    cout << "1) contarUrgentesRecursivo(3):" << endl;
    cout << "   [ESPERADO] 2" << endl;
    cout << "   [OBTENIDO] " << cola.contarUrgentesRecursivo(3) << endl << endl;

    cout << "2) contarUrgentesRecursivo(10):" << endl;
    cout << "   [ESPERADO] 0" << endl;
    cout << "   [OBTENIDO] " << cola.contarUrgentesRecursivo(10) << endl << endl;

    cout << "3) Integridad de la cola al desencolar:" << endl;
    cout << "   [ESPERADO] 101 102 103 104" << endl;
    cout << "   [OBTENIDO] ";
    while (!cola.empty()) {
        cout << cola.front().codigo << " ";
        cola.pop();
    }
    cout << endl << endl;

    // ------------------------------------------------------------------------
    // Pruebas Parte B: ListaRecursiva
    // ------------------------------------------------------------------------
    cout << "--- PARTE B: ListaRecursiva ---" << endl;
    ListaRecursiva lista;
    lista.agregarAlInicio(10);
    lista.agregarAlInicio(20);
    lista.agregarAlInicio(30);
    lista.agregarAlInicio(40); // Lista resultante: 40 -> 30 -> 20 -> 10

    cout << "1) mostrar():" << endl;
    cout << "   [ESPERADO] 40 30 20 10" << endl;
    cout << "   [OBTENIDO] ";
    lista.mostrar();
    cout << endl;

    cout << "2) mostrarInverso():" << endl;
    cout << "   [ESPERADO] 10 20 30 40" << endl;
    cout << "   [OBTENIDO] ";
    lista.mostrarInverso();
    cout << endl;

    cout << "3) sumar():" << endl;
    cout << "   [ESPERADO] 100" << endl;
    cout << "   [OBTENIDO] " << lista.sumar() << endl << endl;

    cout << "4) contar():" << endl;
    cout << "   [ESPERADO] 4" << endl;
    cout << "   [OBTENIDO] " << lista.contar() << endl << endl;

    cout << "5) buscar(20):" << endl;
    cout << "   [ESPERADO] true" << endl;
    cout << "   [OBTENIDO] " << (lista.buscar(20) ? "true" : "false") << endl << endl;

    cout << "6) buscar(99):" << endl;
    cout << "   [ESPERADO] false" << endl;
    cout << "   [OBTENIDO] " << (lista.buscar(99) ? "true" : "false") << endl;

    return 0;
}
