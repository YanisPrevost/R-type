#
# EPITECH PROJECT, 2024
# R-Type
# File description:
# setup_and_build.ps1 - Script complet d'installation et build pour Windows
#

Write-Host "=========================================="
Write-Host "R-Type - Installation et Compilation"
Write-Host "=========================================="
Write-Host ""

# Fonction pour vérifier si une commande existe
function Test-Command {
    param($Command)
    try {
        Get-Command $Command -ErrorAction Stop | Out-Null
        return $true
    } catch {
        return $false
    }
}

# Fonction pour recharger le PATH
function Reload-Path {
    $env:Path = [System.Environment]::GetEnvironmentVariable("Path","Machine") + ";" + [System.Environment]::GetEnvironmentVariable("Path","User")
}

# 1. Vérifier et installer CMake
Write-Host "[1/4] Vérification de CMake..."
if (-not (Test-Command "cmake")) {
    Write-Host "  -> CMake non trouvé, installation en cours..."
    winget install Kitware.CMake --accept-source-agreements --accept-package-agreements
    if ($LASTEXITCODE -ne 0) {
        Write-Host "ERREUR: L'installation de CMake a échoué" -ForegroundColor Red
        exit 1
    }
    Reload-Path
    if (-not (Test-Command "cmake")) {
        Write-Host "ERREUR: CMake n'est toujours pas disponible après installation" -ForegroundColor Red
        Write-Host "Veuillez fermer et rouvrir PowerShell, puis relancer le script" -ForegroundColor Yellow
        exit 1
    }
} else {
    $cmakeVersion = cmake --version | Select-Object -First 1
    Write-Host "  -> CMake déjà installé: $cmakeVersion" -ForegroundColor Green
}

# 2. Vérifier et installer le compilateur C++ (MinGW)
Write-Host ""
Write-Host "[2/4] Vérification du compilateur C++..."
Reload-Path
if (-not (Test-Command "g++")) {
    Write-Host "  -> Compilateur C++ non trouvé, installation de MinGW-w64..."
    
    # Créer le dossier de destination
    $mingwPath = "C:\mingw64"
    if (-not (Test-Path $mingwPath)) {
        Write-Host "  -> Téléchargement de MinGW-w64..."
        $mingwUrl = "https://github.com/brechtsanders/winlibs_mingw/releases/download/15.2.0posix-13.0.0-ucrt-r3/winlibs-x86_64-posix-seh-gcc-15.2.0-mingw-w64ucrt-13.0.0-r3.7z"
        $tempFile = "$env:TEMP\mingw.7z"
        
        try {
            Invoke-WebRequest -Uri $mingwUrl -OutFile $tempFile -UseBasicParsing
            
            # Installer 7zip si nécessaire
            if (-not (Test-Command "7z")) {
                Write-Host "  -> Installation de 7-Zip..."
                winget install --id 7zip.7zip -e --accept-source-agreements --accept-package-agreements
                Reload-Path
            }
            
            # Extraire MinGW
            Write-Host "  -> Extraction de MinGW-w64..."
            & "C:\Program Files\7-Zip\7z.exe" x $tempFile -oC:\ -y | Out-Null
            
            # Nettoyer
            Remove-Item $tempFile -Force
            
            # Ajouter au PATH utilisateur
            $currentPath = [System.Environment]::GetEnvironmentVariable("Path", "User")
            $newPath = "$mingwPath\bin"
            if ($currentPath -notlike "*$newPath*") {
                [System.Environment]::SetEnvironmentVariable("Path", "$currentPath;$newPath", "User")
                Write-Host "  -> MinGW ajouté au PATH" -ForegroundColor Green
            }
            Reload-Path
            
        } catch {
            Write-Host "ERREUR: L'installation de MinGW a échoué: $_" -ForegroundColor Red
            exit 1
        }
    }
    
    if (-not (Test-Command "g++")) {
        Write-Host "ERREUR: g++ n'est toujours pas disponible" -ForegroundColor Red
        Write-Host "Veuillez fermer et rouvrir PowerShell, puis relancer le script" -ForegroundColor Yellow
        exit 1
    }
} else {
    $gccVersion = g++ --version | Select-Object -First 1
    Write-Host "  -> Compilateur C++ déjà installé: $gccVersion" -ForegroundColor Green
}

# 3. Nettoyer et créer le dossier build
Write-Host ""
Write-Host "[3/4] Préparation du build..."
if (Test-Path "build") {
    Write-Host "  -> Nettoyage du dossier build existant..."
    Remove-Item -Recurse -Force build
}
New-Item -ItemType Directory -Path build | Out-Null
Write-Host "  -> Dossier build créé" -ForegroundColor Green

# 4. Configuration et compilation
Write-Host ""
Write-Host "[4/4] Configuration et compilation du projet..."
Set-Location build

Write-Host "  -> Configuration CMake..."
cmake -G "MinGW Makefiles" ..
if ($LASTEXITCODE -ne 0) {
    Write-Host "ERREUR: La configuration CMake a échoué" -ForegroundColor Red
    Set-Location ..
    exit 1
}

Write-Host ""
Write-Host "  -> Compilation en cours (cela peut prendre plusieurs minutes)..."
$numCores = [Environment]::ProcessorCount
if ($numCores -gt 0) {
    cmake --build . --parallel $numCores
} else {
    cmake --build .
}
if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "ERREUR: La compilation a échoué" -ForegroundColor Red
    Set-Location ..
    exit 1
}

Set-Location ..

Write-Host ""
Write-Host "=========================================="
Write-Host "BUILD TERMINÉ AVEC SUCCÈS !" -ForegroundColor Green
Write-Host "=========================================="
Write-Host ""
Write-Host "Les exécutables sont disponibles dans:" -ForegroundColor Cyan
Write-Host "  - Serveur: build\bin\r-type_server.exe"
Write-Host "  - Client:  build\bin\r-type_client.exe"
Write-Host ""
Write-Host "Pour lancer le serveur: .\build\bin\r-type_server.exe"
Write-Host "Pour lancer le client:  .\build\bin\r-type_client.exe"
Write-Host ""
