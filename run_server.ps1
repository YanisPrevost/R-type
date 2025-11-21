# Script pour lancer le serveur avec gestion d'erreur
param(
    [int]$Port = 4242,
    [switch]$Debug
)

# Ajouter MinGW au PATH pour les DLLs runtime
if (Test-Path "C:\mingw64\bin") {
    $env:Path += ";C:\mingw64\bin"
}

Write-Host "=== Lancement du serveur R-Type ===" -ForegroundColor Cyan
Write-Host "Port: $Port" -ForegroundColor Yellow

$args = @($Port)
if ($Debug) {
    $args += "-d"
    Write-Host "Mode: Debug" -ForegroundColor Yellow
}

try {
    $serverPath = ".\build\bin\r-type_server.exe"
    
    if (-not (Test-Path $serverPath)) {
        Write-Host "ERREUR: Serveur non trouvé à $serverPath" -ForegroundColor Red
        Write-Host "Compilez d'abord avec .\build.ps1" -ForegroundColor Yellow
        exit 1
    }
    
    Write-Host ""
    Write-Host "Démarrage du serveur..." -ForegroundColor Green
    Write-Host "Appuyez sur Ctrl+C pour arrêter" -ForegroundColor Gray
    Write-Host ""
    
    & $serverPath @args
    
    $exitCode = $LASTEXITCODE
    if ($exitCode -ne 0) {
        Write-Host ""
        Write-Host "Le serveur s'est arrêté avec le code: $exitCode" -ForegroundColor Red
    }
} catch {
    Write-Host "ERREUR lors du lancement: $_" -ForegroundColor Red
    exit 1
}
