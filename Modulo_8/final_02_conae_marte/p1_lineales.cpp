#include <iomanip>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// EXAMEN FINAL 02 (CONAE-Marte) - EJERCICIO 1 (20 pts)
// Contexto: Consola de telemetria ColaDeComandos (herencia de queue<Comando>).
//
// Reglas formales:
// - contarCriticosRecursivo(int nivelMin): debe implementarse de forma
//   recursiva (apoyado en un helper privado) contando comandos con
//   prioridad >= nivelMin sin destruir ni alterar el orden original.
// - obtenerPrimerCriticoIterativo(int nivelMin): debe implementarse de forma
//   iterativa retornando el id del primer comando con prioridad >= nivelMin
//   (o -1 si ninguno cumple), preservando intacta la cola original.
// ============================================================================

struct Comando {
    int id;
    int prioridad;
};

class ColaDeComandos : public queue<Comando> {
private:
    // Puede declarar aqui un helper privado recursivo si lo requiere.

public:
    void agregarComando(int id, int prioridad) {
        this->push({id, prioridad});
    }

    int contarCriticosRecursivo(int nivelMin);
    int obtenerPrimerCriticoIterativo(int nivelMin);
};

int ColaDeComandos::contarCriticosRecursivo(int nivelMin) {
    // IMPLEMENTE AQUI
    (void)nivelMin;
    return -1;
}

int ColaDeComandos::obtenerPrimerCriticoIterativo(int nivelMin) {
    // IMPLEMENTE AQUI
    (void)nivelMin;
    return -1;
}

// ============================================================================
// BATERIA DE PRUEBAS AUTOMATIZADAS (NO MODIFICAR)
// ============================================================================
bool verificarOrdenFIFO(ColaDeComandos copia, const vector<int>& idsEsperados) {
    if (copia.size() != idsEsperados.size()) {
        return false;
    }
    for (size_t i = 0; i < idsEsperados.size(); ++i) {
        if (copia.front().id != idsEsperados[i]) {
            return false;
        }
        copia.pop();
    }
    return true;
}

void cargarComandos(ColaDeComandos& q, const vector<Comando>& datos) {
    for (size_t i = 0; i < datos.size(); ++i) {
        q.agregarComando(datos[i].id, datos[i].prioridad);
    }
}

void imprimirFila(const string& nombre, const string& esperado, const string& obtenido, bool pass) {
    cout << left << setw(36) << nombre << " | "
         << setw(22) << esperado << " | "
         << setw(22) << obtenido << " | "
         << (pass ? "PASS" : "FAIL") << "\n";
}

