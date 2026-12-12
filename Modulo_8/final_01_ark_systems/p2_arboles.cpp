#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 01 (ARK-Systems) - EJERCICIO 2 (25 pts)
// Contexto: Arbol historico de prioridades ABB.
//
// Reglas formales:
// - Implementar altura(Node* t), check(Node* t) y esBalanceado() sin agregar
//   const ni static a sus firmas.
// - Un ABB se considera balanceado si para TODO nodo del arbol se cumple:
//      |altura(izq) - altura(der)| <= 2
// - altura(nullptr) == 0. Un arbol vacio se considera balanceado (true).
// ============================================================================

struct Node {
  int v;
  Node *left;
  Node *right;
  Node(int x) : v(x), left(nullptr), right(nullptr) {}
};

class ABB {
public:
  ABB() : root(nullptr) {}

  ~ABB() { destruir(root); }

  void insertar(int x) { root = insertarRec(root, x); }

  bool esBalanceado();

private:
  Node *root;

  void destruir(Node *t) {
    if (t == nullptr)
      return;
    destruir(t->left);
    destruir(t->right);
    delete t;
  }

  Node *insertarRec(Node *t, int x) {
    if (t == nullptr)
      return new Node(x);
    if (x < t->v) {
      t->left = insertarRec(t->left, x);
    } else if (x > t->v) {
      t->right = insertarRec(t->right, x);
    }
    return t;
  }

  int altura(Node *t);
  bool check(Node *t);
};

int ABB::altura(Node *t) {
  // IMPLEMENTE AQUI
  if (t == nullptr) {
    return 0;
  }

  if (t->left == nullptr && t->right == nullptr) {
    return 1;
  }

  int izq = altura(t->left);
  int der = altura(t->right);
  return 1 + ((izq > der) ? izq : der);
}

bool ABB::check(Node *t) {
  // IMPLEMENTE AQUI
  if (t == nullptr) {
    return true;
  }

  // Caso para comprobar que los hijos tambien sean balanceados.
  if (abs(altura(t->left) - altura(t->right)) <= 2) {
    return check(t->left) && check(t->right);
  }

  return false;
}

bool ABB::esBalanceado() {
  // IMPLEMENTE AQUI
  return check(root);
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
void imprimirFila(const string &nombre, const string &esperado,
                  const string &obtenido, bool pass) {
  cout << left << setw(38) << nombre << " | " << setw(10) << esperado << " | "
       << setw(10) << obtenido << " | " << (pass ? "PASS" : "FAIL") << "\n";
}

bool ejecutarCaso(const string &nombre, const vector<int> &vals,
                  const string &esperado) {
  ABB abb;
  for (size_t i = 0; i < vals.size(); ++i) {
    abb.insertar(vals[i]);
  }
  string obtenido = abb.esBalanceado() ? "SI" : "NO";
  bool ok = (obtenido == esperado);
  imprimirFila(nombre, esperado, obtenido, ok);
  return ok;
}

int main() {
  cout << "===================================================================="
          "===========\n";
  cout << "  FINAL 01 (ARK-SYSTEMS) - P2: ABB BALANCEADO |hI - hD| <= 2 (25 "
          "PTS)\n";
  cout << "===================================================================="
          "===========\n";
  cout << left << setw(38) << "[PRUEBA]" << " | " << setw(10) << "[ESPERADO]"
       << " | " << setw(10) << "[OBTENIDO]" << " | "
       << "[PASS / FAIL]\n";
  cout << string(79, '-') << "\n";

  int pasadas = 0;
  const int total = 7;

  if (ejecutarCaso("1. Arbol vacio {}", {}, "SI"))
    ++pasadas;
  if (ejecutarCaso("2. Un solo nodo {42}", {42}, "SI"))
    ++pasadas;
  if (ejecutarCaso("3. Balanceado pequeno {25,12,38,30}", {25, 12, 38, 30},
                   "SI"))
    ++pasadas;
  if (ejecutarCaso("4. Cadena decreciente 5 nodos", {45, 36, 27, 18, 9}, "NO"))
    ++pasadas;
  if (ejecutarCaso("5. Balanceado 9 nodos",
                   {60, 35, 85, 20, 48, 72, 95, 78, 90}, "SI"))
    ++pasadas;
  if (ejecutarCaso("6. Cadena creciente 6 nodos", {11, 22, 33, 44, 55, 66},
                   "NO"))
    ++pasadas;
  if (ejecutarCaso("7. TRAMPA raiz 0-diff hijos rotos",
                   {100, 80, 60, 40, 20, 120, 140, 160, 180}, "NO"))
    ++pasadas;

  double puntaje = static_cast<double>(pasadas) * 25.0 / total;
  cout << string(79, '-') << "\n";
  cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
  cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 25.00\n";
  cout << "===================================================================="
          "===========\n";

  return 0;
}
