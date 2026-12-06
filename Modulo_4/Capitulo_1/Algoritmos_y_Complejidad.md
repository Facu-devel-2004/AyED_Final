# Analisis de Algoritmos y Complejidad Asintonica $(\mathcal{O}, \Omega, \Theta)$

## Limitaciones del Analisis Empirico y Operacion Basica

Medir tiempos de reloj ejecutando programas ya codificados no es un criterio cientifico suficiente para comparar dos algoritmos por 4 motivos:

- _Esfuerzo desperdiciado:_
  Exige implementar y depurar soluciones que luego se descartaran.

- _Calidad desigual del codigo:_
  Un algoritmo inferior mejor optimizado en su codificacion puede parecer mas veloz que uno teoricamente superior.

- _Sesgo en los datos de prueba:_
  La seleccion de entradas puede favorecer artificialmente a un metodo.

- _Riesgo de recursos:_
  Descubrir recien al final que ninguna implementacion cumple con las restrinciones obliga a rehacer el trabajo.

Para evaluar de forma independiente al hardware y al compilador, el analisis teorico mide la funcion de tiempo T(n) contando cuantas operaciones basicas ejecuta un algoritmo en funcion del tamaño de entrada n. Una operacion basica es aquella cuyo tiempo de ejecucion es constante y no depende del valor de sus operandos (asignaciones x = y, comparaciones a < b, aritmetica simple a + b); en cambio, sumar los elementos de un valor de n enteros no es una operacion basica porque su coste crece proporcionalmente a n.

## Analisis Asintonico y Notaciones Formales $(\mathcal{O}, \Omega, \Theta)$

El analisis asintonico estudia el ritmo de crecimiento de T(n) en el limite cuando n -> inf. Para n suficientemente grande, el termino de mayor grado domina por completo a la funcion, por lo que se descartan coeficientes constantes y terminos de menor orden (ej, 3n^2 + 50n + 100 crece en el orden de n^2).

### Notacion

- $(\mathcal{O}$: Big O (Cota superior), f(n) crece a lo sumo como g(n). Garantiza un techo maximo (peor caso). f(n) <= c.g(n), siendo c un entero mayor a 0.

- $(\Omega)$: Big Omega (Cota inferior), f(n) crece al menos como g(n). Establece un piso minimo (mejor caso). f(n) >= c.g(n), siendo c un entero mayor a 0.

- $(\Theta)$: Big Theta (Cota exacta/ajustada), f(n) crece exactamente al mism ritmo que g(n).

## Propiedades de O y Reglas de Conteo

Las propiedades algebraicas clave para reducir expresiones de complejidad son:

- c.O(f(n)) = O(f(n)), constantes multiplicativas se absorben.

- O(f(n)) + O(g(n)) = O(max(f(n), g(n))), regla del producto para bloques secuenciales.

- O(f(n)) . O(g(n)) = O(f(n).g(n)), regla del producto para bucles anidados.

- O(log a n) = O(log b n), para a,b > 1 la base del logaritmo es una constante y se omite.

- O(log(n!)) = O(n. log n)

### Patrones Clasicos de Sentencias y Bucles

- _Asignaciones y if / else_:
  Las sentencias simples cuestan O(1); una sentencia ciesta el maximo entre la rama if y a rama else.

- _Busqueda lineal con salida temprana:_
  Si el elemento esta en arr[0] hace una comparacion $(\Omega)$(1); si esta al final o no existe hace un n comparaciones O(n).

- _Bucle logaritmico (K * = 2 o n/=2):_
  Si el indice se duplica o divide por 2 en cada iteracion, trat t pasos se alcanza 2^t = n --> t = log 2 n --> O(log n).

- _Bucle triangular dependiente `(for (i = 0; i < n; i++) for (j = 0; j < i; j++))`:_
  O(n^2).

- _Multiplicacion de matrices N x N:_
  Tres ciclos anidados independientes de 0 a N - 1 realizan siempre N^3 pasos ---> O(N^3).

## Jerarquia de Tasas de Crecimiento y los 4 Errores Frecuentes

- O(1), constante (1, n = 50), al duplicar n no varia.

- O(log 2 n), logaritmica (5.64, n = 50), al duplicar n crece apenas +1 paso.

- O(n), lineal (50, n = 50), al duplicar n se multiplica x2.

- O(n . log 2 n), log-lineal (282, n = 50), al duplicar n crece un x2.35.

- O(n^2), cuadratica (2,500, n = 50), se cuadriplica x4.

- O(n^3), cubica (125,000, n = 50), se octuplica x8.

- O(2^n), exponencial (1.13 x 10^15, n = 50), intratable.

- O(n!), factorial (3.0 x 10^64, n = 50), intratable.

Los errores mas comunes en examenes:

1. Decir "es O(n) en el mejor caso" en lugar de usar la cota inferior.

2. Usar O cuando las cotas superior e inferior coinciden y corresponde precisar $(\Theta)$.

3. Dejar constantes dentro de la notacion (O(5n^2) en vez de O(n^2)).

4. Olvidar el dominio asintonico; para entradas miy pequeñas, un algoritmo O(n^2) simple con constante baja supera en velocidad a uno O(n . log n) con alto overhead.
