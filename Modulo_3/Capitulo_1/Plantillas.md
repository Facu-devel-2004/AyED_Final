# Programacion Generica y Plantillas (templates)

Las Plantillas de Clases (class templates) permiten definir estructuras de datos independientes del tipo del tipo de elemento que almacenan, evitando duplicar codigo para cada tipo (como ListaDeEnteros o ListaDeStrings).

- _Sintaxis Basica:_
  Se declara con `template <class T>` o `template <typename T>` antes de la clase y antes de cada metodo definido fuera de ella.

- _Instanciacion:_
  Al declarar `Lista<int> l1;` o `Pila<double> p1;`, el compilador genera automaticamente una version concreta de la clase reemplazando T por el tipo especificado.

- _Parametros no-tipo:_
  Una plantilla tambien puede recibir constantes enteras en tiempos de compilacion, como `template <class T, int tamaño> class cola`, lo que permite instanciar `Cola<double, 5>` o `Cola<float, 1000>` con distintos tamaños fijos.
