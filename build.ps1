#
# EPITECH PROJECT, 2024
# R-Type
# File description:
# build.ps1 - Script de build rapide (nécessite CMake et MinGW déjà installés)
#

# Recharger les variables d'environnement PATH
$env:Path = [System.Environment]::GetEnvironmentVariable("Path","Machine") + ";" + [System.Environment]::GetEnvironmentVariable("Path","User")

Write-Host "=========================================="
Write-Host "R-Type - Compilation rapide"
Write-Host "=========================================="

# Nettoyer et créer le dossier build
if (Test-Path "build") {
    Write-Host "Nettoyage du dossier build..."
    Remove-Item -Recurse -Force build
}
New-Item -ItemType Directory -Path build | Out-Null

# Configuration
Write-Host "Configuration CMake..."
Set-Location build
cmake -G "MinGW Makefiles" ..
if ($LASTEXITCODE -ne 0) {
    Write-Host "ERREUR: La configuration a échoué" -ForegroundColor Red
    Set-Location ..
    exit 1
}

# Compilation
Write-Host "Compilation..."
$numCores = [Environment]::ProcessorCount
if ($numCores -gt 0) {
    cmake --build . --parallel $numCores
} else {
    cmake --build .
}
if ($LASTEXITCODE -ne 0) {
    Write-Host "ERREUR: La compilation a échoué" -ForegroundColor Red
    Set-Location ..
    exit 1
}

Set-Location ..
Write-Host ""
Write-Host "BUILD TERMINÉ !" -ForegroundColor Green
Write-Host "Serveur: .\build\bin\r-type_server.exe"
Write-Host "Client:  .\build\bin\r-type_client.exe"
