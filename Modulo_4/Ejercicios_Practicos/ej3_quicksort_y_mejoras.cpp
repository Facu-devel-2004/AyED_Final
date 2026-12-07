#include <iostream>
#include <iomanip>
#include <utility>

using namespace std;

// --- Funciones auxiliares ya implementadas ---

void imprimirArreglo(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i + 1 < n) {
            cout << " ";
        }
    }
    cout << endl;
}

bool estaOrdenado(const int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

void copiarArreglo(const int origen[], int destino[], int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = origen[i];
    }
}

bool sonIguales(const int a[], const int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

// ============================================================================
// VERSION CLASICA (CATEDRA)
// ============================================================================

// Particion clasica de catedra:
// - Toma pivote = A[ultimo], i = primero, j = ultimo - 1.
// - Intercambia mientras i < j segun el esquema de la catedra.
// - Al cruzarse, intercambia A[i] con A[ultimo] y retorna i.
int particionarClasico(int A[], int primero, int ultimo) {
    // TODO: Implementar aquí
    return 0;
}

// Quick Sort clasico:
// - Actualiza: if (profundidadActual > profundidadMax) profundidadMax = profundidadActual;
// - Particiona con particionarClasico y ordena recursivamente ambas particiones
//   incrementando profundidadActual + 1.
void quickSortClasico(int A[], int primero, int ultimo, int profundidadActual, int &profundidadMax) {
    // TODO: Implementar aquí
}

// ============================================================================
// VERSION OPTIMIZADA (MEJORAS 1 Y 2 DE CATEDRA)
// ============================================================================

// Ordena por insercion unicamente el subrango A[primero .. ultimo].
void insertionSortRango(int A[], int primero, int ultimo) {
    // TODO: Implementar aquí
}

// Mediana de tres:
// - Compara A[primero], A[(primero + ultimo) / 2] y A[ultimo].
// - Coloca la mediana elegida en A[ultimo] (como pivote) y retorna su valor o posicion.
int medianaDeTres(int A[], int primero, int ultimo) {
    // TODO: Implementar aquí
    return 0;
}

// Quick Sort optimizado (Mediana de Tres + Hibridacion con Insertion Sort):
// - Si (ultimo - primero + 1) < 20: llama a insertionSortRango(A, primero, ultimo)
//   y corta la recursion (registrando profundidadActual en profundidadMax si aplica).
// - En caso contrario: selecciona pivote con medianaDeTres, particiona y llama
//   recursivamente llevando registro de profundidadMax.
void quickSortOptimizado(int A[], int primero, int ultimo, int profundidadActual, int &profundidadMax) {
    // TODO: Implementar aquí
}

int main() {
    const int base10[] = {30, 45, 130, 70, 100, 150, 49, 140, 18, 110};
    const int n10 = 10;

    cout << "==================================================================" << endl;
    cout << "PRUEBA 1: TRAZA EXACTA DE PARTICION CLASICA DE CLASE" << endl;
    cout << "==================================================================" << endl << endl;

    {
        int arr1[10];
        copiarArreglo(base10, arr1, n10);
        const int espPart[] = {30, 45, 18, 70, 100, 49, 110, 140, 130, 150};

        int indicePivote = particionarClasico(arr1, 0, n10 - 1);
        bool okIdx = (indicePivote == 6);
        bool okArr = sonIguales(arr1, espPart, n10);

        cout << "Indice retornado:" << endl;
        cout << "[ESPERADO]: 6" << endl;
        cout << "[OBTENIDO]: " << indicePivote << endl << endl;

        cout << "Arreglo particionado:" << endl;
        cout << "[ESPERADO]: ";
        imprimirArreglo(espPart, n10);
        cout << "[OBTENIDO]: ";
        imprimirArreglo(arr1, n10);
        cout << "Estado    -> " << (okIdx && okArr ? "[OK]" : "[FALLO]") << endl << endl;
    }

    cout << "==================================================================" << endl;
    cout << "PRUEBA 2: ORDENAMIENTO COMPLETO" << endl;
    cout << "==================================================================" << endl << endl;

    {
        const int espOrd10[] = {18, 30, 45, 49, 70, 100, 110, 130, 140, 150};

        int arrClasico[10];
        copiarArreglo(base10, arrClasico, n10);
        int profMaxClasico = 0;
        quickSortClasico(arrClasico, 0, n10 - 1, 1, profMaxClasico);

        cout << "--- 2a) quickSortClasico (n = 10) ---" << endl;
        cout << "[ESPERADO]: ";
        imprimirArreglo(espOrd10, n10);
        cout << "[OBTENIDO]: ";
        imprimirArreglo(arrClasico, n10);
        cout << "Profundidad max: " << profMaxClasico << endl;
        cout << "Estado    -> " << (sonIguales(arrClasico, espOrd10, n10) ? "[OK]" : "[FALLO]") << endl << endl;

        // Prueba complementaria sobre 25 elementos invertidos para ejercitar medianaDeTres + corte < 20
        const int n25 = 25;
        int arrInv[n25];
        int espInv[n25];
        for (int i = 0; i < n25; i++) {
            arrInv[i] = n25 - i;
            espInv[i] = i + 1;
        }
        int profMaxOpt25 = 0;
        quickSortOptimizado(arrInv, 0, n25 - 1, 1, profMaxOpt25);

        cout << "--- 2b) quickSortOptimizado sobre arreglo invertido (n = 25) ---" << endl;
        cout << "[ESPERADO]: ";
        imprimirArreglo(espInv, n25);
        cout << "[OBTENIDO]: ";
        imprimirArreglo(arrInv, n25);
        cout << "Profundidad max: " << profMaxOpt25 << endl;
        cout << "Estado    -> " << (sonIguales(arrInv, espInv, n25) ? "[OK]" : "[FALLO]") << endl << endl;
    }

    cout << "==================================================================" << endl;
    cout << "PRUEBA 3: PEOR CASO (ARREGLO ORDENADO, n = 1000) — CALL STACK" << endl;
    cout << "==================================================================" << endl << endl;

    {
        const int N = 1000;
        int copiaClasico[N];
        int copiaOpt[N];

        for (int i = 0; i < N; i++) {
            copiaClasico[i] = i;
            copiaOpt[i] = i;
        }

        int profMaxClasico = 0;
        int profMaxOpt = 0;

        quickSortClasico(copiaClasico, 0, N - 1, 1, profMaxClasico);
        quickSortOptimizado(copiaOpt, 0, N - 1, 1, profMaxOpt);

        bool ordClasico = estaOrdenado(copiaClasico, N);
        bool ordOpt = estaOrdenado(copiaOpt, N);

        cout << left << setw(22) << "Algoritmo"
             << " | " << left << setw(9) << "Ordenado?"
             << " | " << left << setw(22) << "[ESPERADO] Profundidad"
             << " | " << right << setw(15) << "[OBTENIDO] Prof" << endl;
        cout << string(77, '-') << endl;

        cout << left << setw(22) << "quickSortClasico"
             << " | " << left << setw(9) << (ordClasico ? "SI" : "NO")
             << " | " << left << setw(22) << "~1000 (O(n) peor caso)"
             << " | " << right << setw(15) << profMaxClasico << endl;

        cout << left << setw(22) << "quickSortOptimizado"
             << " | " << left << setw(9) << (ordOpt ? "SI" : "NO")
             << " | " << left << setw(22) << "~6-10 (O(log n))"
             << " | " << right << setw(15) << profMaxOpt << endl;

        cout << endl;
        bool expOk = ordClasico && ordOpt && (profMaxClasico >= 900) && (profMaxOpt > 0 && profMaxOpt <= 20);
        cout << "Estado experimento -> " << (expOk ? "[OK]" : "[FALLO / PENDIENTE DE IMPLEMENTACION]") << endl;
    }

    return 0;
}
