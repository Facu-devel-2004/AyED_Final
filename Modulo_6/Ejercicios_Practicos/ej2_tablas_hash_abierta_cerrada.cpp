#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <iomanip>

using namespace std;

// ============================================================================
// PARTE A: Funciones Hash para Strings
// ============================================================================

size_t hashSumaASCII(const string& clave, size_t M) {
    // TODO: Implementar aquí
    // Suma simple de codigos ASCII modulo M (los anagramas colisionan).
    return 0;
}

size_t hashPolinomial(const string& clave, size_t M) {
    // TODO: Implementar aquí
    // Hash polinomial con base prima p = 31 aplicando % M en cada iteracion.
    return 0;
}

// ============================================================================
// PARTE B: Tabla Hash con Dispersion Abierta (Separate Chaining)
// ============================================================================

class HashAbierta {
private:
    size_t M;
    size_t N;
    vector<list<string>> tabla;

public:
    HashAbierta(size_t tam = 11) : M(tam), N(0), tabla(tam) {}

    bool insertar(const string& clave) {
        // TODO: Implementar aquí
        // Usar hashPolinomial, evitar duplicados y agregar a tabla[idx] actualizando N.
        return false;
    }

    bool buscar(const string& clave) const {
        // TODO: Implementar aquí
        return false;
    }

    bool eliminar(const string& clave) {
        // TODO: Implementar aquí
        // Eliminar fisicamente el nodo de la lista y decrementar N.
        return false;
    }

    double factorDeCarga() const {
        // TODO: Implementar aquí
        // Retornar (double)N / M.
        return 0.0;
    }

    void imprimir() const {
        cout << "Tabla HashAbierta (N=" << N << ", M=" << M
             << ", lambda=" << fixed << setprecision(2) << factorDeCarga() << "):\n";
        for (size_t i = 0; i < M; i++) {
            cout << "  [" << setw(2) << i << "]: ";
            if (tabla[i].empty()) {
                cout << "(vacia)";
            } else {
                for (list<string>::const_iterator it = tabla[i].begin(); it != tabla[i].end(); ++it) {
                    if (it != tabla[i].begin()) cout << " -> ";
                    cout << *it;
                }
            }
            cout << "\n";
        }
    }
};

// ============================================================================
// PARTE C: Tabla Hash con Dispersion Cerrada (Open Addressing con 3 estados)
// ============================================================================

enum EstadoCelda { VACIO, OCUPADO, BORRADO };

struct Celda {
    int clave;
    EstadoCelda estado;
    Celda() : clave(0), estado(VACIO) {}
};

class HashCerrada {
private:
    size_t M;
    size_t N;
    vector<Celda> tabla;
    bool usarCuadratica;

    size_t sondeo(int clave, size_t i) const {
        // TODO: Implementar aquí
        // Calcular h = ((clave % (int)M) + (int)M) % (int)M
        // Si usarCuadratica == false -> Exploracion Lineal: (h + i) % M
        // Si usarCuadratica == true  -> Exploracion Cuadratica: (h + i * i) % M
        return 0;
    }

public:
    HashCerrada(size_t tam = 17, bool cuadratica = false)
        : M(tam), N(0), tabla(tam), usarCuadratica(cuadratica) {}

    bool insertar(int clave) {
        // TODO: Implementar aquí
        // Evitar duplicados; puede reutilizar la primera celda BORRADO hallada
        // si confirma que la clave no existe mas adelante; advertir si factorDeCarga() >= 0.5.
        return false;
    }

    bool buscar(int clave, int &intentos) const {
        // TODO: Implementar aquí
        // Contar cuantos intentos de sondeo realiza; atravesar celdas BORRADO
        // y solo detenerse al hallar la clave, una celda VACIO, o tras M intentos.
        return false;
    }

    bool eliminar(int clave) {
        // TODO: Implementar aquí
        // Marcar la celda encontrada como BORRADO (borrado logico / tumba) y decrementar N.
        return false;
    }

