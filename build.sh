#!/bin/bash

##
## EPITECH PROJECT, 2024
## R-Type
## File description:
## build.sh - Script de build automatique
##

set -e

echo "=========================================="
echo "R-Type - Compilation automatique"
echo "=========================================="

# Détecter la plateforme
PLATFORM=""
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    PLATFORM="Linux"
elif [[ "$OSTYPE" == "darwin"* ]]; then
    PLATFORM="macOS"
elif [[ "$OSTYPE" == "msys" ]] || [[ "$OSTYPE" == "win32" ]]; then
    PLATFORM="Windows"
else
    echo "Plateforme non supportée: $OSTYPE"
    exit 1
fi

echo "Plateforme détectée: $PLATFORM"

# Vérifier CMake
if ! command -v cmake &> /dev/null; then
    echo "Erreur: CMake n'est pas installé"
    echo "Veuillez installer CMake et réessayer"
    exit 1
fi

# Créer le dossier de build
echo "Création du dossier build..."
rm -rf build
mkdir -p build
cd build

# Configuration
echo "Configuration du projet..."
cmake ..

# Compilation
echo "Compilation..."
if [[ "$PLATFORM" == "Windows" ]]; then
    cmake --build . --config Release
else
    make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
fi

echo "=========================================="
echo "Compilation terminée avec succès!"
echo "=========================================="
echo "Pour lancer les exécutables:"
echo "- Serveur: ./r-type_server"
echo "- Client:  ./r-type_client"
if [[ "$PLATFORM" == "macOS" ]]; then
    echo "- IP public du serveur: $(ipconfig getifaddr en0 2>/dev/null)"
elif [[ "$PLATFORM" == "Linux" ]]; then
    echo "- IP public du serveur: $(hostname -I | awk '{print $1}')"
fi
echo "=========================================="
