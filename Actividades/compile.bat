:: Para compilar necesitamos este codigo .\compile.bat archivo.cpp

@echo off
setlocal enabledelayedexpansion

if "%~1"=="" (
    echo Uso: compile.bat Actividad1.cpp [argumentos...]
    exit /b 1
)

if not exist "%~1" (
    echo Error: No se encontro el archivo "%~1".
    exit /b 1
)

set "SRC=%~1"
set "EXE=%~dpn1.exe"

:: Extraer el primer argumento (.cpp) y conservar el resto para pasarlos al programa
shift

echo Compilando "%SRC%"...
g++ -std=c++17 -Wall -Wextra "%SRC%" -o "%EXE%"

if errorlevel 1 (
    echo.
    echo [ERROR] Fallo la compilacion.
    exit /b 1
)

echo Ejecutando "%EXE%"...
echo ----------------------------------------
"%EXE%" %1 %2 %3 %4 %5 %6 %7 %8 %9
set "EXIT_CODE=%errorlevel%"
echo ----------------------------------------
echo Programa finalizado con codigo: %EXIT_CODE%

exit /b %EXIT_CODE%