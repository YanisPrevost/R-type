# Guide de Build Windows - R-Type

## 🚀 Installation et Build Automatique (Première fois)

Pour installer tous les outils nécessaires et compiler le projet :

```powershell
.\setup_and_build.ps1
```

Ce script va automatiquement :
1. ✅ Installer CMake (si non présent)
2. ✅ Installer MinGW-w64 (compilateur C++)
3. ✅ Installer 7-Zip (pour extraction)
4. ✅ Configurer le projet avec CMake
5. ✅ Compiler le projet complet

⚠️ **Note**: Si le script vous demande de redémarrer PowerShell, fermez et rouvrez PowerShell puis relancez le script.

## 🔄 Build Rapide (Après première installation)

Une fois les outils installés, utilisez le script rapide :

```powershell
.\build.ps1
```

## 📦 Exécutables Générés

Après compilation, vous trouverez :
- **Serveur**: `build\bin\r-type_server.exe`
- **Client**: `build\bin\r-type_client.exe`

## 🎮 Lancer le Jeu

### Lancer le serveur :
```powershell
.\run_server.ps1
# Ou avec un port personnalisé
.\run_server.ps1 -Port 8080
# Ou en mode debug
.\run_server.ps1 -Debug
```

### Lancer le client :
```powershell
.\run_client.ps1
```

**Note**: Les scripts de lancement ajoutent automatiquement MinGW au PATH pour les DLLs runtime.

## 🛠️ Prérequis Manuels (Alternative)

Si vous préférez installer manuellement :

### 1. CMake
```powershell
winget install Kitware.CMake
```

### 2. MinGW-w64
Télécharger depuis : https://winlibs.com/
Extraire dans `C:\mingw64` et ajouter `C:\mingw64\bin` au PATH

### 3. Build Manuel
```powershell
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
cmake --build .
```

## 🐛 Résolution de Problèmes

### "cmake n'est pas reconnu..."
➡️ Fermez et rouvrez PowerShell après l'installation

### "g++ n'est pas reconnu..."
➡️ Vérifiez que `C:\mingw64\bin` est dans votre PATH
➡️ Relancez PowerShell

### Erreurs de compilation
➡️ Supprimez le dossier `build` et relancez
➡️ Utilisez `.\setup_and_build.ps1` pour un build propre

## 📋 Configuration Système Requise

- **OS**: Windows 10/11
- **RAM**: 4 GB minimum
- **Espace disque**: 2 GB pour les outils + build
- **PowerShell**: Version 5.1 ou supérieure

## 🔍 Vérifier l'Installation

```powershell
# Vérifier CMake
cmake --version

# Vérifier le compilateur
g++ --version
```
