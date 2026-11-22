#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

// =============================================================================
// PARTE A: Herencia Pública (Punto3 -> Circulo4)
// =============================================================================

class Punto3 {
private:
    int x;
    int y;

public:
    Punto3(int valorX = 0, int valorY = 0) : x(valorX), y(valorY) {}

    void estableceX(int valorX) { x = valorX; }
    int obtieneX() const { return x; }

    void estableceY(int valorY) { y = valorY; }
    int obtieneY() const { return y; }

    void imprime() const {
        cout << '[' << obtieneX() << ", " << obtieneY() << ']';
    }

    // DONE: Implementar aquí
    // Desplazar las coordenadas del punto sumando dx a x y dy a y
    // (usar estableceX/obtieneX y estableceY/obtieneY).
    void desplazar(int dx, int dy) {
        int xs, ys;
        xs = obtieneX();
        ys = obtieneY();

        estableceX(xs + dx);
        estableceY(ys + dy);

        return;
    }
};

class Circulo4 : public Punto3 {
private:
    double radio;

public:
    // DONE: Implementar aquí
    // Invocar al constructor de la clase base : Punto3(x, y) y asignar el radio con estableceRadio(r).
    Circulo4(int x = 0, int y = 0, double r = 0.0) : Punto3(x, y) {
        estableceRadio(r); 
    }

    // DONE: Implementar aquí
    // Validar que r >= 0.0 (si es negativo, asignar 0.0).
    void estableceRadio(double r) {
        if (r < 0.0){
          radio= 0.0;
          return;
        }
      radio = r;
      return;
    }

    // DONE: Implementar aquí
    double obtieneRadio() const {
        return radio;
    }

    // DONE: Implementar aquí
    double obtieneDiametro() const {
        return 2.0 * radio;
    }

    // DONE: Implementar aquí
    double obtieneCircunferencia() const {
        return 2.0 * M_PI * radio;
    }

    // DONE: Implementar aquí
    double obtieneArea() const {
        return M_PI * (radio * radio);
    }

    // DONE: Implementar aquí
    // Redefinición: imprimir "Centro = ", invocar a Punto3::imprime() (obligatorio usar Punto3::
    // para evitar recursión infinita) e imprimir "; Radio = " seguido de obtieneRadio().
    void imprime() const {
      //Cuando dos funciones tienen el mismo nombre pero necesito la de la clase padre, uso ::.
      cout << "Centro = ";
      Punto3::imprime();
      cout << "; ";
      cout << "Radio = " << obtieneRadio();
    }

    // DONE: Implementar aquí
    // Incrementar el radio actual en el porcentaje indicado (ej: 20.0 suma un 20% al radio).
    void incrementarRadioPorcentaje(double porcentaje) {
        radio += radio * (porcentaje / 100.0);
        return;
    }

    // DONE: Implementar aquí
    // Retornar el perímetro de la semicircunferencia: arco (pi * r) + diámetro (2 * r).
    // Podés usar la constante M_PI (de <cmath>) o 3.14159265358979323846.
    double obtienePerimetroSemicircunferencia() const {
      return ((M_PI * obtieneRadio()) + (2 * obtieneRadio()));
    }
};

// =============================================================================
// PARTE B: Polimorfismo con Clases Abstractas (Sensor)
// =============================================================================

class Sensor {
public:
    virtual const string& leer() const = 0;
    virtual ~Sensor() = default;
};

// TODO: Implementar aquí
// Declarar e implementar las clases derivadas:
// - SensorTemperatura : public Sensor -> leer() retorna una referencia constante a "Temperatura"i
class SensorTemperatura : public Sensor {
  private:
    string temp;

  public: 
    SensorTemperatura() : temp("Temperatura") {}
    
    //override sobrescribe el metodo base.
    const string& leer() const override {
      return temp;
    }
};

class SensorPresion : public Sensor {
  private:
    string pres;

  public:
    SensorPresion() : pres("Presion") {}

    const string& leer() const override {
      return pres;
  }
};

// =============================================================================
// MAIN: Casos de prueba automatizados
// =============================================================================

int main() {
    cout << fixed << setprecision(4);

    cout << "=== PARTE A.1: Objeto Circulo4 en Stack ===" << endl;
    Circulo4 c1(10, 10, 5.0);
    cout << "[ESPERADO] Inicial: Centro = [10, 10]; Radio = 5.0000" << endl;
    cout << "[OBTENIDO] Inicial: ";
    c1.imprime();
    cout << endl;

    c1.desplazar(5, -3);
    c1.incrementarRadioPorcentaje(20.0);
    cout << "[ESPERADO] Tras desplazar(5, -3) y +20% radio: Centro = [15, 7]; Radio = 6.0000" << endl;
    cout << "[OBTENIDO] Tras desplazar(5, -3) y +20% radio: ";
    c1.imprime();
    cout << endl;

    cout << "[ESPERADO] Perimetro semicircunferencia (r=6): 30.8496" << endl;
    cout << "[OBTENIDO] Perimetro semicircunferencia (r=6): "
              << c1.obtienePerimetroSemicircunferencia() << endl << endl;

    cout << "=== PARTE A.2: Puntero a Circulo4 en Heap ===" << endl;
    Circulo4 *c2 = new Circulo4(37, 43, 2.5);
    cout << "[ESPERADO] Radio con c2->obtieneRadio():    2.5000" << endl;
    cout << "[OBTENIDO] Radio con c2->obtieneRadio():    " << c2->obtieneRadio() << endl;
    cout << "[ESPERADO] Radio con (*c2).obtieneRadio():  2.5000" << endl;
    cout << "[OBTENIDO] Radio con (*c2).obtieneRadio():  " << (*c2).obtieneRadio() << endl;
    cout << "[ESPERADO] Diametro=5.0000 | Circunf=15.7080 | Area=19.6350 | SemiPerim=12.8540" << endl;
    cout << "[OBTENIDO] Diametro=" << c2->obtieneDiametro()
              << " | Circunf=" << c2->obtieneCircunferencia()
              << " | Area=" << c2->obtieneArea()
              << " | SemiPerim=" << c2->obtienePerimetroSemicircunferencia() << endl;
    delete c2;
    c2 = nullptr;
    cout << endl;

    cout << "=== PARTE B: Polimorfismo con Sensor ===" << endl;
    cout << "(Descomenta el bloque siguiente cuando implementes SensorTemperatura y SensorPresion)" << endl;
    
    vector<Sensor*> sensores;
    sensores.push_back(new SensorTemperatura());
    sensores.push_back(new SensorPresion());

    cout << "[ESPERADO] Temperatura | Presion" << endl;
    cout << "[OBTENIDO] ";
    for (size_t i = 0; i < sensores.size(); ++i) {
        cout << sensores[i]->leer();
        if (i + 1 < sensores.size()) {
            cout << " | ";
        }
    }
    cout << endl;

    for (Sensor* s : sensores) {
        delete s;
    }
    sensores.clear();

    return 0;
}
