# Pilas (Stacks -- Disciplina LIFO)

El TAD Pila sigue la politica LIFO (Last-In, First-Out): el ultimo elemento en entrar es el primero en salir. Todas las operaciones ocurren exclusivamente en un extremo llamado tope (cima).

## Comparativa: Pila Estatica (Arreglo) vs. Pila Dinamica (Herencia de Lista<T>)

```cpp
// Opcion A: Pila sobre Arreglo Estatico
template <class T> class Pila{
private:
  T d[MAX];
  int p;      //Indice del tope (-1 indica pila vacia)

public:
  Pila () { p = -1; }
  void apilar(T x) { d[++p] = x; }      //Pre-incrementa p y escribe x.
  T tope() { return d[p]; }
  void desapilar() { p--; }     //Borrado logico O(1)
  bool pilavacia() { return p = -1; }
};


// Opcion B: Pila sobre Lista Enlazada por Herencia
template <class T> class Pila : public Lista<T> {
public:
  void apilar(T d) { this->add(d); }      // Inserta en la cabeza O(1).
  T tope() { return this->cabeza(); }     // Consulta la cabeza O(1).
  void desapilar() { this->borrar(); }    // Borra la cabeza O(1).
  bool pilavacia() { return this->esvacia(); }
}

```

- En ambas implementaciones apilar, desapilar, tope y pilavacia tienen complejidad O(1). La diferencia es de memoria: el arreglo tiene la capacidad fija MAX, mientras que la lista crece dinamicamente hasta el limite de la RAM.

## Balanceo de Expresiones {[()]}

Para verificar si una expresion tiene sus delimitadores equilibrados y correctamente anidados se recorre la cadena caracter por caracter usando una `Pila<char>`:

1. Simbolo de Apertura ('{', '[', '('); se apila.

2. Simbolo de Cierre ('}', ']', ')');
   - Error Tipo 1 (Pila vacia al cerrar), si pilavacia() es true, hay un cierre sobrante sin apertura previa.

   - Error Tipo 2 (Desajuste de pareja), si tope() no corresponde a la apertura del cierre actual cuando el tope es '{' en "{[}]", hay un cruce invalido.

   - Coincidencia, si coincide se ejecuta desapilar().

3. Control Final (`!error && pilavacia()`);
   - Error Tipo 3 (Pila no vacia al terminar), si al concluir la cadena aun quedan elementos en la pila, faltaron simbolos de cierre.
