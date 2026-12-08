#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Todas las funciones de busqueda deben incrementar `comparaciones`
// en cada inspeccion de un elemento del arreglo y retornar el indice hallado
// o -1 si el objetivo no existe.

int busquedaLineal(const int arr[], int n, int objetivo, int &comparaciones) {
    // TODO: Implementar aquí
    // Recorrer secuencialmente arr[0..n-1], incrementando comparaciones al evaluar cada elemento.
    return -1;
}

int busquedaBinariaIter(const int arr[], int n, int objetivo, int &comparaciones) {
    // TODO: Implementar aquí
    // Calcular el punto medio con inicio + (fin - inicio) / 2 para evitar overflow.
    return -1;
}

int busquedaBinariaRec(const int arr[], int inicio, int fin, int objetivo, int &comparaciones) {
    // TODO: Implementar aquí
    // Caso base si inicio > fin -> retornar -1. Calcular medio evitando overflow.
    return -1;
}

int busquedaInterpolacion(const int arr[], int n, int objetivo, int &comparaciones) {
    // TODO: Implementar aquí
    // Verificar en el while: izq <= der && objetivo >= arr[izq] && objetivo <= arr[der]
    // Contemplar los casos borde izq == der y arr[der] == arr[izq] (para evitar division por cero).
    // Usar la formula de pendiente lineal:
    // pos = izq + ((double)(objetivo - arr[izq]) / (arr[der] - arr[izq])) * (der - izq);
    return -1;
}

