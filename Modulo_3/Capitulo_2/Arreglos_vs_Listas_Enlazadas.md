# Arreglos vs. Listas Enlazadas

Una Estructura Lineal organiza sus elementos en una secuencia donde cada elemento (salvo los externos) tiene un unico predecesor y un unico sucesor. La diferencia fundamental entre un arreglo y una lista enlazada redica en como ocupan la memoria:

1. _Memoria y Tamaño_

   - Arreglo / Vector Contiguo:
     Celdas contiguad en memoria; los arreglos estaticos tienen tamaño fijo y redimensionarlos resulta costoso.

   - Lista Enlazada (Dinamica):
     Nodos dispersos en el Heap conectados mediante punteros; crece y decrece dinamicamente en tiempo de ejecucion.

2. _Acceso al Elemento i_

   - Arreglo / Vector Contiguo:
     Directo / Aleatorio O(1) mediante calculo de direccion por indice.

   - Lista Enlazada (Dinamica):
     Secuencial O(n); requiere recorrer los enlaces desde el inicio.

3. _Insercion / Borrado Local_

   - Arreglo / Vector Contiguo:
     O(n) en el inicio o medio (exige desplazar elementos).

   - Lista Enlazada(Dinamica):
     O(1) si ya se dispone del puntero al nodo anterior (solo reasigna enlaces).

4. _Sobrecarga de Memoria_

   - Arreglo / Vector Contiguo:
     Minica (solo almacena datos).

   - Lista Enlazada (Dinamica):
     Adicional; cada nodo guarda al menos un puntero al enlace `next`.
