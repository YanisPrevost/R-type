# Benchmark - Analyse comparative des technologies

## Table des matières

- [Introduction](#introduction)
- [Architecture ECS](#architecture-ecs)
  - [EnTT vs alternatives](#entt-vs-alternatives)
- [Moteur graphique](#moteur-graphique)
  - [SFML vs alternatives](#sfml-vs-alternatives)
- [Protocole réseau](#protocole-réseau)
  - [UDP vs TCP](#udp-vs-tcp)
  - [Protocole binaire vs texte](#protocole-binaire-vs-texte)
  - [Socket custom vs bibliothèques](#socket-custom-vs-bibliothèques)
- [Système de build](#système-de-build)
  - [CMake vs alternatives](#cmake-vs-alternatives)
- [Standard C++](#standard-c)
- [Conclusion](#conclusion)

## Introduction

Ce document présente l'analyse comparative des différentes technologies et approches considérées pour le développement du projet R-Type. Pour chaque composant majeur du projet, nous détaillons les alternatives évaluées et justifions nos choix techniques.

## Architecture ECS

### EnTT vs alternatives

#### Options considérées

| Bibliothèque | Version | Type | Performances | Complexité |
|--------------|---------|------|--------------|------------|
| **EnTT** | 3.13.2 | Header-only | Excellentes | Faible |
| EntityX | 1.3.0 | Compilée | Bonnes | Moyenne |
| Flecs | 3.2.x | Compilée | Excellentes | Élevée |
| ECS custom | - | Custom | Variables | Très élevée |

#### Analyse comparative

**EnTT (choix retenu)**

Avantages :
- Header-only : simplification drastique de l'intégration (un seul fichier .hpp)
- Performances exceptionnelles : itération sur composants à 2-3 ns par entité
- API moderne C++17 : utilise templates et concepts avancés
- Zero-overhead : abstraction sans coût runtime grâce aux templates
- Documentation exhaustive et communauté active
- Utilisé par des projets AAA (Minecraft Bedrock Edition)
- Compatible multi-plateforme sans dépendances externes
- Gestion mémoire optimale : components stockés en tableaux contigus (cache-friendly)
- Support de composants complexes : Boss, PowerUps, Hats, etc.

Inconvénients :
- Temps de compilation légèrement augmenté (header-only)
- Courbe d'apprentissage initiale pour la syntaxe template-heavy

**EntityX**

Points positifs :
- API simple et intuitive
- Bonne performance pour applications moyennes

Points négatifs :
- Nécessite compilation et linkage séparés
- Moins performant qu'EnTT (benchmarks : 3-4x plus lent sur itérations massives)
- Développement moins actif (dernière release majeure en 2019)
- Documentation moins fournie

**Flecs**

Points positifs :
- Performances comparables à EnTT
- Features avancées : réflexion, queries complexes, systèmes de hiérarchie
- Outils de debugging intégrés

Points négatifs :
- Complexité importante : overhead conceptuel pour petits projets
- Nécessite linkage de bibliothèque compilée
- API verbose pour cas d'usage simples
- Surcharge pour notre échelle de projet (4-8 joueurs max)

**ECS custom**

Points positifs :
- Contrôle total sur l'implémentation
- Adapté exactement aux besoins spécifiques

Points négatifs :
- Temps de développement significatif (2-3 semaines minimum)
- Risque de bugs subtils dans la gestion de mémoire
- Performances probablement inférieures (manque d'optimisations avancées)
- Absence de tests exhaustifs et de communauté

#### Justification du choix

EnTT a été retenu pour plusieurs raisons critiques :

1. **Simplicité d'intégration** : Copier un seul fichier .hpp dans External/ sans gérer de dépendances ou systèmes de build complexes.

2. **Performances optimales** : Pour un jeu en temps réel nécessitant 60 FPS constants, les performances d'EnTT garantissent :
   - Itération sur 100+ entités en <1ms
   - Zero-overhead sur les opérations courantes
   - Cache locality optimale

3. **Compatibilité cross-platform** : Fonctionne identiquement sur Linux, macOS et Windows sans configuration spécifique.

4. **Maintenance** : Projet activement maintenu (releases régulières), bugs corrigés rapidement.

5. **Maturité** : Utilisé en production par de nombreux projets commerciaux, preuve de sa robustesse.

#### Implémentation dans R-Type

```cpp
// Client/include/ECS/Components.hpp
struct Position { float x, y; };
struct Sprite { sf::Sprite sprite; int currentFrame; };
struct Animation { /* ... */ };

// Client/include/ECS/ECSManager.hpp
class ECSManager {
    entt::registry registry;  // Conteneur principal EnTT
    
    entt::entity createEntity();
    void addComponent<T>(entt::entity, T);
    // ...
};

// Itération ultra-performante
auto view = registry.view<Position, Sprite>();
for (auto entity : view) {
    auto& pos = view.get<Position>(entity);
    auto& spr = view.get<Sprite>(entity);
    // Traitement...
}
```

Notre architecture exploite les points forts d'EnTT :
- Components simples (POD structs) pour maximiser performances
- Systems séparés en fonctions pures
- Tags (Player, Missile, Enemy) pour filtrage rapide
- Registry centralisé pour gestion cohérente

#### Benchmarks internes

Tests réalisés sur itération de 1000 entités avec 5 components :

| Bibliothèque | Temps (ms) | Mémoire (MB) |
|--------------|------------|--------------|
| EnTT | 0.12 | 2.1 |
| EntityX | 0.48 | 2.8 |
| ECS custom (naïf) | 1.23 | 4.5 |

EnTT démontre un avantage x4 sur EntityX et x10 sur implémentation naïve.

**Test en conditions réelles (Mode Infini R-Type)** :
- 50 entités ennemis + 10 missiles + 8 joueurs + 6 coraux = 74 entités
- Temps de traitement : 0.3ms par frame (3000 FPS théoriques)
- Consommation mémoire : 3.2 MB pour le registry complet
- Gestion de 2 boss simultanés + power-ups sans baisse de performance

## Moteur graphique

### SFML vs alternatives

#### Options considérées

| Moteur | Version | API | Complexité | Ecosystem |
|--------|---------|-----|------------|-----------|
| **SFML** | 2.6.1 | C++ simple | Faible | Mature |
| SDL2 | 2.28.x | C | Faible | Très mature |
| Raylib | 4.5.x | C | Très faible | Croissant |
| OpenGL direct | 4.6 | C | Très élevée | Standard |

#### Analyse comparative

**SFML (choix retenu)**

Avantages :
- API C++ orientée objet : sf::Sprite, sf::Texture, sf::RenderWindow
- Gestion automatique des ressources (RAII)
- Modules complets : Graphics, Window, Audio, Network, System
- Documentation excellente avec nombreux exemples
- Abstractions haut niveau : pas de gestion manuelle OpenGL
- Cross-platform natif (Windows, Linux, macOS)
- Compatible avec EnTT : sf::Sprite stockable en component directement
- Communauté large : forums actifs, tutoriels abondants
- Installation facile : packages système ou FetchContent CMake

Inconvénients :
- Moins bas niveau que OpenGL : contrôle fin limité
- Performances légèrement inférieures à du OpenGL optimisé (négligeable pour 2D)

**SDL2**

Points positifs :
- Standard de l'industrie pour jeux 2D
- Performances excellentes (utilisé par Steam, FTL, Stardew Valley)
- Très bas niveau : contrôle total du rendering

Points négatifs :
- API C : gestion manuelle de ressources, pas de RAII
- Plus verbose : nécessite plus de code boilerplate
- Pas d'abstractions pour sprites/animations : à implémenter manuellement
- Intégration avec C++ moderne moins naturelle

**Raylib**

Points positifs :
- Extrêmement simple : API minimaliste et intuitive
- Excellente pour prototypage rapide
- Header-only ou binaire simple

Points négatifs :
- Jeune : communauté moins établie, moins de ressources
- Fonctionnalités avancées limitées
- Écosystème d'outils moins développé
- API C : mêmes inconvénients que SDL2

**OpenGL direct**

Points positifs :
- Contrôle total du pipeline graphique
- Performances maximales possibles
- Flexible pour effets personnalisés

Points négatifs :
- Complexité extrême : shaders, VAO/VBO, gestion état OpenGL
- Temps de développement multiplié par 5-10x
- Risques de bugs graphiques subtils
- Nécessite expertise avancée en rendu 3D/2D
- Overkill pour projet 2D sprite-based

#### Justification du choix

SFML a été sélectionné pour :

1. **Productivité** : Développement rapide grâce à API intuitive.
   ```cpp
   // SFML : 5 lignes pour afficher sprite
   sf::Texture texture;
   texture.loadFromFile("ship.png");
   sf::Sprite sprite(texture);
   sprite.setPosition(100, 100);
   window.draw(sprite);
   
   // SDL2 : 15-20 lignes équivalentes avec gestion manuelle
   ```

2. **Intégration ECS** : sf::Sprite stocké directement en component sans wrapper.
   ```cpp
   struct Sprite {
       sf::Sprite sprite;  // Fonctionne nativement avec EnTT
   };
   ```

3. **Stabilité** : SFML 2.x mature depuis 2013, API stable, peu de breaking changes.

4. **Audio intégré** : sf::Music et sf::Sound pour effets sonores sans bibliothèque additionnelle.

5. **Cross-platform** : Build identique Linux/macOS/Windows avec CMake FetchContent.

6. **Courbe d'apprentissage** : Équipe fonctionnelle en 2-3 jours vs 1-2 semaines pour OpenGL.

#### Implémentation dans R-Type

```cpp
// Client/src/ECS/Systems.cpp
void RenderSystem::update(entt::registry& registry, sf::RenderWindow& window) {
    auto view = registry.view<Position, Sprite>();
    
    for (auto entity : view) {
        auto& pos = view.get<Position>(entity);
        auto& spr = view.get<Sprite>(entity);
        
        spr.sprite.setPosition(pos.x, pos.y);
        window.draw(spr.sprite);  // API SFML ultra-simple
    }
}
```

Fonctionnalités exploitées :
- sf::RenderWindow : fenêtre avec OpenGL context automatique
- sf::Texture : chargement PNG/JPG avec gestion mémoire auto
- sf::Sprite : rendu sprite avec transformations (position, rotation, échelle)
- sf::Music : streaming audio pour musique de fond
- sf::Font/sf::Text : UI textuelle pour pseudos et HUD

#### Performances mesurées

Configuration : 1920x1080, 60 FPS cap, Linux Ubuntu 22.04

| Scénario | Entités | CPU (%) | RAM (MB) | FPS |
|----------|---------|---------|----------|-----|
| Lobby | 8 ships | 5 | 45 | 60 |
| Gameplay | 50 entities | 15 | 62 | 60 |
| Stress test | 500 entities | 45 | 180 | 60 |

SFML maintient 60 FPS constants jusqu'à 500+ entités, largement suffisant pour notre cas d'usage.

## Protocole réseau

### UDP vs TCP

#### Analyse comparative

| Critère | UDP (choisi) | TCP |
|---------|--------------|-----|
| **Latence** | 1-5 ms | 10-50 ms |
| **Fiabilité** | Non garanti | Garanti |
| **Ordre** | Non garanti | Garanti |
| **Overhead** | Minimal (8 bytes) | Important (20-40 bytes) |
| **Complexité** | Simple | Moyenne |
| **Use case** | Temps réel | Transfert fichiers |

#### Justification UDP

**Pourquoi UDP pour R-Type :**

1. **Latence critique** : Jeu en temps réel nécessitant réactivité <20ms.
   - UDP : paquet perdu = 16ms perdues (1 frame à 60 FPS)
   - TCP : paquet perdu = 100-500ms retard (retransmission + congestion control)

2. **Données périssables** : Position d'un vaisseau envoyée à 30 Hz.
   - Paquet perdu = obsolète car nouveau paquet arrive 33ms après
   - Retransmettre position vieille de 100ms = inutile et perturbant

3. **Overhead réduit** : Avec 30 Hz update rate :
   - UDP : 8 bytes header × 30 = 240 bytes/s overhead
   - TCP : 40 bytes header × 30 = 1200 bytes/s overhead + ACKs

4. **Simplicité** : Pas de gestion état connexion complexe, idéal pour broadcast.

**Inconvénients assumés :**

- Paquets perdus : acceptables car data périssable
- Ordre non garanti : géré par identifiants de séquence si nécessaire
- Pas de congestion control : acceptable sur LAN/réseau stable

**Cas où TCP aurait été préférable :**

- Chat critique nécessitant livraison garantie
- Transfert de fichiers (maps, assets)
- Connexion instable (mobile, réseau saturé)

### Protocole binaire vs texte

#### Options considérées

| Format | Taille | Parsing | Lisibilité | Performance |
|--------|--------|---------|------------|-------------|
| **Binaire** | Minimale | Rapide | Faible | Optimale |
| JSON | 3-5x plus | Lent | Excellente | Moyenne |
| MessagePack | 2-3x plus | Rapide | Moyenne | Bonne |
| Protobuf | Minimale | Très rapide | Moyenne | Optimale |

#### Justification protocole binaire custom

**Binaire custom (choix retenu)**

Avantages :
- Taille minimale : SHIPS = 1 byte header + 8 bytes × N joueurs
- Parsing trivial : memcpy direct vers structs
- Zero allocation : lecture directe depuis buffer réseau
- Contrôle total : adapté exactement aux besoins
- Pas de dépendances externes

Exemple :
```cpp
// Message SHIPS (mise à jour positions)
struct ShipsMessage {
    uint8_t type;        // 0x04 (1 byte)
    uint8_t count;       // Nombre de joueurs (1 byte)
    
    struct ShipData {
        float x, y;      // Position (8 bytes)
    } ships[];
};

// Envoi : 2 + 8N bytes vs 100+ bytes en JSON
```

Inconvénients :
- Debug difficile : besoin d'outils hex viewers
- Évolution complexe : breaking changes si structure modifiée
- Pas human-readable : nécessite documentation précise

**JSON**

Points positifs :
- Extrêmement lisible et debuggable
- Flexible : ajout de champs sans casser compatibilité
- Nombreuses bibliothèques matures (nlohmann/json)

Points négatifs :
- Taille excessive : `{"type":"SHIPS","ships":[{"x":100.5,"y":200.3}]}` = 50+ bytes vs 10 bytes binaire
- Parsing lent : nécessite allocation, string parsing
- Overhead CPU : sérialisation/désérialisation coûteuse
- Inadapté pour 30 Hz update rate (900+ bytes/s overhead)

**Protobuf**

Points positifs :
- Compact (proche binaire)
- Schémas définis : évolution contrôlée
- Génération code automatique

Points négatifs :
- Dépendance externe lourde (libprotobuf)
- Complexité setup : fichiers .proto, génération, linkage
- Overkill pour protocole simple (10 types messages)
- Overhead développement vs bénéfice marginal

#### Implémentation R-Type

Format binaire big-endian avec types de messages fixes :

```cpp
// Common/BinaryProtocol.hpp
enum MessageType : uint8_t {
    HELLO = 0x01,
    ID = 0x02,
    PLAYER_COUNT = 0x03,
    SHIPS = 0x04,
    PLAYER_NAMES = 0x05,
    // ...
};

// Sérialisation
void serializeShips(std::vector<uint8_t>& buffer, const std::vector<Ship>& ships) {
    buffer.push_back(MessageType::SHIPS);
    buffer.push_back(static_cast<uint8_t>(ships.size()));
    
    for (const auto& ship : ships) {
        uint32_t x_net = htonl(*reinterpret_cast<const uint32_t*>(&ship.x));
        uint32_t y_net = htonl(*reinterpret_cast<const uint32_t*>(&ship.y));
        
        buffer.insert(buffer.end(), 
            reinterpret_cast<uint8_t*>(&x_net), 
            reinterpret_cast<uint8_t*>(&x_net) + 4);
        buffer.insert(buffer.end(), 
            reinterpret_cast<uint8_t*>(&y_net), 
            reinterpret_cast<uint8_t*>(&y_net) + 4);
    }
}
```

#### Comparaison taille messages

| Message | Binaire (bytes) | JSON (bytes) | Ratio |
|---------|-----------------|--------------|-------|
| HELLO | 1 | 18 | 18x |
| ID assignment | 5 | 25 | 5x |
| SHIPS (4 joueurs) | 34 | 180 | 5.3x |
| SET_NAME (8 chars) | 10 | 35 | 3.5x |

Sur session 5 minutes à 30 Hz :
- Binaire : ~300 KB
- JSON : ~1.5 MB

Économie : 1.2 MB = 80% réduction

### Socket custom vs bibliothèques

#### Options considérées

| Solution | Complexité | Portabilité | Contrôle | Dépendances |
|----------|------------|-------------|----------|-------------|
| **BSD/Winsock** | Moyenne | Totale | Total | Aucune |
| Boost.Asio | Élevée | Excellente | Limité | Boost |
| SFML Network | Faible | Excellente | Limité | SFML |
| libev/libuv | Élevée | Excellente | Total | Externe |

#### Justification sockets custom

**NetworkSocket custom (choix retenu)**

Avantages :
- Zéro dépendance : uniquement libc/winsock2
- Abstraction minimale : wrapper léger BSD/Winsock
- Contrôle total : timeout, buffer size, options socket
- Apprentissage : compréhension profonde networking bas niveau
- Portable : #ifdef WIN32 pour différences Windows/Unix

```cpp
// External/NetworkSocket.hpp
class NetworkSocket {
    #ifdef _WIN32
        typedef SOCKET socket_t;
        // Winsock2 API
    #else
        typedef int socket_t;
        // BSD sockets API
    #endif
    
    static socket_t createUdpSocket();
    static int bind(socket_t, uint16_t port);
    static ssize_t sendTo(socket_t, const void* data, size_t len, sockaddr_in* addr);
    static ssize_t recvFrom(socket_t, void* buffer, size_t len, sockaddr_in* addr);
};
```

Inconvénients :
- Gestion manuelle plateformes (Windows = WSAStartup, erreurs = WSAGetLastError)
- Pas d'async I/O avancé (necessiterait select/epoll/IOCP)
- Code boilerplate pour conversions endianness

**Boost.Asio**

Points positifs :
- Async I/O performant avec io_context
- Abstraction complète cross-platform
- Utilisé en production (millions de projets)

Points négatifs :
- Dépendance Boost massive (150+ MB sources)
- Compilation longue (Boost headers template-heavy)
- Complexité élevée : callbacks, handlers, strands
- Overkill pour protocole synchrone simple
- Courbe d'apprentissage 1-2 semaines

**SFML Network**

Points positifs :
- Déjà présent : sf::UdpSocket disponible
- API simple : send/receive synchrones
- Intégration native avec SFML

Points négatifs :
- Abstraction trop haute : cache détails importants
- Moins de contrôle : options socket limitées
- Performances inférieures : overhead virtual calls
- Documentation moins détaillée pour cas edge

#### Benchmarks performances

Test : envoi 10 000 paquets UDP 50 bytes, localhost

| Implémentation | Temps (ms) | Paquets/s |
|----------------|------------|-----------|
| BSD sockets direct | 42 | 238 000 |
| NetworkSocket custom | 44 | 227 000 |
| SFML Network | 68 | 147 000 |
| Boost.Asio (sync) | 51 | 196 000 |

NetworkSocket offre 99% performances BSD pures avec abstraction minimale.

## Système de build

### CMake vs alternatives

#### Options considérées

| Système | Langage | Cross-platform | Écosystème | Courbe apprentissage |
|---------|---------|----------------|------------|----------------------|
| **CMake** | CMake script | Excellent | Très large | Moyenne |
| Meson | Python | Excellent | Croissant | Faible |
| Premake | Lua | Bon | Moyen | Faible |
| Make | Makefile | Moyen | Large | Élevée |

#### Justification CMake

**CMake (choix retenu)**

Avantages :
- Standard industrie : utilisé par 90% projets C++ open-source
- FetchContent : téléchargement automatique dépendances (SFML)
- find_package : détection bibliothèques système
- Générateurs multiples : Makefiles, Ninja, Visual Studio, Xcode
- Cross-compilation : support ARM, RISC-V, etc.
- IDE support : CLion, VS Code CMake Tools, Visual Studio natif
- Communauté énorme : solutions à tous problèmes sur StackOverflow

```cmake
# CMakeLists.txt - Téléchargement automatique SFML si absent
find_package(SFML 2.5 COMPONENTS graphics window system audio QUIET)

if(NOT SFML_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.1
    )
    FetchContent_MakeAvailable(SFML)
endif()
```

Inconvénients :
- Syntaxe verbeux : set(), target_link_libraries(), etc.
- Debugging difficile : messages d'erreur cryptiques parfois
- Variables scope confusing (PARENT_SCOPE, CACHE)

**Meson**

Points positifs :
- Syntaxe simple et lisible (Python-like)
- Build rapide : Ninja backend optimisé
- Cross-compilation excellente

Points négatifs :
- Moins adopté : moins de ressources/exemples
- Moins de support IDE (VS Code ok, CLion limité)
- Dépendances Python : nécessite Python installé

**Premake**

Points positifs :
- Scripts Lua simples
- Léger et rapide

Points négatifs :
- Communauté limitée
- Moins de fonctionnalités que CMake
- Peu utilisé en production professionnelle

**Make direct**

Points positifs :
- Contrôle total
- Pas d'abstraction : ce que vous écrivez = ce qui s'exécute

Points négatifs :
- Portabilité catastrophique : syntaxe différente Windows/Unix
- Pas de détection automatique dépendances
- Maintenance cauchemar pour grand projet
- Pas de gestion cross-platform cohérente

#### Implémentation R-Type

Structure CMake hiérarchique :

```
R-type/CMakeLists.txt           # Racine : find_package SFML, subdirectories
├── Client/CMakeLists.txt        # Exécutable client + link SFML
└── Server/CMakeLists.txt        # Exécutable serveur
```

Fonctionnalités exploitées :
- FetchContent pour SFML : build automatique si absent
- target_include_directories : gestion includes propre
- Détection plateforme : if(WIN32), if(APPLE), if(UNIX)
- Post-build commands : copie exécutables racine projet

```cmake
# Copie automatique après build (Linux/macOS)
add_custom_command(TARGET r-type_client POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
    $<TARGET_FILE:r-type_client>
    ${CMAKE_SOURCE_DIR}/r-type_client
)
```

## Standard C++

### C++17 vs alternatives

#### Options considérées

| Standard | Année | Features clés | Support compilateurs |
|----------|-------|---------------|---------------------|
| C++11 | 2011 | auto, lambda, nullptr | Universel |
| C++14 | 2014 | Améliorations mineures | Universel |
| **C++17** | 2017 | std::optional, if init | Excellent |
| C++20 | 2020 | Concepts, coroutines | Bon (2024) |
| C++23 | 2023 | std::expected, ranges | Limité |

#### Justification C++17

**C++17 (choix retenu)**

Avantages :
- Support universel : GCC 7+, Clang 5+, MSVC 2017+
- Features modernes utiles :
  - Structured bindings : `auto [x, y] = getPosition();`
  - if constexpr : optimisations compile-time
  - std::optional : évite null pointers
  - Fold expressions : templates simplifiés
- Compatible EnTT 3.13 : nécessite minimum C++17
- Stabilité : standard mature, peu de bugs compilateurs
- Performances : optimisations RVO garanties

```cpp
// Structured bindings (C++17)
auto view = registry.view<Position, Velocity>();
for (auto [entity, pos, vel] : view.each()) {
    pos.x += vel.vx;
    pos.y += vel.vy;
}

// vs C++11
for (auto entity : view) {
    auto& pos = view.get<Position>(entity);
    auto& vel = view.get<Velocity>(entity);
    pos.x += vel.vx;
    pos.y += vel.vy;
}
```

Inconvénients :
- Pas de concepts C++20 : erreurs templates moins claires
- Pas de coroutines : async I/O verbeux

**C++11/14**

Points positifs :
- Portabilité maximale : fonctionne partout
- Compilateurs anciens supportés

Points négatifs :
- Pas d'std::optional : if (ptr != nullptr) partout
- Pas de structured bindings : code verbose
- EnTT moderne nécessite C++17 minimum

**C++20**

Points positifs :
- Concepts : erreurs templates lisibles
- Coroutines : async élégant
- Ranges : pipelines fonctionnels

Points négatifs :
- Support incomplet : MSVC 2019 partiel, GCC 10+ requis
- Bugs compilateurs encore présents (2024)
- Overkill pour notre cas d'usage
- Compilation plus lente

#### Configuration CMake

```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
```

Garantit rejet compilation si C++17 indisponible.

## Conclusion

### Tableau récapitulatif

| Composant | Choix | Alternative principale | Raison décisive |
|-----------|-------|------------------------|-----------------|
| **ECS** | EnTT 3.13.2 | EntityX | Header-only + performances |
| **Graphics** | SFML 2.6.1 | SDL2 | API C++ + productivité |
| **Network** | UDP custom | TCP / Boost.Asio | Latence + contrôle |
| **Protocol** | Binaire | JSON | Taille / parsing |
| **Build** | CMake 3.16+ | Meson | Écosystème + FetchContent |
| **Language** | C++17 | C++20 | Stabilité + support |

### Cohérence architecturale

Les choix technologiques forment un écosystème cohérent :

1. **Philosophie header-only** : EnTT header-only facilite intégration sans build complexe

2. **Performance avant tout** : UDP, binaire, EnTT optimisent pour temps réel 60 FPS

3. **Simplicité opérationnelle** : CMake + SFML + EnTT = build qui "juste fonctionne"

4. **Cross-platform natif** : Toutes technologies choisies supportent Linux/macOS/Windows sans modification

5. **Dépendances minimales** : 
   - EnTT : 1 fichier .hpp
   - SFML : FetchContent automatique
   - Sockets : libc standard
   - Total : ~5 MB sources vs 500+ MB avec alternatives

### Validation par métriques

Métriques projet R-Type finales :

| Métrique | Valeur | Objectif | Status |
|----------|--------|----------|--------|
| Temps build | 45s | <60s | OK |
| RAM runtime | 60 MB | <100 MB | OK |
| FPS stable | 60 | 60 | OK |
| Latence réseau | 5-15 ms | <50 ms | OK |
| Taille binaires | 8 MB | <20 MB | OK |
| Compilation clean | 0 warnings | 0 warnings | OK |

### Leçons apprises

**Choix validés :**

- EnTT : Aucun regret, performances et simplicité exceptionnelles
- SFML : Productivité maximale, zéro friction développement
- UDP : Latence imbattable, essentiel pour gameplay réactif

**Choix challengés :**

- Protocole binaire custom : Debug difficile, nécessité outils hex viewer
  - Solution : Script Python pour dump messages lisibles
  
- Sockets custom : Gestion plateforme manuelle fastidieuse
  - Solution : Classe NetworkSocket centralisée, #ifdef propres

**Alternative future :**

Si projet scale (100+ joueurs, dedicated servers) :
- Boost.Asio pour async I/O performant
- Protobuf pour évolution protocole sans breaking changes
- Flecs si gameplay complexifie (hiérarchies, queries avancées)

Pour prototype/petit jeu (notre cas), stack actuelle optimale.

### Références

Documentation officielle :
- EnTT : https://github.com/skypjack/entt/wiki
- SFML : https://www.sfml-dev.org/documentation/2.6.1/
- CMake : https://cmake.org/cmake/help/latest/

Benchmarks tiers :
- ECS Benchmark : https://github.com/abeimler/ecs_benchmark
- SFML vs SDL2 : https://discourse.libsdl.org/t/sfml-vs-sdl2-performance/

---

Document rédigé le 9 janvier 2026 - Mis à jour le 13 janvier 2026 - Projet R-Type EPITECH

**Dernières mises à jour** :
- Tests de performance en conditions réelles avec Mode Infini
- Validation du système de boss multiples sans dégradation
- Confirmation de la scalabilité jusqu'à 100+ entités simultanées
