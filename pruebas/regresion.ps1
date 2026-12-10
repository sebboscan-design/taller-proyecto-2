# Caso de Uso 2 en Windows (PowerShell). Hace lo mismo que regresion.sh.
# Uso (desde la carpeta del proyecto, ya compilado con make):
#   powershell -ExecutionPolicy Bypass -File pruebas\regresion.ps1
#
# Se corre con "cmd /c exe < entrada > salida" para que la entrada llegue tal
# cual (Get-Content | exe cambia la codificacion). En Windows la salida queda
# con fin de linea CRLF; por eso se compara con Get-Content, que lee linea por
# linea y no le importa si la linea termina en LF o CRLF.

$raiz = Get-Location
$salidas = Join-Path $raiz "pruebas\regresion"
$trabajo = Join-Path $salidas "ejecucion"
$exe = Join-Path $raiz "tallermecanico.exe"
Remove-Item -Recurse -Force $trabajo -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $trabajo | Out-Null
Set-Location $trabajo

foreach ($caso in "1a","1b","2","3a","3b","3c","4a","4b","5a","5b","6","7a") {
    cmd /c "`"$exe`" < `"$raiz\pruebas\entrada_$caso.txt`" > `"$salidas\salida_$caso.txt`""
}
$backup = Get-ChildItem -Directory -Filter "backup_*" | Select-Object -First 1
Copy-Item "$($backup.FullName)\vehiculos.bin" "datos\vehiculos.bin" -Force
foreach ($caso in "7b","8") {
    cmd /c "`"$exe`" < `"$raiz\pruebas\entrada_$caso.txt`" > `"$salidas\salida_$caso.txt`""
}
Set-Location $raiz
Remove-Item -Recurse -Force $trabajo

$patron = '\d{4}-\d{2}-\d{2}(_\d{2}-\d{2})?'
$distintos = 0
$informe = @("Regresion Proyecto 3 vs Proyecto 2 (PowerShell)", "")
foreach ($caso in "1a","1b","2","3a","3b","3c","4a","4b","5a","5b","6","7a","7b","8") {
    $p2 = Get-Content "pruebas\salida_$caso.txt"
    $p3 = Get-Content "$salidas\salida_$caso.txt"
    $crudo = @(Compare-Object $p2 $p3 -SyncWindow 0).Count / 2
    $p2n = $p2 | ForEach-Object { $_ -replace $patron, 'FECHA' }
    $p3n = $p3 | ForEach-Object { $_ -replace $patron, 'FECHA' }
    if (@(Compare-Object $p2n $p3n -SyncWindow 0).Count -eq 0) { $estado = "IGUAL sin fechas" }
    else { $estado = "DIFERENTE"; $distintos++ }
    $informe += "Caso ${caso}: $crudo linea(s) distintas en crudo -> $estado"
}
$informe += ""
$informe += "Casos con diferencias que no son fechas: $distintos"
$informe | Set-Content "$salidas\resultado_diff_windows.txt"
$informe | ForEach-Object { Write-Host $_ }
