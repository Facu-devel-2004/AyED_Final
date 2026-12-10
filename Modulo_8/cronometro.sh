#!/usr/bin/env bash
set -u

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
LIMITE_SEG=7200 # 120 minutos estrictos

obtener_carpeta() {
    case "$1" in
        1) echo "final_01_ark_systems" ;;
        2) echo "final_02_conae_marte" ;;
        3) echo "final_03_sanatorio_iot" ;;
        4) echo "final_04_desafio_infraestructura" ;;
        5) echo "final_05_desafio_integrador_total" ;;
        *) return 1 ;;
    esac
}

obtener_titulo() {
    case "$1" in
        1) echo "Final 01 - ARK-Systems" ;;
        2) echo "Final 02 - CONAE-Marte" ;;
        3) echo "Final 03 - Sanatorio IoT" ;;
        4) echo "Final 04 - Desafio Infraestructura" ;;
        5) echo "Final 05 - Desafio Integrador Total" ;;
        *) return 1 ;;
    esac
}

formatear_mmss() {
    local seg="$1"
    local min=$((seg / 60))
    local rem=$((seg % 60))
    printf "%02d:%02d" "$min" "$rem"
}

mostrar_uso() {
    echo "Uso: ./cronometro.sh <comando> <1..5>"
    echo ""
    echo "Comandos disponibles:"
    echo "  iniciar <1..5>    Inicia el cronometro de 120:00 para el simulacro indicado."
    echo "  estado <1..5>     Muestra tiempo transcurrido/restante y estado de p1, p2, p3."
    echo "  evaluar <1..5>    Compila y evalua p1, p2, p3 (timeout 3s) y ofrece p4_teoria."
    echo "  reiniciar <1..5>  Elimina el registro de tiempo y binarios compilados del simulacro."
    echo ""
    echo "Simulacros:"
    echo "  1 -> final_01_ark_systems"
    echo "  2 -> final_02_conae_marte"
    echo "  3 -> final_03_sanatorio_iot"
    echo "  4 -> final_04_desafio_infraestructura"
    echo "  5 -> final_05_desafio_integrador_total"
}

mostrar_tiempo() {
    local timer_file="$1"
    if [ ! -f "$timer_file" ]; then
        echo "Cronometro       : NO INICIADO (ejecuta './cronometro.sh iniciar <1..5>')"
        return 1
    fi

    local inicio
    inicio="$(cat "$timer_file")"
    local ahora
    ahora="$(date +%s)"
    local transcurrido=$((ahora - inicio))
    if [ "$transcurrido" -lt 0 ]; then
        transcurrido=0
    fi

    local trans_str
    trans_str="$(formatear_mmss "$transcurrido")"
    echo "Tiempo empleado  : $trans_str / 120:00"

    if [ "$transcurrido" -le "$LIMITE_SEG" ]; then
        local restante=$((LIMITE_SEG - transcurrido))
        local rest_str
        rest_str="$(formatear_mmss "$restante")"
        echo "Tiempo restante  : $rest_str"
        if [ "$restante" -le 600 ]; then
            echo "[ALERTA] Quedan menos de 10 minutos para completar el examen."
        fi
    else
        local excedido=$((transcurrido - LIMITE_SEG))
        local exc_str
        exc_str="$(formatear_mmss "$excedido")"
        echo "[ALERTA] TIEMPO EXCEDIDO en +$exc_str sobre el limite oficial de 120:00."
    fi
    return 0
}

compilar_y_correr_practico() {
    local dir_examen="$1"
    local src="$2"
    local bin="$3"
    local out_file="$4"
    local err_file="$5"

    if ! g++ -std=c++11 -Wall -Wextra "$dir_examen/$src" -o "$dir_examen/$bin" 2>"$err_file"; then
        return 10
    fi

    timeout 3s "$dir_examen/$bin" >"$out_file" 2>&1
    local rc=$?
    return "$rc"
}

extraer_puntaje() {
    local out_file="$1"
    local val
    val="$(grep -E "PUNTAJE:" "$out_file" | tail -n 1 | awk -F':' '{print $2}' | awk -F'/' '{print $1}' | tr -d '[:space:]')"
    if [ -z "$val" ]; then
        echo "0.00"
    else
        echo "$val"
    fi
}

