#include <iostream>
#include <utility>

using namespace std;

// Registro para verificar estabilidad en Merge Sort
struct Registro {
    int clave;      // Criterio de ordenamiento (puede repetirse)
    char etiqueta;  // Identificador original ('A', 'B', 'C'...) para verificar estabilidad
};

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

void imprimirRegistros(const Registro arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "(" << arr[i].clave << "," << arr[i].etiqueta << ")";
        if (i + 1 < n) {
            cout << " ";
        }
    }
    cout << endl;
}

void copiarArreglo(const int origen[], int destino[], int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = origen[i];
    }
}

bool sonIgualesEnteros(const int a[], const int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

bool sonIgualesRegistros(const Registro a[], const Registro b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i].clave != b[i].clave || a[i].etiqueta != b[i].etiqueta) {
            return false;
        }
    }
    return true;
}

// ============================================================================
// PARTE A — MERGE SORT (Enteros y Prueba de Estabilidad con Registros)
// ============================================================================

// Fusiona los subarreglos ordenados arr[izq .. med] y arr[med + 1 .. der].
// Debe reservar arreglos temporales L y R con new[] y liberarlos con delete[].
void mergeEnteros(int arr[], int izq, int med, int der) {
    // TODO: Implementar aquí
}

// Ordena recursivamente arr[izq .. der] utilizando mergeEnteros.
void mergeSortEnteros(int arr[], int izq, int der) {
    // TODO: Implementar aquí
}

// Fusiona los subarreglos ordenados de Registro arr[izq .. med] y arr[med + 1 .. der].
// Debe reservar arreglos temporales L y R con new[] y liberarlos con delete[].
// IMPORTANTE: La condicion L[i].clave <= R[j].clave (con <=) es lo que garantiza la estabilidad.
void mergeRegistros(Registro arr[], int izq, int med, int der) {
    // TODO: Implementar aquí
}

// Ordena recursivamente arr[izq .. der] utilizando mergeRegistros.
void mergeSortRegistros(Registro arr[], int izq, int der) {
    // TODO: Implementar aquí
}

// ============================================================================
// PARTE B — HEAP SORT (Max-Heap implicito en arreglo)
// ============================================================================

// Hundimiento (sift-down) sobre el nodo i en un Max-Heap de tamano n_heap.
// Indices de hijos: izq = 2 * i + 1 y der = 2 * i + 2.
void heapify(int A[], int n_heap, int i) {
    // TODO: Implementar aquí
}

// Fase 1 en O(n): construye el Max-Heap invocando heapify desde (n / 2) - 1 hasta 0.
void buildMaxHeap(int A[], int n) {
    // TODO: Implementar aquí
}

// Heap Sort completo:
// - Llama a buildMaxHeap(A, n).
// - Ejecuta la Fase 2: extrae A[0] hacia A[fin] (desde fin = n - 1 hasta 1)
//   y llama a heapify(A, fin, 0).
void heapSort(int A[], int n) {
    // TODO: Implementar aquí
}

int main() {
    cout << "==================================================================" << endl;
    cout << "PRUEBA 1: MERGE SORT ENTEROS (FUSION DIRECTA Y ORDENAMIENTO)" << endl;
    cout << "==================================================================" << endl << endl;

    // 1a) Fusion directa de clase
    {
        int arr[] = {244, 311, 478, 324, 415, 499, 505};
        const int esp[] = {244, 311, 324, 415, 478, 499, 505};
        const int n = 7;

        mergeEnteros(arr, 0, 2, 6);

        cout << "--- 1a) Fusion directa mergeEnteros(arr, 0, 2, 6) ---" << endl;
        cout << "[ESPERADO]: ";
        imprimirArreglo(esp, n);
        cout << "[OBTENIDO]: ";
        imprimirArreglo(arr, n);
        cout << "Estado    -> " << (sonIgualesEnteros(arr, esp, n) ? "[OK]" : "[FALLO]") << endl << endl;
    }

    // 1b) Ordenamiento completo con mergeSortEnteros
    {
        int arr[] = {38, 27, 43, 3, 9, 82, 10};
        const int esp[] = {3, 9, 10, 27, 38, 43, 82};
        const int n = 7;

        mergeSortEnteros(arr, 0, n - 1);

        cout << "--- 1b) Ordenamiento completo mergeSortEnteros(arr, 0, 6) ---" << endl;
        cout << "[ESPERADO]: ";
        imprimirArreglo(esp, n);
        cout << "[OBTENIDO]: ";
        imprimirArreglo(arr, n);
        cout << "Estado    -> " << (sonIgualesEnteros(arr, esp, n) ? "[OK]" : "[FALLO]") << endl << endl;
    }

    cout << "==================================================================" << endl;
    cout << "PRUEBA 2: MERGE SORT + ESTABILIDAD SOBRE REGISTROS" << endl;
    cout << "==================================================================" << endl << endl;

    {
        Registro regs[] = {{20, 'A'}, {10, 'B'}, {20, 'C'}, {10, 'D'}, {20, 'E'}};
        const Registro esp[] = {{10, 'B'}, {10, 'D'}, {20, 'A'}, {20, 'C'}, {20, 'E'}};
        const int n = 5;

        mergeSortRegistros(regs, 0, n - 1);

        bool clavesOrdenadas = true;
        for (int i = 1; i < n; i++) {
            if (regs[i - 1].clave > regs[i].clave) {
                clavesOrdenadas = false;
                break;
            }
        }
        bool estable = sonIgualesRegistros(regs, esp, n);

        cout << "[ESPERADO]: ";
        imprimirRegistros(esp, n);
        cout << "[OBTENIDO]: ";
        imprimirRegistros(regs, n);
        cout << "Claves ordenadas?       -> " << (clavesOrdenadas ? "SI" : "NO") << endl;
        cout << "Estabilidad preservada? -> " << (estable ? "SI" : "NO") << endl;
        cout << "Estado                  -> " << (estable ? "[OK]" : "[FALLO]") << endl << endl;
    }

    cout << "==================================================================" << endl;
    cout << "PRUEBA 3: HEAP SORT — TRAZA DE CLASE" << endl;
    cout << "==================================================================" << endl << endl;

    {
        const int original[] = {73, 6, 57, 88, 60, 42, 83, 72, 48, 85};
        const int espBuildHeap[] = {88, 85, 83, 72, 73, 42, 57, 6, 48, 60};
        const int espOrdenado[] = {6, 42, 48, 57, 60, 72, 73, 83, 85, 88};
        const int n = 10;

        int copiaHeap[10];
        copiarArreglo(original, copiaHeap, n);
        buildMaxHeap(copiaHeap, n);

        cout << "--- 3a) Fase 1: buildMaxHeap ---" << endl;
        cout << "[ESPERADO]: ";
        imprimirArreglo(espBuildHeap, n);
        cout << "[OBTENIDO]: ";
        imprimirArreglo(copiaHeap, n);
        cout << "Estado    -> " << (sonIgualesEnteros(copiaHeap, espBuildHeap, n) ? "[OK]" : "[FALLO]") << endl << endl;

        int arrHeap[10];
        copiarArreglo(original, arrHeap, n);
        heapSort(arrHeap, n);

        cout << "--- 3b) Heap Sort completo (Fase 1 + Fase 2) ---" << endl;
        cout << "[ESPERADO]: ";
        imprimirArreglo(espOrdenado, n);
        cout << "[OBTENIDO]: ";
        imprimirArreglo(arrHeap, n);
        cout << "Estado    -> " << (sonIgualesEnteros(arrHeap, espOrdenado, n) ? "[OK]" : "[FALLO]") << endl;
    }

    return 0;
}