int main() {
    cout << "===========================================================================================\n";
    cout << "  FINAL 02 (CONAE-MARTE) - P1: COLA DE COMANDOS RECURSIVA E ITERATIVA (20 PTS)\n";
    cout << "===========================================================================================\n";
    cout << left << setw(36) << "[PRUEBA]" << " | "
         << setw(22) << "[ESPERADO]" << " | "
         << setw(22) << "[OBTENIDO]" << " | "
         << "[PASS / FAIL]\n";
    cout << string(91, '-') << "\n";

    int pasadas = 0;
    const int total = 7;

    // 1. Conteo normal y primer critico
    {
        ColaDeComandos q;
        cargarComandos(q, {{501, 2}, {502, 7}, {503, 4}, {504, 9}, {505, 6}});
        int cnt = q.contarCriticosRecursivo(6);
        int id = q.obtenerPrimerCriticoIterativo(6);
        bool intacta = verificarOrdenFIFO(q, {501, 502, 503, 504, 505});
        bool ok = (cnt == 3 && id == 502 && intacta);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "cnt=" << cnt << ",id=" << id << (intacta ? "" : " ALT");
        imprimirFila("1. Normal (nivelMin=6)", "cnt=3,id=502", obs.str(), ok);
    }

    // 2. Ninguno cumple
    {
        ColaDeComandos q;
        cargarComandos(q, {{501, 2}, {502, 7}, {503, 4}, {504, 9}, {505, 6}});
        int cnt = q.contarCriticosRecursivo(15);
        int id = q.obtenerPrimerCriticoIterativo(15);
        bool intacta = verificarOrdenFIFO(q, {501, 502, 503, 504, 505});
        bool ok = (cnt == 0 && id == -1 && intacta);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "cnt=" << cnt << ",id=" << id << (intacta ? "" : " ALT");
        imprimirFila("2. Ninguno cumple (nivelMin=15)", "cnt=0,id=-1", obs.str(), ok);
    }

    // 3. Todos cumplen
    {
        ColaDeComandos q;
        cargarComandos(q, {{610, 8}, {611, 5}, {612, 10}});
        int cnt = q.contarCriticosRecursivo(5);
        int id = q.obtenerPrimerCriticoIterativo(5);
        bool intacta = verificarOrdenFIFO(q, {610, 611, 612});
        bool ok = (cnt == 3 && id == 610 && intacta);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "cnt=" << cnt << ",id=" << id << (intacta ? "" : " ALT");
        imprimirFila("3. Todos cumplen (nivelMin=5)", "cnt=3,id=610", obs.str(), ok);
    }

    // 4. Cola vacia
    {
        ColaDeComandos q;
        int cnt = q.contarCriticosRecursivo(1);
        int id = q.obtenerPrimerCriticoIterativo(1);
        bool ok = (cnt == 0 && id == -1 && q.empty());
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "cnt=" << cnt << ",id=" << id;
        imprimirFila("4. Cola vacia", "cnt=0,id=-1", obs.str(), ok);
    }

    // 5. Primer elemento unico critico
    {
        ColaDeComandos q;
        cargarComandos(q, {{701, 9}, {702, 1}, {703, 2}, {704, 3}});
        int cnt = q.contarCriticosRecursivo(9);
        int id = q.obtenerPrimerCriticoIterativo(9);
        bool intacta = verificarOrdenFIFO(q, {701, 702, 703, 704});
        bool ok = (cnt == 1 && id == 701 && intacta);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "cnt=" << cnt << ",id=" << id << (intacta ? "" : " ALT");
        imprimirFila("5. Solo el primero es critico", "cnt=1,id=701", obs.str(), ok);
    }

    // 6. Ultimo elemento unico critico
    {
        ColaDeComandos q;
        cargarComandos(q, {{801, 3}, {802, 4}, {803, 2}, {804, 8}});
        int cnt = q.contarCriticosRecursivo(8);
        int id = q.obtenerPrimerCriticoIterativo(8);
        bool intacta = verificarOrdenFIFO(q, {801, 802, 803, 804});
        bool ok = (cnt == 1 && id == 804 && intacta);
        if (ok) ++pasadas;
        ostringstream obs;
        obs << "cnt=" << cnt << ",id=" << id << (intacta ? "" : " ALT");
        imprimirFila("6. Solo el ultimo es critico", "cnt=1,id=804", obs.str(), ok);
    }

    // 7. Verificacion estricta de orden FIFO tras multiples consultas
    {
        ColaDeComandos q;
        cargarComandos(q, {{901, 3}, {902, 8}, {903, 5}, {904, 8}, {905, 1}});
        int cnt = q.contarCriticosRecursivo(8);
        int id = q.obtenerPrimerCriticoIterativo(8);

        vector<int> extraidos;
        while (!q.empty()) {
            extraidos.push_back(q.front().id);
            q.pop();
        }
        vector<int> esperadoIds = {901, 902, 903, 904, 905};
        bool ok = (cnt == 2 && id == 902 && extraidos == esperadoIds);
        if (ok) ++pasadas;

        ostringstream obs;
        if (extraidos.empty()) {
            obs << "[]";
        } else {
            for (size_t i = 0; i < extraidos.size(); ++i) {
                if (i > 0) obs << ",";
                obs << extraidos[i];
            }
        }
        imprimirFila("7. Desencole FIFO final intacto", "901,902,903,904,905", obs.str(), ok);
    }

    double puntaje = static_cast<double>(pasadas) * 20.0 / total;
    cout << string(91, '-') << "\n";
    cout << "Pruebas aprobadas: " << pasadas << " / " << total << "\n";
    cout << fixed << setprecision(2) << "PUNTAJE: " << puntaje << " / 20.00\n";
    cout << "===========================================================================================\n";

    return 0;
}