int main() {
    cout << "=====================================================================\n";
    cout << " PRUEBA 1: Traza exacta de la catedra (arreglo uniforme de 9 elems)\n";
    cout << "=====================================================================\n";

    int A[9] = {10, 20, 30, 40, 50, 60, 70, 80, 90};
    int nA = 9;
    int comp = 0;
    int idx = -1;

    cout << "\n--- Busqueda de elemento presente (objetivo = 70) ---\n";

    comp = 0;
    idx = busquedaLineal(A, nA, 70, comp);
    cout << "Lineal           -> Indice [ESPERADO: 6] | [OBTENIDO: " << idx
         << "]  -- Comparaciones [ESPERADO: 7] | [OBTENIDO: " << comp << "]\n";

    comp = 0;
    idx = busquedaBinariaIter(A, nA, 70, comp);
    cout << "Binaria Iter     -> Indice [ESPERADO: 6] | [OBTENIDO: " << idx
         << "]  -- Comparaciones [ESPERADO: 2] | [OBTENIDO: " << comp << "]\n";

    comp = 0;
    idx = busquedaBinariaRec(A, 0, nA - 1, 70, comp);
    cout << "Binaria Rec      -> Indice [ESPERADO: 6] | [OBTENIDO: " << idx
         << "]  -- Comparaciones [ESPERADO: 2] | [OBTENIDO: " << comp << "]\n";

    comp = 0;
    idx = busquedaInterpolacion(A, nA, 70, comp);
    cout << "Interpolacion    -> Indice [ESPERADO: 6] | [OBTENIDO: " << idx
         << "]  -- Comparaciones [ESPERADO: 1] | [OBTENIDO: " << comp << "]\n";

    cout << "\n--- Busqueda de elemento ausente (objetivo = 75) ---\n";

    comp = 0;
    idx = busquedaLineal(A, nA, 75, comp);
    cout << "Lineal           -> Indice [ESPERADO: -1] | [OBTENIDO: " << idx
         << "] -- Comparaciones [OBTENIDO: " << comp << "]\n";

    comp = 0;
    idx = busquedaBinariaIter(A, nA, 75, comp);
    cout << "Binaria Iter     -> Indice [ESPERADO: -1] | [OBTENIDO: " << idx
         << "] -- Comparaciones [OBTENIDO: " << comp << "]\n";

    comp = 0;
    idx = busquedaBinariaRec(A, 0, nA - 1, 75, comp);
    cout << "Binaria Rec      -> Indice [ESPERADO: -1] | [OBTENIDO: " << idx
         << "] -- Comparaciones [OBTENIDO: " << comp << "]\n";

    comp = 0;
    idx = busquedaInterpolacion(A, nA, 75, comp);
    cout << "Interpolacion    -> Indice [ESPERADO: -1] | [OBTENIDO: " << idx
         << "] -- Comparaciones [OBTENIDO: " << comp << "]\n";

    cout << "\n=====================================================================\n";
    cout << " PRUEBA 2: Uniforme grande (n=1000) vs Exponencial asimetrica (n=16)\n";
    cout << "=====================================================================\n";

    const int N_UNIF = 1000;
    vector<int> uniforme(N_UNIF);
    for (int i = 0; i < N_UNIF; i++) {
        uniforme[i] = (i + 1) * 10;
    }
    int objUnif = 7340;
    int espUnif = 733;

    int compLinU = 0, compBinIterU = 0, compBinRecU = 0, compInterpU = 0;
    int idxLinU = busquedaLineal(uniforme.data(), N_UNIF, objUnif, compLinU);
    int idxBinIterU = busquedaBinariaIter(uniforme.data(), N_UNIF, objUnif, compBinIterU);
    int idxBinRecU = busquedaBinariaRec(uniforme.data(), 0, N_UNIF - 1, objUnif, compBinRecU);
    int idxInterpU = busquedaInterpolacion(uniforme.data(), N_UNIF, objUnif, compInterpU);

    int asimetrico[16] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 1000000};
    int nAsim = 16;
    int objAsim = 512;
    int espAsim = 9;

    int compLinA = 0, compBinIterA = 0, compBinRecA = 0, compInterpA = 0;
    int idxLinA = busquedaLineal(asimetrico, nAsim, objAsim, compLinA);
    int idxBinIterA = busquedaBinariaIter(asimetrico, nAsim, objAsim, compBinIterA);
    int idxBinRecA = busquedaBinariaRec(asimetrico, 0, nAsim - 1, objAsim, compBinRecA);
    int idxInterpA = busquedaInterpolacion(asimetrico, nAsim, objAsim, compInterpA);

    cout << "\nEscenario A: Uniforme (n=1000, objetivo=7340, [ESPERADO idx: " << espUnif << "])\n";
    cout << "Escenario B: Asimetrico (n=16, objetivo=512, [ESPERADO idx: " << espAsim << "])\n\n";

    cout << left << setw(18) << "Algoritmo"
         << right << setw(12) << "Unif [ESPER]"
         << setw(12) << "Unif [OBT]"
         << setw(12) << "Unif Comp"
         << setw(14) << "Asim [ESPER]"
         << setw(12) << "Asim [OBT]"
         << setw(12) << "Asim Comp" << "\n";
    cout << string(92, '-') << "\n";

    cout << left << setw(18) << "Lineal"
         << right << setw(12) << espUnif << setw(12) << idxLinU << setw(12) << compLinU
         << setw(14) << espAsim << setw(12) << idxLinA << setw(12) << compLinA << "\n";

    cout << left << setw(18) << "Binaria (Iter)"
         << right << setw(12) << espUnif << setw(12) << idxBinIterU << setw(12) << compBinIterU
         << setw(14) << espAsim << setw(12) << idxBinIterA << setw(12) << compBinIterA << "\n";

    cout << left << setw(18) << "Binaria (Rec)"
         << right << setw(12) << espUnif << setw(12) << idxBinRecU << setw(12) << compBinRecU
         << setw(14) << espAsim << setw(12) << idxBinRecA << setw(12) << compBinRecA << "\n";

    cout << left << setw(18) << "Interpolacion"
         << right << setw(12) << espUnif << setw(12) << idxInterpU << setw(12) << compInterpU
         << setw(14) << espAsim << setw(12) << idxInterpA << setw(12) << compInterpA << "\n";

    return 0;
}
