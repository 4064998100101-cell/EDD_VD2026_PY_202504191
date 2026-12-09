
@echo off
setlocal enabledelayedexpansion
:: Para compilar necesitamos este codigo .\compile.bat main.cpp
if "%~1"=="" (
    echo Uso: compile.bat main.cpp [argumentos...]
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
g++ -std=c++17 -Wall -Wextra "%SRC%" -o "%EXE%" -lws2_32

if errorlevel 1 (
    echo.
    echo [ERROR] Fallo la compilacion.
    exit /b 1
)

echo Ejecutando "%EXE%"...
echo ----------------------------------------
"%EXE%" %*
set "EXIT_CODE=%errorlevel%"
echo ----------------------------------------
echo Programa finalizado con codigo: %EXIT_CODE%

exit /b %EXIT_CODE%