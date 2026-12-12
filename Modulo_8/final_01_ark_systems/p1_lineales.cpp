#include <iomanip>
#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <string>

using namespace std;

// ============================================================================
// EXAMEN FINAL 01 (ARK-Systems) - EJERCICIO 1 (20 pts)
// Contexto: Modulo Robot - Procesamiento de flujo con queue, stack y lista.
//
// Reglas formales:
// - Trabajar sobre una copia local de colaEntrada sin modificar el original.
// - Apilar en pilaUrgentes todo valor x >= umbral.
// - Si pilaUrgentes queda vacia, retornar -1.
// - Construir explicitamente una lista enlazada simple con new Node(...)
//   desapilando pilaUrgentes.
// - Hallar y retornar el valor maximo de la lista liberando todos los nodos
//   con delete.
// - No modificar la firma del metodo procesarFlujo() ni agregar const/static.
// ============================================================================

struct Node {
    int v;
    Node* next;
    Node(int x) : v(x), next(nullptr) {}
};

class Robot {
public:
    Robot(queue<int> entrada, int u) : colaEntrada(entrada), umbral(u) {}

    int procesarFlujo();

    queue<int> getColaEntrada() const { return colaEntrada; }

private:
    queue<int> colaEntrada;
    stack<int> pilaUrgentes;
    int umbral;
};

