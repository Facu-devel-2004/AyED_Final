#include <iostream>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <bitset>
#include <vector>
#include <string>

using namespace std;

// ============================================================================
// PARTE A: TAD Conjunto con set<int> y unordered_set<int>
// (Escribir la logica explicita con iteradores/busqueda, sin algoritmos set_union)
// ============================================================================

set<int> unionSet(const set<int>& A, const set<int>& B) {
    // TODO: Implementar aquí
    return {};
}

set<int> interseccionSet(const set<int>& A, const set<int>& B) {
    // TODO: Implementar aquí
    return {};
}

set<int> diferenciaSet(const set<int>& A, const set<int>& B) {
    // TODO: Implementar aquí
    // Retorna A - B (elementos que estan en A pero no en B).
    return {};
}

bool esSubconjunto(const set<int>& A, const set<int>& B) {
    // TODO: Implementar aquí
    // Retorna true si A <= B (todo elemento de A pertenece a B).
    return false;
}

unordered_set<int> interseccionHash(const unordered_set<int>& A, const unordered_set<int>& B) {
    // TODO: Implementar aquí
    // Iterar sobre el conjunto de menor tamano (min(n, m)) y consultar en el otro en O(1).
    return {};
}

// ============================================================================
// PARTE B: Diccionario de Frecuencias (map vs unordered_map)
// ============================================================================

map<string, int> contarFrecuenciasOrdenado(const vector<string>& palabras) {
    // TODO: Implementar aquí
    // Retornar un diccionario ordenado alfabeticamente con la cantidad de apariciones.
    return {};
}

vector<string> palabrasComunes(const vector<string>& doc1, const vector<string>& doc2) {
    // TODO: Implementar aquí
    // Usando unordered_set<string>, retornar palabras presentes en ambos documentos sin duplicados
    // (inspirado en el Problema 10.9 de Joyanes).
    return {};
}

// ============================================================================
// PARTE C: Conjuntos de Bits (bitset<8> y Mascara Bitwise Manual)
// ============================================================================

// --- Version bitset<8> ---

bitset<8> crearBitset(const vector<int>& elems) {
    // TODO: Implementar aquí
    return {};
}

void operarBitsets(const bitset<8>& A, const bitset<8>& B,
                   bitset<8>& uni, bitset<8>& inter, bitset<8>& dif) {
    // TODO: Implementar aquí
    // Calcular union (uni), interseccion (inter) y diferencia A - B (dif).
}

// --- Version manual con unsigned int (unicamente operadores |, &, ~, <<) ---

void insertarBit(unsigned int &mascara, int k) {
    // TODO: Implementar aquí
}

void eliminarBit(unsigned int &mascara, int k) {
    // TODO: Implementar aquí
}

bool perteneceBit(unsigned int mascara, int k) {
    // TODO: Implementar aquí
    return false;
}

unsigned int unionBit(unsigned int A, unsigned int B) {
    // TODO: Implementar aquí
    return 0;
}

unsigned int interseccionBit(unsigned int A, unsigned int B) {
    // TODO: Implementar aquí
    return 0;
}

unsigned int diferenciaBit(unsigned int A, unsigned int B) {
    // TODO: Implementar aquí
    return 0;
}

// ============================================================================
// Funciones auxiliares de impresion para las pruebas
// ============================================================================

void imprimirSet(const set<int>& s) {
    cout << "{";
    for (set<int>::const_iterator it = s.begin(); it != s.end(); ++it) {
        if (it != s.begin()) cout << ", ";
        cout << *it;
    }
    cout << "}";
}

void imprimirUnorderedSet(const unordered_set<int>& s) {
    cout << "{";
    bool primero = true;
    for (unordered_set<int>::const_iterator it = s.begin(); it != s.end(); ++it) {
        if (!primero) cout << ", ";
        cout << *it;
        primero = false;
    }
    cout << "}";
}

void imprimirMapa(const map<string, int>& m) {
    cout << "{";
    for (map<string, int>::const_iterator it = m.begin(); it != m.end(); ++it) {
        if (it != m.begin()) cout << ", ";
        cout << it->first << ": " << it->second;
    }
    cout << "}";
}

void imprimirVectorStr(const vector<string>& v) {
    cout << "{";
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "}";
}

void imprimirMascaraElementos(unsigned int mascara) {
    cout << "{";
    bool primero = true;
    for (int k = 0; k < 8; k++) {
        if ((mascara & (1u << k)) != 0) {
            if (!primero) cout << ", ";
            cout << k;
            primero = false;
        }
    }
    cout << "}";
}

// ============================================================================
// MAIN: Casos de prueba automatizados
// ============================================================================

