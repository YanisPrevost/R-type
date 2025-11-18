@echo off
REM EPITECH PROJECT, 2024
REM R-Type
REM File description:
REM build.bat - Script de build Windows

echo ==========================================
echo R-Type - Compilation automatique
echo ==========================================

REM Vérifier CMake
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo Erreur: CMake n'est pas installe
    echo Veuillez installer CMake et reessayer
    exit /b 1
)

REM Créer le dossier de build
echo Creation du dossier build...
if exist build rmdir /s /q build
mkdir build
cd build

REM Configuration
echo Configuration du projet...
cmake ..
if %errorlevel% neq 0 (
    echo Erreur lors de la configuration
    exit /b 1
)

REM Compilation
echo Compilation...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo Erreur lors de la compilation
    exit /b 1
)

echo ==========================================
echo Compilation terminee avec succes!
echo ==========================================
echo Pour lancer les executables:
echo - Serveur: bin\Release\r-type_server.exe
echo - Client:  bin\Release\r-type_client.exe
echo "- IP public du serveur: $(ipconfig | findstr /i 'IPv4')"
echo ==========================================

cd ..
