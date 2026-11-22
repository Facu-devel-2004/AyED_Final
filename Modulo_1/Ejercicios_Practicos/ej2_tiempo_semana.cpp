#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Tiempo {
private:
    int hora;
    int minuto;
    int segundo;

public:
    Tiempo(int hr = 0, int min = 0, int seg = 0);

    void estableceHora(int h, int m, int s);
    void estableceHora1(int h);
    void estableceMinuto(int m);
    void estableceSegundo(int s);

    // Setter sin límite de 24 hs para acumulados semanales
    void set_hora(int h);

    // Getters provistos por la cátedra
    int obtieneHora1() const { return hora; }
    int obtieneMinuto() const { return minuto; }
    int obtieneSegundo() const { return segundo; }

    // Métodos de incremento con acarreo en cascada
    void incrementaSegundos(const int cuenta);
    void incrementaMinutos(const int cuenta);
    void incrementaHoras(const int cuenta);

    // Métodos de visualización provistos por la cátedra
    void imprimeUniversal() const {
        cout << setfill('0') << setw(2) << hora << ":"
                  << setw(2) << minuto << ":"
                  << setw(2) << segundo;
    }

    void imprimeEstandar() const {
        cout << ((hora == 0 || hora == 12) ? 12 : hora % 12) << ":"
                  << setfill('0') << setw(2) << minuto << ":"
                  << setw(2) << segundo
                  << (hora < 12 ? " AM" : " PM");
    }
};

// DONE: Implementar aquí
// Invocar a estableceHora(hr, min, seg)
Tiempo::Tiempo(int hr, int min, int seg) {
    estableceHora(hr, min, seg);
}

// DONE: Implementar aquí
// Invocar a estableceHora1(h), estableceMinuto(m) y estableceSegundo(s)
void Tiempo::estableceHora(int h, int m, int s) {
    estableceHora1(h);
    estableceMinuto(m);
    estableceSegundo(s);
}

// DONE: Implementar aquí
// Validación ternaria: rango válido 0..23 (si es inválido, asignar 0)
void Tiempo::estableceHora1(int h) {
    if(h < 0 || h > 23) {
      hora = 0;
      return;
    }
  hora = h;
  return;
}

// DONE: Implementar aquí
// Validación ternaria: rango válido 0..59 (si es inválido, asignar 0)
void Tiempo::estableceMinuto(int m) {
    if (m < 0 || m > 59){
      minuto = 0;
      return;
    }
  minuto = m;
  return;
}

// DONE: Implementar aquí
// Validación ternaria: rango válido 0..59 (si es inválido, asignar 0)
void Tiempo::estableceSegundo(int s) {
    if (s < 0 || s > 59){
      segundo = 0;
      return;
    }
  segundo = s;
  return;
}

// DONE: Implementar aquí
// Asignar 'hora' sin límite de 24 hs (validar que h >= 0; si es negativo, 0)
void Tiempo::set_hora(int h) {
    if (h < 0){
      hora = 0;
      return;
    }
  hora = h;
  return;
}

// DONE: Implementar aquí
// Incrementar 'cuenta' veces de a 1 segundo aplicando aritmética modular (% 60)
// y disparando incrementaMinutos(1) en cascada cuando el segundo vuelve a 0.
void Tiempo::incrementaSegundos(const int cuenta) {
    for(int i = 0; i < cuenta; i++){
      //Obtiene el residuo de 60 que es 0.
      segundo = (segundo + 1) % 60;
      //Verificar solo cuando es igual a 0.
      if (segundo == 0){
        incrementaMinutos(1);
      }
    }
  return;
}

// DONE: Implementar aquí
// Incrementar 'cuenta' veces de a 1 minuto aplicando aritmética modular (% 60)
// y disparando incrementaHoras(1) en cascada cuando el minuto vuelve a 0.
void Tiempo::incrementaMinutos(const int cuenta) {
     for(int i = 0; i < cuenta; i++){
      minuto = (minuto + 1) % 60;
      if (minuto == 0){
        incrementaHoras(1);
      }
    }
  return;
}

