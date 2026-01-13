# R-Type
[![Build Linux](https://github.com/EpitechPGE3-2025/G-CPP-500-MAR-5-2-rtype-1/actions/workflows/build_linux.yml/badge.svg)](https://github.com/EpitechPGE3-2025/G-CPP-500-MAR-5-2-rtype-1/actions/workflows/build_linux.yml)
[![Build Windows](https://github.com/EpitechPGE3-2025/G-CPP-500-MAR-5-2-rtype-1/actions/workflows/build_windows.yml/badge.svg)](https://github.com/EpitechPGE3-2025/G-CPP-500-MAR-5-2-rtype-1/actions/workflows/build_windows.yml)
[![Build macOS](https://github.com/EpitechPGE3-2025/G-CPP-500-MAR-5-2-rtype-1/actions/workflows/build_macos.yml/badge.svg)](https://github.com/EpitechPGE3-2025/G-CPP-500-MAR-5-2-rtype-1/actions/workflows/build_macos.yml)

[![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20Windows-blue)]()
[![C++](https://img.shields.io/badge/C%2B%2B-17-orange)]()
[![SFML](https://img.shields.io/badge/SFML-2.6.1-green)]()
[![License](https://img.shields.io/badge/license-MIT-purple)]()

Implémentation multiplayer du jeu R-Type avec architecture client-serveur UDP et ECS (Entity Component System).

**Dernière mise à jour : 13 janvier 2026 - Version 2.5.0**

## Table des matières

- [Vue d'ensemble](#vue-densemble)
- [Architecture](#architecture)
- [Prérequis](#prérequis)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Documentation](#documentation)
- [Structure du projet](#structure-du-projet)
- [Développement](#développement)

## Vue d'ensemble

R-Type est un shoot'em up spatial multijoueur où les joueurs contrôlent des vaisseaux dans un lobby avant de commencer une partie en mode infini. Le projet démontre :

- **Networking UDP** avec protocole binaire custom
- **Architecture ECS** (EnTT) pour la gestion des entités
- **Rendu SFML** avec animations, sprites et UI
- **Cross-platform** (Linux, macOS, Windows)
- **Système de pseudos** synchronisé réseau
- **Mode Infini** avec difficulté progressive et boss multiples
- **Système de chapeaux** cosmétiques
- **Effets visuels** (explosions de boss, nuke)
- **Power-ups** (Shield, Speed, Damage, Health, Nuke)
- **7 types de missiles** différents avec mécaniques uniques

```mermaid
graph LR
    A[Client 1] -->|UDP| S[Serveur<br/>Port 4242]
    B[Client 2] -->|UDP| S
    C[Client 3] -->|UDP| S
    S -->|SHIPS, PLAYER_NAMES| A
    S -->|SHIPS, PLAYER_NAMES| B
    S -->|SHIPS, PLAYER_NAMES| C

    style S fill:#2ecc71,stroke:#27ae60,stroke-width:2px
    style A fill:#3498db,stroke:#2980b9,stroke-width:2px
    style B fill:#3498db,stroke:#2980b9,stroke-width:2px
    style C fill:#3498db,stroke:#2980b9,stroke-width:2px
```

## Architecture

### Architecture globale

```mermaid
graph TB
    subgraph "Client SFML"
        UI[Interface UI<br/>Menus SFML]
        ECS[ECS Manager<br/>EnTT Registry]
        NET_C[Network Client<br/>UDP Socket]
        
        UI --> ECS
        ECS --> NET_C
    end
    
    subgraph "Serveur UDP"
        NET_S[UDP Socket<br/>Port 4242]
        CM[Client Manager<br/>Liste clients]
        MH[Message Handler<br/>Protocole]
        BD[Broadcast<br/>SHIPS, NAMES]
        
        NET_S --> MH
        MH --> CM
        CM --> BD
        BD --> NET_S
    end
    
    NET_C <-->|Messages UDP| NET_S
    
    style UI fill:#e74c3c,stroke:#c0392b
    style ECS fill:#9b59b6,stroke:#8e44ad
    style NET_C fill:#3498db,stroke:#2980b9
    style NET_S fill:#2ecc71,stroke:#27ae60
    style CM fill:#f39c12,stroke:#d68910
    style MH fill:#1abc9c,stroke:#16a085
    style BD fill:#34495e,stroke:#2c3e50
```

### Architecture ECS (Entity Component System)

```mermaid
graph LR
    subgraph "Components"
        POS[Position<br/>x, y]
        SPR[Sprite<br/>texture, frame]
        ANIM[Animation<br/>speed, type]
        VMS[VerticalMovementState<br/>direction, target_frame]
        NET[NetworkId<br/>client_id]
        TAG[Player<br/>tag]
        VEL[Velocity<br/>vx, vy]
    end
    
    subgraph "Systems"
        AS[AnimationSystem<br/>update frames]
        PSAS[PlayerShipAnimationSystem<br/>vertical input]
        RS[RenderSystem<br/>draw sprites]
        MS[MovementSystem<br/>apply velocity]
        SMS[ShopMovementSystem<br/>wave motion]
    end
    
    subgraph "Entities"
        SHIP[Player Ship]
        MISSILE[Missile]
        EXPLOSION[Explosion]
        SHOP[Shop Entity]
    end
    
    SHIP --> POS
    SHIP --> SPR
    SHIP --> VMS
    SHIP --> NET
    SHIP --> TAG
    
    MISSILE --> POS
    MISSILE --> SPR
    MISSILE --> VEL
    MISSILE --> ANIM
    
    PSAS --> VMS
    PSAS --> SPR
    AS --> ANIM
    AS --> SPR
    RS --> POS
    RS --> SPR
    MS --> VEL
    MS --> POS
    
    style POS fill:#3498db
    style SPR fill:#e74c3c
    style ANIM fill:#9b59b6
    style VMS fill:#e67e22
    style NET fill:#f39c12
    style TAG fill:#1abc9c
    style VEL fill:#16a085
    style AS fill:#2ecc71
    style PSAS fill:#27ae60
    style RS fill:#34495e
    style MS fill:#2980b9
    style SMS fill:#8e44ad
```

### Flux réseau

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Serveur
    
    C->>S: Connexion UDP
    S->>C: HELLO
    S->>C: ID:1
    S->>C: PLAYER_COUNT:1
    
    Note over C: Joueur entre son pseudo
    C->>S: SET_NAME:Alice
    S->>C: PLAYER_NAMES:1 Alice

    Note over C,S: SHIPS envoyé uniquement lors connexion/déconnexion

    Note over C: Joueur se déconnecte
    C->>S: DISCONNECT
    S->>C: PLAYER_NAMES:2 Bob
    S->>C: SHIPS updated
```

## Prérequis

### Tous systèmes
- **CMake** 3.16 ou supérieur
- **Compilateur C++17** (GCC 9+, Clang 10+, MSVC 2019+)
- **Git**

### Linux (Ubuntu/Debian)
```bash
sudo apt-get install -y build-essential cmake git \
    libx11-dev libxrandr-dev libxcursor-dev libxi-dev \
    libudev-dev libgl1-mesa-dev libopenal-dev \
    libvorbis-dev libflac-dev
```

### macOS
```bash
brew install cmake
```

### Windows
- Visual Studio 2019+ avec "Desktop development with C++"
- CMake (https://cmake.org/download/)

**Note** : SFML sera automatiquement téléchargé et compilé par CMake.

## Installation

### Compilation rapide

```bash
# Linux/macOS
./build.sh

# Windows
build.bat
```

### Compilation manuelle

```bash
# Créer le dossier de build
mkdir build && cd build

# Configurer le projet
cmake ..

# Compiler
# Linux/macOS
make -j$(nproc)

# Windows
cmake --build . --config Release
```

Les exécutables seront copiés à la racine :
- `r-type_server` (Linux/macOS) ou `r-type_server.exe` (Windows)
- `r-type_client` (Linux/macOS) ou `r-type_client.exe` (Windows)

## Utilisation

### Lancer le serveur

```bash
# Linux/macOS
./r-type_server 4242

# Windows
r-type_server.exe 4242
```

**Paramètres** :
- `<port>` : Port d'écoute UDP (défaut : 4242)

### Lancer le client

```bash
# Linux/macOS
./r-type_client

# Windows
r-type_client.exe
```

**Workflow client** :
1. **Menu Home** : Cliquer sur "Play"
2. **Menu Connexion** : 
   - Entrer un pseudo (optionnel, max 16 caractères)
   - Entrer l'IP du serveur (défaut : 127.0.0.1)
   - Entrer le port (défaut : 4242)
   - Cliquer sur "Connect"
3. **Lobby** : 
   - Visualiser les autres joueurs et leurs vaisseaux animés
   - Sélectionner un chapeau cosmétique dans le shop
   - Marquer comme prêt
4. **Partie (Mode Infini)** :
   - Contrôles : Z/Q/S/D (mouvement), SPACE/A/E/R/F (tirs)
   - Objectif : Survivre le plus longtemps possible
   - Ennemis progressifs : BASIC → FAST → TANK → BOSS1 → BOSS2
   - Power-ups : Shield, Speed, Damage, Health, Nuke
   - Stage basé sur kills (1 stage = 50 ennemis tués)

## Documentation

| Document | Description |
|----------|-------------|
| [BINARY_PROTOCOL.md](Documentation/BINARY_PROTOCOL.md) | Protocole réseau UDP binaire complet |
| [RECENT_FEATURES.md](Documentation/RECENT_FEATURES.md) | ⭐ **Fonctionnalités récentes** (Boss, Power-ups, Chapeaux) |
| [CallBacksSystem.md](Documentation/CallBacksSystem.md) | Système de callbacks réseau et gameplay |
| [ERROR_HANDLER.md](Documentation/ERROR_HANDLER.md) | Gestion des erreurs réseau |
| [Benchmark.md](Documentation/Benchmark.md) | Analyse comparative des technologies |
| [ECS/STRUCTURE.md](Documentation/ECS/STRUCTURE.md) | Architecture ECS et composants |
| [ECS/CREATION_SHIP_DETAILLEE.md](Documentation/ECS/CREATION_SHIP_DETAILLEE.md) | Flux de création d'entités |
| [Windows/BUILD_WINDOWS.md](Documentation/Windows/BUILD_WINDOWS.md) | Guide build Windows |
| [Windows/CROSS_PLATFORM.md](Documentation/Windows/CROSS_PLATFORM.md) | Build multi-plateforme |

### Protocole réseau

Le protocole utilise **UDP** avec **sérialisation binaire** (big-endian) :

**Messages Client → Serveur** :
- `HELLO` (0x01) : Connexion initiale
- `DISCONNECT` (0x06) : Déconnexion
- `SET_NAME` (0x07) : Définir le pseudo
- `INPUT` (0x08) : Inputs clavier (Z, Q, S, D, SPACE, A, E)
- `READY` (0x0C) : Marquer comme prêt
- `CHAT_MESSAGE` (0x0B) : Message de chat

**Messages Serveur → Client** :
- `HELLO` (0x01) : Bienvenue
- `ID` (0x02) : Attribution d'ID unique
- `PLAYER_COUNT` (0x03) : Nombre de joueurs
- `SHIPS` (0x04) : Positions de tous les vaisseaux (30 Hz)
- `PLAYER_NAMES` (0x05) : Liste des pseudos
- `READY_PLAYERS` (0x0D) : États ready des joueurs
- `GAME_START` (0x0E) : Démarrage de partie
- `MISSILE_SPAWN` (0x10) : Apparition de missile
- `MISSILE_DISPAWN` (0x11) : Disparition de missile
- `ENEMY_SPAWN` (0x12) : Apparition d'ennemi
- `ENEMY_UPDATE` (0x13) : Positions ennemis
- `ENEMY_HIT` (0x15) : Ennemi touché
- `PLAYER_HATS` (0x18) : Chapeaux des joueurs
- `GAME_INFO` (0x19) : Info niveau/vague
- `POWERUP_SPAWN` (0x1A) : Apparition power-up
- `NUKE_ACTIVATION` (0x1D) : Activation nuke
- `BOSS_ANIMATION` (0x1E) : Animation boss

Voir [BINARY_PROTOCOL.md](Documentation/BINARY_PROTOCOL.md) pour les détails complets.

## Structure du projet

```
R-type/
├── Server/                    # Code serveur UDP
│   ├── include/
│   │   └── Network/
│   │       ├── ClientManager.hpp      # Gestion clients
│   │       ├── MessageHandler.hpp     # Parseur messages
│   │       └── UdpSocket.hpp          # Socket UDP
│   └── src/
│       ├── main.cpp
│       ├── ServerCore.cpp
│       └── Network/
│           ├── BroadcastData.cpp      # SHIPS, PLAYER_NAMES
│           ├── ClientManager.cpp
│           ├── MessageHandler.cpp
│           └── UdpSocket.cpp
│
├── Client/                    # Code client SFML + ECS
│   ├── include/
│   │   ├── Controller/
│   │   │   └── GameController.hpp     # Orchestrateur principal
│   │   ├── ECS/
│   │   │   ├── Components.hpp         # Position, Sprite, Animation...
│   │   │   ├── Systems.hpp            # AnimationSystem, RenderSystem
│   │   │   ├── ECSManager.hpp         # Manager EnTT
│   │   │   └── EntityFactory.hpp      # Création entités
│   │   ├── Gameplay/
│   │   │   └── Menus/
│   │   │       ├── BaseMenu.hpp       # Classe abstraite menus
│   │   │       ├── HomeMenu.hpp       # Menu principal
│   │   │       ├── ConnectMenu.hpp    # Menu connexion
│   │   │       ├── LobbyMenu.hpp      # Lobby joueurs
│   │   │       └── SettingsMenu.hpp   # Paramètres
│   │   ├── Network/
│   │   │   ├── ManageClient.hpp       # Client UDP
│   │   │   └── ManageData.hpp         # Parseur messages
│   │   └── Elements/
│   │       └── Button.hpp             # Boutons UI
│   └── src/
│       ├── main.cpp
│       ├── Controller/
│       ├── ECS/
│       ├── Gameplay/
│       ├── Network/
│       └── Elements/
│
├── assets/                    # Ressources graphiques/audio
│   ├── background/
│   ├── button/
│   ├── font/
│   ├── sound/
│   └── spaceship/
│
├── External/                  # Dépendances externes
│   └── entt/                  # EnTT 3.13.2 (header-only)
│
├── Documentation/             # Documentation technique
│   ├── PROTOCOL.md            # Protocole réseau
│   ├── CROSS_PLATFORM.md      # Guide cross-platform
│   └── ECS/                   # Docs architecture ECS
│
├── CMakeLists.txt             # Configuration CMake racine
├── build.sh                   # Script build Linux/macOS
├── build.bat                  # Script build Windows
└── README.md                  # Ce fichier
```

## Développement

### Technologies utilisées

| Composant | Technologie | Version |
|-----------|-------------|---------|
| **Graphics** | SFML | 2.6.1 |
| **ECS** | EnTT | 3.13.2 |
| **Network** | UDP (BSD Sockets / Winsock2) | - |
| **Build** | CMake | 3.16+ |
| **Langue** | C++ | 17 |

### Architecture logicielle

**Client** :
- **Pattern MVC** : GameController (controller), Menus (view), ECS (model)
- **ECS pur** : Pas d'héritage, composition via components et tags
- **Callbacks réseau** : `std::function` pour découpler network et game logic
- **Animations types** : Loop, PingPong, OneShot
- **Animation vaisseau** : Système custom basé sur input vertical (5 frames : sheets 1-5)
  - Monte (Z) : frame progresse vers 5
  - Descend (S) : frame progresse vers 1
  - Neutre : frame revient à 3
- **Systèmes ECS** :
  - `AnimationSystem` : Animations génériques (missiles, explosions)
  - `PlayerShipAnimationSystem` : Animation spécifique du vaisseau selon input vertical
  - `RenderSystem` : Affichage avec filtrage par RenderLayer
  - `MovementSystem` : Application de la vélocité
  - `ShopMovementSystem` : Mouvement ondulant du shop dans le lobby

**Serveur** :
- **Multi-thread** : Thread principal pour réception UDP + thread broadcast 30Hz
- **Broadcast régulier** : SHIPS envoyé à 30Hz pour synchroniser positions
- **Gameplay** : Gestion des missiles, collisions, ennemis, système de ready
- **État du jeu** : Lobby → Ready check → Game start → Gameplay
- **Mode Infini** : Spawn progressif d'ennemis avec difficulté croissante
- **Boss multiples** : 
  - Boss1 (spawn 60s) : Protégé par coraux, missiles ciblés
  - Boss2 (spawn 90s) : Patterns complexes (Zigzag, Circle, Spiral)
- **Power-ups** : Shield, Speed, Damage, Health, Nuke
- **Collisions** : Joueur-ennemi, missile-ennemi, missile-missile
- **AI Boss** : Patterns de tir intelligents, mouvement adaptatif

## Auteurs

Projet EPITECH R-Type - 2025

---

**Changelog Version 2.5.0 (13 janvier 2026)** :
- ✨ Système d'effets visuels (explosions boss/nuke)
- 🎮 Mode Infini avec boss multiples (Boss1, Boss2)
- 🎩 Système de chapeaux cosmétiques (11 modèles)
- 📊 Compteur de stage basé sur kills
- 🚀 Nouveaux missiles : Laser (R), Missile chargé (F)
- 🎁 Power-ups : Shield, Speed, Damage, Health, Nuke
- 🐛 Corrections : positionnement chapeaux, explosions boss
- 📡 Nouveaux messages réseau : POWERUP, NUKE, BOSS_ANIMATION

**Références utiles** :
- [SFML Documentation](https://www.sfml-dev.org/documentation/2.6.1/)
- [EnTT Documentation](https://github.com/skypjack/entt/wiki)
- [CMake Documentation](https://cmake.org/documentation/)

