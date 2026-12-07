#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <string>
#include <utility>

using namespace std;

// Estructura de metricas para instrumentar comparaciones y movimientos
struct Metricas {
    long long comparaciones = 0;
    long long movimientos = 0; // Cuenta swaps (Bubble/Selection) o desplazamientos/escrituras (Insertion/Shell)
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

// --- Metodos de ordenamiento a implementar ---

// Bubble Sort adaptativo con corte temprano:
// - Usar bandera bool huboIntercambio para detener si no hubo swaps en una pasada
//   (debe lograr O(n) comparaciones y 0 swaps cuando el arreglo ya esta ordenado).
// - Incrementar m.comparaciones en cada comparacion entre elementos del arreglo
//   y m.movimientos en cada swap.
void bubbleSort(int arr[], int n, Metricas &m) {
    // TODO: Implementar aquí
}

// Selection Sort:
// - En cada pasada (indice fill), buscar pos_min del minimo en [fill .. n - 1].
// - Hacer a lo sumo un unico swap al final de la pasada si pos_min != fill.
// - Debe evidenciar siempre n*(n-1)/2 comparaciones y a lo sumo n - 1 intercambios.
void selectionSort(int arr[], int n, Metricas &m) {
    // TODO: Implementar aquí
}

// Insertion Sort:
// - Desplazar elementos mayores hacia la derecha usando:
//   while (j > 0 && next_val < arr[j - 1])
// - Contabilizar comparaciones (incluyendo la comparacion que corta el while
//   cuando j > 0) y desplazamientos/escrituras en m.movimientos.
void insertionSort(int arr[], int n, Metricas &m) {
    // TODO: Implementar aquí
}

// Shell Sort con la secuencia de la catedra:
// - Comenzar con gap = n / 2.
// - Actualizar en cada iteracion con:
//   if (gap == 2) gap = 1; else gap = int(gap / 2.2);
// - Contabilizar comparaciones y desplazamientos/escrituras en m.
void shellSort(int arr[], int n, Metricas &m) {
    // TODO: Implementar aquí
}

// --- Auxiliares de verificacion para main() ---

void verificarTraza(const string &nombre, const int obtenido[], const int esperado[], int n, const Metricas &m) {
    bool ok = sonIguales(obtenido, esperado, n);
    cout << "=== " << nombre << " ===" << endl;
    cout << "[ESPERADO]: ";
    imprimirArreglo(esperado, n);
    cout << "[OBTENIDO]: ";
    imprimirArreglo(obtenido, n);
    cout << "Metricas  -> Comparaciones: " << m.comparaciones
         << " | Movimientos: " << m.movimientos << endl;
    cout << "Estado    -> " << (ok ? "[OK]" : "[FALLO]") << endl << endl;
}

void ejecutarFilaTabla(const string &algoritmo, const string &caso, const int base[], int n, int tipoAlg) {
    int copia[50];
    copiarArreglo(base, copia, n);
    Metricas m;

    if (tipoAlg == 0) {
        bubbleSort(copia, n, m);
    } else if (tipoAlg == 1) {
        selectionSort(copia, n, m);
    } else if (tipoAlg == 2) {
        insertionSort(copia, n, m);
    } else {
        shellSort(copia, n, m);
    }

    bool ord = estaOrdenado(copia, n);
    cout << left << setw(15) << algoritmo
         << " | " << left << setw(15) << caso
         << " | " << left << setw(9) << (ord ? "SI" : "NO")
         << " | " << right << setw(13) << m.comparaciones
         << " | " << right << setw(11) << m.movimientos << endl;
}

int main() {
    cout << "==================================================================" << endl;
    cout << "PRUEBA 1: TRAZAS EXACTAS DE CLASE" << endl;
    cout << "==================================================================" << endl << endl;

    // 1a) Bubble Sort
    {
        int arr[] = {60, 42, 75, 83, 27};
        const int esp[] = {27, 42, 60, 75, 83};
        const int n = 5;
        Metricas m;
        bubbleSort(arr, n, m);
        verificarTraza("Bubble Sort", arr, esp, n, m);
    }

    // 1b) Selection Sort (verificar ademas movimientos <= 7 y comparaciones == 28)
    {
        int arr[] = {42, 20, 17, 13, 28, 14, 23, 15};
        const int esp[] = {13, 14, 15, 17, 20, 23, 28, 42};
        const int n = 8;
        Metricas m;
        selectionSort(arr, n, m);
        verificarTraza("Selection Sort", arr, esp, n, m);
        bool metricasOk = (m.comparaciones == 28 && m.movimientos <= 7);
        cout << "Verificacion cotas Selection Sort:" << endl;
        cout << "[ESPERADO]: comparaciones == 28 (n*(n-1)/2) y movimientos <= 7 (n - 1)" << endl;
        cout << "[OBTENIDO]: comparaciones == " << m.comparaciones
             << " y movimientos == " << m.movimientos
             << " -> " << (metricasOk ? "[OK]" : "[FALLO]") << endl << endl;
    }

    // 1c) Insertion Sort
    {
        int arr[] = {30, 25, 15, 20, 28};
        const int esp[] = {15, 20, 25, 28, 30};
        const int n = 5;
        Metricas m;
        insertionSort(arr, n, m);
        verificarTraza("Insertion Sort", arr, esp, n, m);
    }

    // 1d) Shell Sort (16 elementos de clase)
    {
        int arr[] = {59, 20, 17, 13, 28, 14, 23, 83, 36, 98, 11, 70, 65, 41, 42, 15};
        const int esp[] = {11, 13, 14, 15, 17, 20, 23, 28, 36, 41, 42, 59, 65, 70, 83, 98};
        const int n = 16;
        Metricas m;
        shellSort(arr, n, m);
        verificarTraza("Shell Sort", arr, esp, n, m);
    }

    cout << "==================================================================" << endl;
    cout << "PRUEBA 2: TABLA COMPARATIVA DE METRICAS (n = 50)" << endl;
    cout << "==================================================================" << endl << endl;

    const int N = 50;
    int ordenado[N];
    int inverso[N];
    int aleatorio[N];

    for (int i = 0; i < N; i++) {
        ordenado[i] = i;
        inverso[i] = (N - 1) - i;
    }

    srand(42);
    for (int i = 0; i < N; i++) {
        aleatorio[i] = rand() % 1000;
    }

    cout << left << setw(15) << "Algoritmo"
         << " | " << left << setw(15) << "Caso"
         << " | " << left << setw(9) << "Ordenado?"
         << " | " << right << setw(13) << "Comparaciones"
         << " | " << right << setw(11) << "Movimientos" << endl;
    cout << string(75, '-') << endl;

    const string nombresAlg[4] = {"Bubble Sort", "Selection Sort", "Insertion Sort", "Shell Sort"};
    for (int tipo = 0; tipo < 4; tipo++) {
        ejecutarFilaTabla(nombresAlg[tipo], "Ya ordenado", ordenado, N, tipo);
        ejecutarFilaTabla(nombresAlg[tipo], "Inverso", inverso, N, tipo);
        ejecutarFilaTabla(nombresAlg[tipo], "Aleatorio", aleatorio, N, tipo);
        if (tipo < 3) {
            cout << string(75, '-') << endl;
        }
    }

    cout << endl;
    cout << "[ESPERADO] Resumen de comportamiento teorico para n = 50:" << endl;
    cout << " - Todos los algoritmos deben reportar Ordenado? = SI." << endl;
    cout << " - Ya ordenado : Bubble e Insertion -> 49 comp, 0 mov (adaptativos);" << endl;
    cout << "                 Selection -> 1225 comp (n*(n-1)/2), 0 mov." << endl;
    cout << " - Inverso     : Bubble ~ 1225 comp y 1225 swaps; Selection = 1225 comp y <= 49 swaps;" << endl;
    cout << "                 Insertion ~ 1225 comp y desplazamientos; Shell mucho menor que cuadraticos." << endl;
    cout << " - Aleatorio   : Shell Sort debe evidenciar claramente menos comparaciones y movimientos" << endl;
    cout << "                 que Bubble, Selection e Insertion." << endl;

    return 0;
}