extraer_aprobadas() {
    local out_file="$1"
    local val
    val="$(grep -E "Pruebas aprobadas:" "$out_file" | tail -n 1 | awk -F':' '{print $2}' | tr -d '[:space:]')"
    if [ -z "$val" ]; then
        echo "0/0"
    else
        echo "$val"
    fi
}

if [ "$#" -ne 2 ]; then
    mostrar_uso
    exit 1
fi

CMD="$1"
NUM="$2"

CARPETA="$(obtener_carpeta "$NUM")" || {
    echo "Error: el numero de examen debe estar entre 1 y 5."
    mostrar_uso
    exit 1
}

TITULO="$(obtener_titulo "$NUM")"
DIR_EXAMEN="$SCRIPT_DIR/$CARPETA"
TIMER_FILE="$SCRIPT_DIR/.timer_final_0${NUM}"

if [ ! -d "$DIR_EXAMEN" ]; then
    echo "Error: no se encontro la carpeta $DIR_EXAMEN"
    exit 1
fi

case "$CMD" in
    iniciar)
        echo "======================================================================"
        echo "  $TITULO"
        echo "======================================================================"
        if [ -f "$TIMER_FILE" ]; then
            echo "El cronometro para el Simulacro $NUM ya estaba iniciado."
            mostrar_tiempo "$TIMER_FILE"
            echo "Si deseas comenzar de cero, ejecuta: ./cronometro.sh reiniciar $NUM"
            exit 0
        fi

        date +%s > "$TIMER_FILE"
        echo "Cronometro iniciado! Limite estricto: 120:00 minutos (7200 segundos)."
        echo ""
        echo "Pasos recomendados:"
        echo "  1. Lee la hoja oficial: $CARPETA/ENUNCIADO.md"
        echo "  2. Implementa tus soluciones en p1_lineales.cpp, p2_arboles.cpp y p3_grafos.cpp"
        echo "  3. Compila individualmente dentro de $CARPETA con:"
        echo "       make p1 | make p2 | make p3 | make teoria"
        echo "  4. Controla tu avance en cualquier momento con:"
        echo "       ./cronometro.sh estado $NUM"
        echo "  5. Al finalizar, evalua el simulacro completo con:"
        echo "       ./cronometro.sh evaluar $NUM"
        echo "======================================================================"
        ;;

    estado)
        echo "======================================================================"
        echo "  ESTADO - $TITULO"
        echo "======================================================================"
        mostrar_tiempo "$TIMER_FILE" || true
        echo "----------------------------------------------------------------------"
        tmp_dir="$(mktemp -d)"
        trap 'rm -rf "$tmp_dir"' EXIT

        for item in "p1_lineales.cpp:p1_lineales:20" "p2_arboles.cpp:p2_arboles:25" "p3_grafos.cpp:p3_grafos:25"; do
            IFS=':' read -r src bin max_pts <<< "$item"
            out_f="$tmp_dir/${bin}.out"
            err_f="$tmp_dir/${bin}.err"
            compilar_y_correr_practico "$DIR_EXAMEN" "$src" "$bin" "$out_f" "$err_f"
            rc=$?
            if [ "$rc" -eq 10 ]; then
                echo "  [$bin] ERROR DE COMPILACION"
            elif [ "$rc" -eq 124 ]; then
                echo "  [$bin] TIMEOUT (>3s) - posible bucle infinito o recursion sin corte"
            elif [ "$rc" -ge 128 ]; then
                echo "  [$bin] CRASH en ejecucion (signal $((rc - 128)))"
            elif [ "$rc" -ne 0 ]; then
                echo "  [$bin] Finalizo con codigo de error ($rc)"
            else
                aprob="$(extraer_aprobadas "$out_f")"
                pts="$(extraer_puntaje "$out_f")"
                echo "  [$bin] Compila OK | Pruebas: $aprob | Puntaje: $pts / $max_pts"
            fi
        done
        echo "======================================================================"
        ;;

    evaluar)
        echo "======================================================================"
        echo "  EVALUACION FINAL - $TITULO"
        echo "======================================================================"
        mostrar_tiempo "$TIMER_FILE" || true
        echo ""

        tmp_dir="$(mktemp -d)"
        trap 'rm -rf "$tmp_dir"' EXIT

        subtotal_practico="0.00"

        for item in "p1_lineales.cpp:p1_lineales:20" "p2_arboles.cpp:p2_arboles:25" "p3_grafos.cpp:p3_grafos:25"; do
            IFS=':' read -r src bin max_pts <<< "$item"
            out_f="$tmp_dir/${bin}.out"
            err_f="$tmp_dir/${bin}.err"

            echo "----------------------------------------------------------------------"
            echo ">>> Evaluando $src ($max_pts pts)..."
            compilar_y_correr_practico "$DIR_EXAMEN" "$src" "$bin" "$out_f" "$err_f"
            rc=$?

            if [ "$rc" -eq 10 ]; then
                echo "[ERROR DE COMPILACION en $src]"
                cat "$err_f"
            elif [ "$rc" -eq 124 ]; then
                echo "[TIMEOUT > 3s en $bin] Posible bucle infinito o desbordamiento de pila."
            elif [ "$rc" -ge 128 ]; then
                echo "[CRASH en $bin] Termino por senal $((rc - 128)) (ej. Segmentation Fault)."
                cat "$out_f"
            else
                if [ -s "$err_f" ]; then
                    echo "[WARNINGS DE COMPILACION]"
                    cat "$err_f"
                fi
                cat "$out_f"
                pts="$(extraer_puntaje "$out_f")"
                subtotal_practico="$(awk -v a="$subtotal_practico" -v b="$pts" 'BEGIN { printf "%.2f", a + b }')"
            fi
        done

        echo "======================================================================"
        echo "  SUBTOTAL PRACTICO : $subtotal_practico / 70.00"
        echo "======================================================================"

        echo ""
        read -r -p "¿Deseas lanzar ahora ./p4_teoria para completar los 30 pts de teoria? [s/N]: " resp
        if [ "$resp" = "s" ] || [ "$resp" = "S" ]; then
            if g++ -std=c++11 -Wall -Wextra "$DIR_EXAMEN/p4_teoria.cpp" -o "$DIR_EXAMEN/p4_teoria"; then
                echo ""
                "$DIR_EXAMEN/p4_teoria"
            else
                echo "Error al compilar p4_teoria.cpp"
            fi
        fi

        echo ""
        read -r -p "Ingresa tu puntaje obtenido en p4_teoria (0..30, o Enter para omitir): " pts_teoria
        if [ -n "$pts_teoria" ]; then
            if echo "$pts_teoria" | grep -Eq '^[0-9]+([.][0-9]+)?$'; then
                total="$(awk -v a="$subtotal_practico" -v b="$pts_teoria" 'BEGIN { printf "%.2f", a + b }')"
                estado_final="$(awk -v t="$total" 'BEGIN { print (t >= 60.0) ? "APROBADO (>= 60)" : "DESAPROBADO (< 60)" }')"
                echo "======================================================================"
                echo "  RESUMEN FINAL DEL SIMULACRO"
                echo "  Subtotal Practico : $subtotal_practico / 70.00"
                echo "  Puntaje Teoria    : $pts_teoria / 30"
                echo "  PUNTAJE TOTAL     : $total / 100.00"
                echo "  CONDICION         : $estado_final"
                echo "======================================================================"
            else
                echo "Puntaje teorico no numerico; se conserva solo el subtotal practico ($subtotal_practico / 70.00)."
            fi
        fi
        ;;

    reiniciar)
        rm -f "$TIMER_FILE"
        rm -f "$DIR_EXAMEN/p1_lineales" "$DIR_EXAMEN/p2_arboles" "$DIR_EXAMEN/p3_grafos" "$DIR_EXAMEN/p4_teoria"
        echo "Simulacro $NUM ($TITULO) reiniciado: timestamp y binarios eliminados."
        ;;

    *)
        echo "Comando desconocido: $CMD"
        mostrar_uso
        exit 1
        ;;
esac
