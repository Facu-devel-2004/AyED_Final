# Cuestionario Tipo Examen — Estilo FCEFyN Virtual
## Algoritmos y Estructuras de Datos — Módulo 3: Estructuras de Datos Lineales (Listas Enlazadas, Pilas, Colas, Templates y STL)

> **Instrucciones:** Marcá la única opción correcta en cada pregunta colocando una `x` dentro de la casilla correspondiente y redactá una justificación técnica breve debajo de cada inciso. Podés verificar tu puntaje y la revisión detallada compilando y ejecutando `simulador_examen_m3.cpp`.

---

### Pregunta 1 (Modelo Final CONAE-Marte)
Los comandos `"Reiniciar antena"`, `"Verificar señal"` y `"Reestablecer frecuencia"` llegan en ese orden a una **cola** FIFO. ¿Cuál se ejecuta primero?

- [ ] **a)** `"Reestablecer frecuencia"`, ya que es el último comando en haber ingresado al sistema.
- [ ] **b)** `"Verificar señal"`, por ocupar la posición intermedia en la secuencia de recepción.
- [ ] **c)** `"Reiniciar antena"`, porque en una cola FIFO el primer elemento en ingresar es el primero en salir.
- [ ] **d)** Cualquiera de los tres de forma arbitraria, ya que la cola no preserva el orden de llegada.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 2 (Modelo Final CONAE-Marte)
En una lista simplemente enlazada que almacena paquetes de telemetría, si se desea insertar un nuevo nodo inmediatamente después del segundo nodo y ya se dispone del puntero `anterior` a ese segundo nodo, ¿qué acciones son necesarias y cuál es su complejidad?

- [ ] **a)** Enlazar el nuevo nodo al sucesor de `anterior` y luego actualizar el puntero siguiente de `anterior` hacia el nuevo nodo, en tiempo $O(1)$.
- [ ] **b)** Recorrer toda la lista desde la cabeza hasta el final para reindexar los punteros de cada paquete, en tiempo $O(n)$.
- [ ] **c)** Conocer previamente la cantidad total de nodos almacenados para reservar un bloque contiguo nuevo y copiar los elementos, en tiempo $O(n)$.
- [ ] **d)** Retroceder desde el último nodo hasta el segundo utilizando enlaces inversos y actualizar cuatro punteros, en tiempo $O(n)$.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 3 (Modelo Parcial)
En una lista simplemente enlazada que mantiene únicamente un puntero a la cabeza (`czo` o `head`), ¿cuál es la complejidad temporal de eliminar el **último** elemento almacenado?

- [ ] **a)** $O(1)$, porque se accede de forma directa al último nodo mediante la cabeza sin necesidad de recorrer la estructura.
- [ ] **b)** $O(n)$, porque se debe recorrer la lista desde la cabeza hasta alcanzar el penúltimo o último nodo antes de desconectarlo.
- [ ] **c)** $O(\log n)$, porque es posible aplicar búsqueda binaria sobre los punteros de enlace hasta encontrar `NULL`.
- [ ] **d)** $O(n^2)$, porque cada nodo debe compararse con todos los demás antes de liberar memoria.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 4 (Modelo Parcial — Conteo en Pila)
Una pila contiene inicialmente `20` elementos. Si se realizan `5` operaciones `pop` seguidas de `3` operaciones `push`, ¿cuántos elementos quedan en la pila?

- [ ] **a)** `18`
- [ ] **b)** `22`
- [ ] **c)** `12`
- [ ] **d)** `15`

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 5 (Modelo Parcial — Conteo en Cola IoT)
Un sistema IoT encola eventos en una cola FIFO a razón de `15` eventos por segundo y mantiene la cola sin vaciar durante `10` segundos. ¿Cuántos eventos se almacenan en total y qué principio rige su extracción?