int Robot::procesarFlujo() {
  // IMPLEMENTE AQUI
  queue<int> colaCopia = colaEntrada;

  while (!colaCopia.empty()){
    int valorQ = colaCopia.front();
    colaCopia.pop();
    if(valorQ >= umbral){
      pilaUrgentes.push(valorQ);
    }
  }

  if(pilaUrgentes.empty()){
    return -1;
  }

  //Armo el primer nodo.
  Node *actual = new Node(pilaUrgentes.top());
  pilaUrgentes.pop();

  Node *ultimo = actual;

  while (!pilaUrgentes.empty()){
    Node *nuevo = new Node(pilaUrgentes.top());
    pilaUrgentes.pop();

    ultimo->next = nuevo;
    ultimo = nuevo;
  }

  // Encontrar el maximo.
  int valMAX = actual->v;
  Node *aux = actual;
  while(aux != nullptr){
    if(aux->v > valMAX){
      valMAX = aux->v;
    }
    aux = aux->next;
  }
  

  // Destruyo los nodos.
  Node *aux2 = actual;
  while(aux2 != nullptr){
    Node *aux3 = aux2->next;
    delete aux2;
    aux2 = aux3;
  }

  return valMAX;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
string colaAString(queue<int> q) {
    ostringstream oss;
    oss << "[";
    while (!q.empty()) {
        oss << q.front();
        q.pop();
        if (!q.empty()) {
            oss << ",";
        }
    }
    oss << "]";
    return oss.str();
}

bool colasIguales(queue<int> a, queue<int> b) {
    if (a.size() != b.size()) {
        return false;
    }
    while (!a.empty()) {
        if (a.front() != b.front()) {
            return false;
        }
        a.pop();
        b.pop();
    }
    return true;
}

queue<int> crearCola(const int arr[], int n) {
    queue<int> q;
    for (int i = 0; i < n; ++i) {
        q.push(arr[i]);
    }
    return q;
}

void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(34) << nombre << " | "
         << setw(22) << esperado << " | "
         << setw(22) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

int main() {
    cout << "=========================================================================================\n";
    cout << "  FINAL 01 (ARK-SYSTEMS) - P1: PROCESAMIENTO DE FLUJO (20 PTS)\n";
    cout << "=========================================================================================\n";
    cout << left << setw(34) << "[PRUEBA]" << " | "
         << setw(22) << "[ESPERADO]" << " | "
         << setw(22) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(89, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    // 1. Mezcla normal
    {
        int datos[] = {14, 32, 7, 51, 25, 19};
        queue<int> orig = crearCola(datos, 6);
        Robot r(orig, 20);
        int res = r.procesarFlujo();
        bool intacta = colasIguales(orig, r.getColaEntrada());
        bool ok = (res == 51) && intacta;
        if (ok) ++pasadas;
        ostringstream obs;
        obs << res << " (" << (intacta ? "intacta" : "ALTERADA") << ")";
        imprimirFila("1. Mezcla normal (u=20)", "51 (intacta)", obs.str(), ok);
    }

    // 2. Todos menores al umbral
    {
        int datos[] = {4, 11, 9, 15};
        queue<int> orig = crearCola(datos, 4);
        Robot r(orig, 20);
        int res = r.procesarFlujo();
        bool intacta = colasIguales(orig, r.getColaEntrada());
        bool ok = (res == -1) && intacta;
        if (ok) ++pasadas;
        ostringstream obs;
        obs << res << " (" << (intacta ? "intacta" : "ALTERADA") << ")";
        imprimirFila("2. Todos menores (u=20)", "-1 (intacta)", obs.str(), ok);
    }

    // 3. Todos iguales al umbral
    {
        int datos[] = {18, 18, 18, 18};
        queue<int> orig = crearCola(datos, 4);
        Robot r(orig, 18);
        int res = r.procesarFlujo();
        bool intacta = colasIguales(orig, r.getColaEntrada());
        bool ok = (res == 18) && intacta;
        if (ok) ++pasadas;
        ostringstream obs;
        obs << res << " (" << (intacta ? "intacta" : "ALTERADA") << ")";
        imprimirFila("3. Todos iguales (u=18)", "18 (intacta)", obs.str(), ok);
    }

    // 4. Maximo al inicio
    {
        int datos[] = {95, 22, 40, 12, 33};
        queue<int> orig = crearCola(datos, 5);
        Robot r(orig, 20);
        int res = r.procesarFlujo();
        bool intacta = colasIguales(orig, r.getColaEntrada());
        bool ok = (res == 95) && intacta;
        if (ok) ++pasadas;
        ostringstream obs;
        obs << res << " (" << (intacta ? "intacta" : "ALTERADA") << ")";
        imprimirFila("4. Maximo al inicio (u=20)", "95 (intacta)", obs.str(), ok);
    }

    // 5. Maximo al final
    {
        int datos[] = {21, 5, 38, 14, 88};
        queue<int> orig = crearCola(datos, 5);
        Robot r(orig, 20);
        int res = r.procesarFlujo();
        bool intacta = colasIguales(orig, r.getColaEntrada());
        bool ok = (res == 88) && intacta;
        if (ok) ++pasadas;
        ostringstream obs;
        obs << res << " (" << (intacta ? "intacta" : "ALTERADA") << ")";
        imprimirFila("5. Maximo al final (u=20)", "88 (intacta)", obs.str(), ok);
    }

    // 6. Un solo elemento valido
    {
        int datos[] = {3, 7, 45, 10};
        queue<int> orig = crearCola(datos, 4);
        Robot r(orig, 45);
        int res = r.procesarFlujo();
        bool intacta = colasIguales(orig, r.getColaEntrada());
        bool ok = (res == 45) && intacta;
        if (ok) ++pasadas;
        ostringstream obs;
        obs << res << " (" << (intacta ? "intacta" : "ALTERADA") << ")";
        imprimirFila("6. Un solo valido (u=45)", "45 (intacta)", obs.str(), ok);
    }

    // 7. Cola vacia
    {
        queue<int> orig;
        Robot r(orig, 10);
        int res = r.procesarFlujo();
        bool intacta = colasIguales(orig, r.getColaEntrada());
        bool ok = (res == -1) && intacta;
        if (ok) ++pasadas;
        ostringstream obs;
        obs << res << " (" << (intacta ? "intacta" : "ALTERADA") << ")";
        imprimirFila("7. Cola vacia (u=10)", "-1 (intacta)", obs.str(), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 20.0 / total;
    cout << string(89, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 20.00\n";
    cout << "=========================================================================================\n";

    return 0;
}
