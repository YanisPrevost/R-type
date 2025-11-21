# Cross-Platform Build & Deployment

## Plateformes supportées

R-Type est conçu pour être **cross-platform** et fonctionne sur :

- ✅ **Linux** (Ubuntu 20.04+, Debian 11+, Fedora 35+)
- ✅ **macOS** (macOS 11 Big Sur+, Intel & Apple Silicon)
- ✅ **Windows** (Windows 10/11, MSVC 2019+)

## Dépendances automatiques

Le projet utilise **CMake FetchContent** pour télécharger et compiler automatiquement les dépendances nécessaires :

### SFML 2.6.1
- **Graphics** : Rendu des sprites, textes, formes
- **Window** : Gestion de la fenêtre et des événements
- **System** : Threads, clock, vectors
- **Audio** : Sons et musiques

### EnTT 3.13.2
- Bibliothèque ECS (Entity Component System) header-only
- Automatiquement incluse via `External/entt/`

## Build cross-platform

### 🐧 Linux

#### Prérequis système
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y build-essential cmake git libx11-dev \
    libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
    libgl1-mesa-dev libopenal-dev libvorbis-dev libflac-dev

# Fedora
sudo dnf install -y gcc-c++ cmake git libX11-devel \
    libXrandr-devel libXcursor-devel libXi-devel systemd-devel \
    mesa-libGL-devel openal-soft-devel libvorbis-devel flac-devel
```

#### Compilation
```bash
./build.sh
```

**Ce qui se passe :**
1. Détecte la plateforme Linux
2. Crée le dossier `build/`
3. CMake télécharge SFML si non installé
4. Compile avec `make -j$(nproc)`
5. Copie les exécutables à la racine : `r-type_server`, `r-type_client`

#### Exécution
```bash
# Serveur
./r-type_server 4242

# Client
./r-type_client
```

---

### 🍎 macOS

#### Prérequis système
```bash
# Installer Homebrew (si pas déjà installé)
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Installer CMake et dépendances
brew install cmake
```

**Note** : Les bibliothèques système macOS (OpenGL, OpenAL) sont déjà présentes.

#### Compilation
```bash
./build.sh
```

**Ce qui se passe :**
1. Détecte la plateforme macOS
2. Configure les chemins Homebrew (`/opt/homebrew` pour Apple Silicon, `/usr/local` pour Intel)
3. CMake télécharge SFML
4. Compile avec `make -j$(sysctl -n hw.ncpu)`
5. Copie les exécutables à la racine

#### Exécution
```bash
# Serveur
./r-type_server 4242

# Client
./r-type_client
```

**Spécificités macOS :**
- RPATH configuré pour trouver les frameworks SFML
- Support Apple Silicon (M1/M2) et Intel (x86_64)

---

### 🪟 Windows

#### Prérequis système
1. **Visual Studio 2019 ou supérieur** avec "Desktop development with C++"
2. **CMake 3.16+** : [Télécharger ici](https://cmake.org/download/)
3. **Git** : [Télécharger ici](https://git-scm.com/download/win)

#### Compilation (PowerShell ou CMD)
```cmd
build.bat
```

**Ce qui se passe :**
1. Détecte la plateforme Windows
2. Vérifie la présence de CMake
3. CMake télécharge SFML et compile en statique
4. Génère les solutions Visual Studio
5. Compile en mode `Release`
6. Les exécutables sont dans `build/bin/Release/`

#### Exécution
```cmd
REM Serveur
build\bin\Release\r-type_server.exe 4242

REM Client
build\bin\Release\r-type_client.exe
```

**Alternative (après build) :**
```cmd
REM Les exécutables sont aussi copiés à la racine
r-type_server.exe 4242
r-type_client.exe
```

**Spécificités Windows :**
- Lien avec `ws2_32.lib` (Winsock2 pour UDP)
- SFML compilé en statique pour éviter les DLL
- Les DLLs SFML sont copiées si `BUILD_SHARED_LIBS=ON`

---

**État actuel** : 🟢 **Fonctionnel** sur Linux/macOS/Windows avec quelques dépendances système manuelles sur Linux.
