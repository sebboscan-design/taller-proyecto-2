#!/bin/bash
# Caso de Uso 2: regresion contra el Proyecto 2.
#
# Corre el Proyecto 3 con las MISMAS entradas del Proyecto 2 (pruebas/entrada_*.txt),
# guarda lo que imprime en pruebas/regresion/salida_*.txt y lo compara con diff
# contra las salidas que dio el Proyecto 2 (pruebas/salida_*.txt).
#
# Uso (desde la carpeta del proyecto):   bash pruebas/regresion.sh
#
# No toca la carpeta datos/ del proyecto: los casos empiezan sin datos, asi que
# se corren dentro de una carpeta temporal (pruebas/regresion/ejecucion/).

set -e
make -s

RAIZ=$(pwd)
SALIDAS="$RAIZ/pruebas/regresion"
TRABAJO="$SALIDAS/ejecucion"
rm -rf "$TRABAJO"
mkdir -p "$TRABAJO"
cd "$TRABAJO"

for caso in 1a 1b 2 3a 3b 3c 4a 4b 5a 5b 6 7a; do
    "$RAIZ/tallermecanico" < "$RAIZ/pruebas/entrada_$caso.txt" > "$SALIDAS/salida_$caso.txt"
done
# caso 7: se reemplaza vehiculos.bin por la copia del backup (igual que en el P2)
cp backup_*/vehiculos.bin datos/vehiculos.bin
for caso in 7b 8; do
    "$RAIZ/tallermecanico" < "$RAIZ/pruebas/entrada_$caso.txt" > "$SALIDAS/salida_$caso.txt"
done
cd "$RAIZ"
rm -rf "$TRABAJO"

# Dos comparaciones por caso:
#  - diff crudo: tal cual. Solo pueden diferir las fechas (el P2 se corrio otro dia)
#  - diff sin fechas: se cambia toda fecha AAAA-MM-DD (y la hora del backup) por FECHA
#    antes de comparar. Tiene que quedar vacio.
RESULTADO="$SALIDAS/resultado_diff.txt"
SIN_FECHA='s/[0-9]{4}-[0-9]{2}-[0-9]{2}(_[0-9]{2}-[0-9]{2})?/FECHA/g'
{
    echo "Regresion Proyecto 3 vs Proyecto 2 - $(date '+%Y-%m-%d %H:%M')"
    echo
    total=0
    for caso in 1a 1b 2 3a 3b 3c 4a 4b 5a 5b 6 7a 7b 8; do
        p2="pruebas/salida_$caso.txt"
        p3="$SALIDAS/salida_$caso.txt"
        crudas=$( (diff "$p2" "$p3" || true) | grep -c '^<' || true)
        if diff <(sed -E "$SIN_FECHA" "$p2") <(sed -E "$SIN_FECHA" "$p3") > /dev/null; then
            estado="IGUAL sin fechas"
        else
            estado="DIFERENTE"
            total=$((total + 1))
        fi
        echo "Caso $caso: $crudas linea(s) distintas en crudo -> $estado"
    done
    echo
    echo "Casos con diferencias que no son fechas: $total"
    echo
    echo "===== diff crudo completo (solo deben aparecer fechas) ====="
    for caso in 1a 1b 2 3a 3b 3c 4a 4b 5a 5b 6 7a 7b 8; do
        echo "--- caso $caso ---"
        diff "pruebas/salida_$caso.txt" "$SALIDAS/salida_$caso.txt" || true
    done
} > "$RESULTADO"

head -18 "$RESULTADO"
echo "Detalle completo en $RESULTADO"