// DONE: Implementar aquí
// Incrementar 'cuenta' horas aplicando aritmética modular (% 24).
void Tiempo::incrementaHoras(const int cuenta) {
     for(int i = 0; i < cuenta; i++){
      hora = (hora + 1) % 24;
    }
  return;
}

// -----------------------------------------------------------------------------

class Semana_Laboral {
private:
    string nombre;
    long int dni;
    Tiempo T[5][2];     // 5 días (filas 0..4) x 2 fichadas (col 0: entrada, col 1: salida)
    Tiempo total_horas;

public:
    Semana_Laboral(const string& nom = "", long int d = 0) : nombre(nom), dni(d) {}

    void set_entrada(int dia, int h, int m, int s);
    void set_salida(int dia, int h, int m, int s);
    Tiempo get_total_horas();
};

// DONE: Implementar aquí
// Cargar en T[dia][0] la hora de entrada usando estableceHora(h, m, s) (validar dia en 0..4)
void Semana_Laboral::set_entrada(int dia, int h, int m, int s) {
    if (dia >= 0 && dia < 5){
      T[dia][0].estableceHora(h, m, s);
    }
  return;
}

// DONE: Implementar aquí
// Cargar en T[dia][1] la hora de salida usando estableceHora(h, m, s) (validar dia en 0..4)
void Semana_Laboral::set_salida(int dia, int h, int m, int s) {
    if(dia >= 0 && dia < 5){
      T[dia][1].estableceHora(h, m, s);
    }
  return;
}

// DONE: Implementar aquí
// Calcular para los 5 días la diferencia en segundos entre salida (col 1) y entrada (col 0),
// acumularla, reconvertir el total a horas, minutos y segundos, cargarlo en total_horas
// (usando set_hora para no truncar si supera 24 hs, y estableceMinuto / estableceSegundo)
// y retornar total_horas.
Tiempo Semana_Laboral::get_total_horas() {
    int horas = 0, minutos = 0, segundos = 0;
    int seg_min_totales = 0;

    for(int i = 1; i >= 0; i--){
      for(int j = 0; j < 5; j++){
        //No olvidarme de los getters.
        //Salida.
        if (i == 1){
          segundos += T[j][i].obtieneSegundo();
          minutos += T[j][i].obtieneMinuto();
          horas += T[j][i].obtieneHora1();

        //Entrada.
        } else {
          segundos -= T[j][i].obtieneSegundo();
          minutos -= T[j][i].obtieneMinuto();
          horas -= T[j][i].obtieneHora1();
        }
      }
    }
    //Con los segundos y minutos acumulados hago la conversion.
    seg_min_totales = horas * 3600 + minutos * 60 + segundos;
    total_horas.set_hora(seg_min_totales / 3600);
    total_horas.estableceMinuto((seg_min_totales % 3600) / 60);
    total_horas.estableceSegundo(seg_min_totales % 60);
    
    return total_horas;
}

int main() {
    cout << "=== PRUEBA 1: Acarreo horario en Tiempo ===" << endl;
    Tiempo t(23, 59, 50);
    t.incrementaSegundos(25);

    cout << "[ESPERADO] Universal: 00:00:15 | Estandar: 12:00:15 AM" << endl;
    cout << "[OBTENIDO] Universal: ";
    t.imprimeUniversal();
    cout << " | Estandar: ";
    t.imprimeEstandar();
    cout << endl << endl;

    cout << "=== PRUEBA 2: Composicion en Semana_Laboral ===" << endl;
    Semana_Laboral s("Operario", 12345678);
    for (int dia = 0; dia < 5; ++dia) {
        s.set_entrada(dia, 8, 0, 0);
        s.set_salida(dia, 18, 20, 40);
    }

    Tiempo ht = s.get_total_horas();
    cout << "[ESPERADO] Total semanal: 51:43:20" << endl;
    cout << "[OBTENIDO] Total semanal: ";
    ht.imprimeUniversal();
    cout << endl;

    return 0;
}