- [ ] **a)** `25` eventos, extraídos bajo disciplina LIFO (*Last-In, First-Out*).
- [ ] **b)** `150` eventos, extraídos bajo disciplina LIFO (*Last-In, First-Out*).
- [ ] **c)** `15` eventos, extraídos por prioridad numérica ascendente.
- [ ] **d)** `150` eventos, extraídos bajo disciplina FIFO (*First-In, First-Out*).

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 6 (Aplicación natural de Pilas)
¿Cuál de los siguientes escenarios se modela de forma natural mediante una Pila (LIFO)?

- [ ] **a)** Una cola de impresión compartida donde los documentos se imprimen en el orden en que fueron enviados.
- [ ] **b)** El mecanismo de "Deshacer" (*Undo*) de un editor de texto, donde la última acción realizada es la primera en revertirse.
- [ ] **c)** La fila de atención de clientes en la caja de un supermercado.
- [ ] **d)** Un planificador de tareas que despacha trabajos estrictamente por orden de llegada.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 7 (Cola Circular)
En una cola circular implementada sobre un arreglo de tamaño `MAX = 8` con índices `pi` y `pf` sin contador auxiliar (sacrificando una celda), ¿cuál es la cantidad máxima de elementos que puede almacenar y qué expresión verifica si está llena?

- [ ] **a)** `8` elementos, verificando `pi == (pf + 1) % 8`.
- [ ] **b)** `6` elementos, verificando `pi == (pf + 2) % 8`.
- [ ] **c)** `7` elementos, verificando `pi == (pf + 2) % 8`.
- [ ] **d)** `7` elementos, verificando `pi == (pf + 1) % 8`.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 8 (Listas con Centinela de la Cátedra)
En el destructor `~Lista()` de la lista con nodo centinela de la cátedra, luego de ejecutar `while (!esvacia()) borrar();`, ¿por qué es obligatorio ejecutar además `delete czo;`?

- [ ] **a)** Porque `borrar()` solo marca los datos como nulos sin invocar nunca a `delete` sobre ningún nodo.
- [ ] **b)** Porque el puntero `czo` apunta al primer nodo con datos válidos que el ciclo `while` siempre omite.
- [ ] **c)** Porque en C++ la sentencia `delete` es necesaria para resetear variables primitivas almacenadas en el *stack*.
- [ ] **d)** Porque al finalizar el ciclo la lista queda vacía pero `czo` sigue apuntando al nodo centinela alojado en memoria dinámica, el cual debe liberarse para evitar una fuga de memoria (*memory leak*).

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 9 (STL — Adaptadores y `pop()`)
Respecto a los adaptadores `stack` y `queue` de la STL de C++, ¿cuál de las siguientes afirmaciones es **VERDADERA**?

- [ ] **a)** Soportan iteradores de acceso aleatorio (`begin()` y `end()`) y permiten recorrer todos sus elementos con un bucle `for`.
- [ ] **b)** No soportan iteradores y su método `pop()` tiene tipo de retorno `void`, por lo que debe consultarse el elemento con `top()` (en `stack`) o `front()` (en `queue`) antes de eliminarlo.
- [ ] **c)** Su método `pop()` retorna directamente el elemento eliminado por valor, permitiendo escribir `int x = pila.pop();`.
- [ ] **d)** Se implementan obligatoriamente sobre arreglos estáticos de tamaño fijo y no admiten cambiar su contenedor subyacente.

**Justificación breve:**
> [TODO: Tu respuesta y justificación]

---

### Pregunta 10 (STL — Contenedores de Secuencia)
¿Qué contenedor de secuencia de la STL ofrece simultáneamente iteradores de acceso aleatorio (operador `[]`) e inserción/eliminación eficiente en ambos extremos (`push_front`, `pop_front`, `push_back`, `pop_back`), siendo el contenedor subyacente predeterminado de `queue` y `stack`?

- [ ] **a)** `vector`
- [ ] **b)** `list`
- [ ] **c)** `deque`
- [ ] **d)** `forward_list`

**Justificación breve:**
> [TODO: Tu respuesta y justificación]