int main() {
    cout << boolalpha;

    cout << "=====================================================================\n";
    cout << " PRUEBA 1: Conjuntos con set<int> y unordered_set<int>\n";
    cout << "=====================================================================\n";

    set<int> A = {1, 3, 5, 7};
    set<int> B = {3, 5, 6, 8};
    set<int> sub1 = {3, 5};
    set<int> sub2 = {3, 6};

    cout << "A union B       -> [ESPERADO: {1, 3, 5, 6, 7, 8}] | [OBTENIDO: ";
    imprimirSet(unionSet(A, B));
    cout << "]\n";

    cout << "A inter B       -> [ESPERADO: {3, 5}]             | [OBTENIDO: ";
    imprimirSet(interseccionSet(A, B));
    cout << "]\n";

    cout << "A - B           -> [ESPERADO: {1, 7}]             | [OBTENIDO: ";
    imprimirSet(diferenciaSet(A, B));
    cout << "]\n";

    cout << "{3, 5} <= A     -> [ESPERADO: true]               | [OBTENIDO: "
         << esSubconjunto(sub1, A) << "]\n";

    cout << "{3, 6} <= A     -> [ESPERADO: false]              | [OBTENIDO: "
         << esSubconjunto(sub2, A) << "]\n";

    unordered_set<int> uA = {1, 3, 5, 7};
    unordered_set<int> uB = {3, 5, 6, 8};
    cout << "interseccionHash-> [ESPERADO: {3, 5} (en cualquier orden)] | [OBTENIDO: ";
    imprimirUnorderedSet(interseccionHash(uA, uB));
    cout << "]\n";

    cout << "\n=====================================================================\n";
    cout << " PRUEBA 2: Diccionarios de Frecuencias y Palabras Comunes\n";
    cout << "=====================================================================\n";

    vector<string> palabras = {"grafo", "arbol", "hash", "arbol", "grafo", "arbol"};
    map<string, int> frec = contarFrecuenciasOrdenado(palabras);
    cout << "Frecuencias ordenadas:\n";
    cout << "  [ESPERADO: {arbol: 3, grafo: 2, hash: 1}]\n";
    cout << "  [OBTENIDO: ";
    imprimirMapa(frec);
    cout << "]\n";

    vector<string> doc1 = {"hash", "arbol", "grafo", "hash", "cola"};
    vector<string> doc2 = {"pila", "grafo", "lista", "hash", "grafo"};
    vector<string> comunes = palabrasComunes(doc1, doc2);
    cout << "\nPalabras comunes (sin duplicados):\n";
    cout << "  [ESPERADO: {grafo, hash} (en cualquier orden)]\n";
    cout << "  [OBTENIDO: ";
    imprimirVectorStr(comunes);
    cout << "]\n";

    cout << "\n=====================================================================\n";
    cout << " PRUEBA 3: Traza exacta de Bitsets sobre U = {0..7}\n";
    cout << "=====================================================================\n";

    vector<int> vecA = {1, 3, 5};
    vector<int> vecB = {3, 6};

    cout << "\n--- Version bitset<8> ---\n";
    bitset<8> bsA = crearBitset(vecA);
    bitset<8> bsB = crearBitset(vecB);
    bitset<8> bsUni, bsInter, bsDif;
    operarBitsets(bsA, bsB, bsUni, bsInter, bsDif);

    cout << "bsA             -> [ESPERADO: 00101010 (count=3)] | [OBTENIDO: "
         << bsA << " (count=" << bsA.count() << ")]\n";
    cout << "bsB             -> [ESPERADO: 01001000 (count=2)] | [OBTENIDO: "
         << bsB << " (count=" << bsB.count() << ")]\n";
    cout << "Union           -> [ESPERADO: 01101010 (count=4)] | [OBTENIDO: "
         << bsUni << " (count=" << bsUni.count() << ")]\n";
    cout << "Interseccion    -> [ESPERADO: 00001000 (count=1)] | [OBTENIDO: "
         << bsInter << " (count=" << bsInter.count() << ")]\n";
    cout << "Diferencia A-B  -> [ESPERADO: 00100010 (count=2)] | [OBTENIDO: "
         << bsDif << " (count=" << bsDif.count() << ")]\n";

    cout << "\n--- Version manual con unsigned int (mascara de bits) ---\n";
    unsigned int maskA = 0;
    unsigned int maskB = 0;
    for (size_t i = 0; i < vecA.size(); i++) insertarBit(maskA, vecA[i]);
    for (size_t i = 0; i < vecB.size(); i++) insertarBit(maskB, vecB[i]);

    unsigned int mUni = unionBit(maskA, maskB);
    unsigned int mInter = interseccionBit(maskA, maskB);
    unsigned int mDif = diferenciaBit(maskA, maskB);

    cout << "maskA           -> [ESPERADO: {1, 3, 5} (valor 42)]    | [OBTENIDO: ";
    imprimirMascaraElementos(maskA);
    cout << " (valor " << maskA << ")]\n";

    cout << "maskB           -> [ESPERADO: {3, 6} (valor 72)]       | [OBTENIDO: ";
    imprimirMascaraElementos(maskB);
    cout << " (valor " << maskB << ")]\n";

    cout << "Union           -> [ESPERADO: {1, 3, 5, 6} (valor 106)]| [OBTENIDO: ";
    imprimirMascaraElementos(mUni);
    cout << " (valor " << mUni << ")]\n";

    cout << "Interseccion    -> [ESPERADO: {3} (valor 8)]           | [OBTENIDO: ";
    imprimirMascaraElementos(mInter);
    cout << " (valor " << mInter << ")]\n";

    cout << "Diferencia A-B  -> [ESPERADO: {1, 5} (valor 34)]       | [OBTENIDO: ";
    imprimirMascaraElementos(mDif);
    cout << " (valor " << mDif << ")]\n";

    cout << "perteneceBit(maskA, 3) antes de eliminar -> [ESPERADO: true]  | [OBTENIDO: "
         << perteneceBit(maskA, 3) << "]\n";

    eliminarBit(maskA, 3);
    cout << "perteneceBit(maskA, 3) luego de eliminar -> [ESPERADO: false] | [OBTENIDO: "
         << perteneceBit(maskA, 3) << "]\n";

    return 0;
}