    double factorDeCarga() const {
        // TODO: Implementar aquí
        return 0.0;
    }

    bool estaVacia() const {
        // TODO: Implementar aquí
        return false;
    }

    void imprimir() const {
        cout << "Tabla HashCerrada (" << (usarCuadratica ? "Cuadratica" : "Lineal")
             << ", N=" << N << ", M=" << M
             << ", lambda=" << fixed << setprecision(2) << factorDeCarga() << "):\n";
        for (size_t i = 0; i < M; i++) {
            cout << "  [" << setw(2) << i << "]: ";
            if (tabla[i].estado == VACIO) {
                cout << "VACIO";
            } else if (tabla[i].estado == BORRADO) {
                cout << "BORRADO (tumba)";
            } else {
                cout << tabla[i].clave;
            }
            cout << "\n";
        }
    }
};

// ============================================================================
// MAIN: Casos de prueba automatizados
// ============================================================================

int main() {
    cout << boolalpha;

    cout << "=====================================================================\n";
    cout << " PRUEBA 1: Anagramas (hashSumaASCII vs hashPolinomial, M = 17)\n";
    cout << "=====================================================================\n";

    const size_t M1 = 17;
    vector<string> anagramas = {"amor", "mora", "roma"};

    cout << left << setw(10) << "Clave"
         << setw(22) << "hashSumaASCII"
         << setw(22) << "hashPolinomial" << "\n";
    cout << string(54, '-') << "\n";

    size_t hSuma0 = hashSumaASCII(anagramas[0], M1);
    size_t hSuma1 = hashSumaASCII(anagramas[1], M1);
    size_t hSuma2 = hashSumaASCII(anagramas[2], M1);

    size_t hPoli0 = hashPolinomial(anagramas[0], M1);
    size_t hPoli1 = hashPolinomial(anagramas[1], M1);
    size_t hPoli2 = hashPolinomial(anagramas[2], M1);

    cout << left << setw(10) << anagramas[0] << setw(22) << hSuma0 << setw(22) << hPoli0 << "\n";
    cout << left << setw(10) << anagramas[1] << setw(22) << hSuma1 << setw(22) << hPoli1 << "\n";
    cout << left << setw(10) << anagramas[2] << setw(22) << hSuma2 << setw(22) << hPoli2 << "\n";

    bool sumaColisiona = (hSuma0 == hSuma1 && hSuma1 == hSuma2);
    bool poliDispersa = (hPoli0 != hPoli1 && hPoli1 != hPoli2 && hPoli0 != hPoli2);

    cout << "\nhashSumaASCII colisiona los 3 anagramas -> [ESPERADO: true]  | [OBTENIDO: " << sumaColisiona << "]\n";
    cout << "hashPolinomial dispersa los 3 anagramas  -> [ESPERADO: true]  | [OBTENIDO: " << poliDispersa << "]\n";

    cout << "\n=====================================================================\n";
    cout << " PRUEBA 2: HashAbierta (Separate Chaining, M = 5, 7 palabras)\n";
    cout << "=====================================================================\n";

    HashAbierta ha(5);
    vector<string> palabras = {"Pedro", "Lolo", "Pepe", "Antonio", "Ana", "Luis", "Sofia"};
    for (size_t i = 0; i < palabras.size(); i++) {
        ha.insertar(palabras[i]);
    }
    ha.imprimir();

    cout << fixed << setprecision(1);
    cout << "\nfactorDeCarga()    -> [ESPERADO: 1.4]   | [OBTENIDO: " << ha.factorDeCarga() << "]\n";
    cout << "buscar(\"Antonio\")  -> [ESPERADO: true]  | [OBTENIDO: " << ha.buscar("Antonio") << "]\n";
    cout << "eliminar(\"Pepe\")   -> [ESPERADO: true]  | [OBTENIDO: " << ha.eliminar("Pepe") << "]\n";
    cout << "buscar(\"Pepe\")     -> [ESPERADO: false] | [OBTENIDO: " << ha.buscar("Pepe") << "]\n";
    cout << "factorDeCarga()    -> [ESPERADO: 1.2]   | [OBTENIDO: " << ha.factorDeCarga() << "]\n";

    cout << "\n=====================================================================\n";
    cout << " PRUEBA 3: HashCerrada (M = 17) - Test critico de Borrado Logico / Tumba\n";
    cout << "=====================================================================\n";

    HashCerrada hcLineal(17, false);
    cout << "estaVacia() inicial -> [ESPERADO: true]  | [OBTENIDO: " << hcLineal.estaVacia() << "]\n";

    cout << "\nInsertando 4, 21, 38 (todos colisionan en h(k) = 4)...\n";
    cout << "insertar(4)  -> [ESPERADO: true] | [OBTENIDO: " << hcLineal.insertar(4) << "]\n";
    cout << "insertar(21) -> [ESPERADO: true] | [OBTENIDO: " << hcLineal.insertar(21) << "]\n";
    cout << "insertar(38) -> [ESPERADO: true] | [OBTENIDO: " << hcLineal.insertar(38) << "]\n";

    cout << "\nEliminando clave intermedia 21 (debe quedar como BORRADO / tumba)...\n";
    cout << "eliminar(21) -> [ESPERADO: true] | [OBTENIDO: " << hcLineal.eliminar(21) << "]\n";
    hcLineal.imprimir();

    int intentos = 0;
    bool hallado38 = hcLineal.buscar(38, intentos);
    cout << "\nbuscar(38) atravesando tumba -> [ESPERADO: true]  | [OBTENIDO: " << hallado38
         << "] (intentos: " << intentos << ")\n";

    intentos = 0;
    bool hallado21 = hcLineal.buscar(21, intentos);
    cout << "buscar(21) ya borrado        -> [ESPERADO: false] | [OBTENIDO: " << hallado21
         << "] (intentos: " << intentos << ")\n";

    cout << "\nInsertando 55 (55 % 17 == 4, debe reutilizar la celda BORRADO)...\n";
    cout << "insertar(55) -> [ESPERADO: true] | [OBTENIDO: " << hcLineal.insertar(55) << "]\n";
    hcLineal.imprimir();

    intentos = 0;
    bool hallado55 = hcLineal.buscar(55, intentos);
    cout << "\nbuscar(55) -> [ESPERADO: true] | [OBTENIDO: " << hallado55
         << "] (intentos: " << intentos << ")\n";

    intentos = 0;
    hallado38 = hcLineal.buscar(38, intentos);
    cout << "buscar(38) sigue accesible -> [ESPERADO: true] | [OBTENIDO: " << hallado38
         << "] (intentos: " << intentos << ")\n";

    cout << "\n--- Subprueba: HashCerrada con Exploracion Cuadratica (M = 17) ---\n";
    HashCerrada hcCuad(17, true);
    int clavesCuad[6] = {14, 31, 62, 26, 39, 44};
    for (int i = 0; i < 6; i++) {
        hcCuad.insertar(clavesCuad[i]);
    }
    hcCuad.imprimir();

    intentos = 0;
    cout << "\nbuscar(31) en cuadratica -> [ESPERADO: true]  | [OBTENIDO: " << hcCuad.buscar(31, intentos)
         << "] (intentos: " << intentos << ")\n";
    intentos = 0;
    cout << "buscar(44) en cuadratica -> [ESPERADO: true]  | [OBTENIDO: " << hcCuad.buscar(44, intentos)
         << "] (intentos: " << intentos << ")\n";
    intentos = 0;
    cout << "buscar(99) en cuadratica -> [ESPERADO: false] | [OBTENIDO: " << hcCuad.buscar(99, intentos)
         << "] (intentos: " << intentos << ")\n";

    return 0;
}
