# Script pour lancer le client

# Ajouter MinGW au PATH pour les DLLs runtime
if (Test-Path "C:\mingw64\bin") {
    $env:Path += ";C:\mingw64\bin"
}

Write-Host "=== Lancement du client R-Type ===" -ForegroundColor Cyan

try {
    $clientPath = ".\build\bin\r-type_client.exe"
    
    if (-not (Test-Path $clientPath)) {
        Write-Host "ERREUR: Client non trouvé à $clientPath" -ForegroundColor Red
        Write-Host "Compilez d'abord avec .\build.ps1" -ForegroundColor Yellow
        exit 1
    }
    
    Write-Host "Démarrage du client..." -ForegroundColor Green
    Write-Host ""
    
    & $clientPath
    
    $exitCode = $LASTEXITCODE
    if ($exitCode -ne 0) {
        Write-Host ""
        Write-Host "Le client s'est arrêté avec le code: $exitCode" -ForegroundColor Red
    }
} catch {
    Write-Host "ERREUR lors du lancement: $_" -ForegroundColor Red
    exit 1
}
