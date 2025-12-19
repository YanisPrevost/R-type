# Structure ECS du Projet R-Type

## Vue d'ensemble

Le projet R-Type utilise le pattern ECS (Entity Component System) avec la bibliothèque EnTT pour organiser le code de manière modulaire et performante. Le code est séparé en trois parties :

1. **Common/** : Composants et systèmes partagés entre Client et Serveur
2. **Client/** : ECS spécifique au rendu et à l'affichage
3. **Server/** : ECS spécifique à la logique de jeu, collisions et niveaux

---

## Organisation des fichiers

### Common (Common/)
- **Components.hpp** : Composants partagés (Position, Velocity, Hitbox, NetworkId, Player, Enemy, Missile, Tags...)
- **BinaryProtocol.hpp** : Protocole réseau partagé (voir Documentation/BINARY_PROTOCOL.md)

### Client (Client/include/ECS/ et Client/src/ECS/)
- **Components.hpp** : Composants spécifiques Client (Sprite, Animation, ShopEntity, RenderLayer...)
- **Systems.hpp** : Déclaration des systèmes Client (AnimationSystem, RenderSystem...)
- **EntityFactory.hpp** : Déclaration de la factory
- **ECSManager.hpp** : Déclaration du gestionnaire ECS
- **Systems.cpp** : Implémentation des systèmes Client
- **EntityFactory.cpp** : Implémentation de la factory (ex: createPlayerShip)
- **ECSManager.cpp** : Implémentation du gestionnaire ECS

### Serveur (Server/include/ et Server/src/)
- **ECS/Components.hpp** : Composants serveur (Health, Damage...)
- **ECS/Systems.hpp** : Déclarations des systèmes + types de callbacks (EnemyKilledCallback...)
- **ECS/Systems.cpp** : Implémentation des systèmes serveur
- **Gameplay/ILevel.hpp** : Interface pour les niveaux avec méthodes virtuelles (update, onEnemyKilled...)
- **Gameplay/Levels/** : Implémentations concrètes des niveaux (Level1.cpp avec système de vagues)
- **Gameplay/Collisions.cpp** : Système de détection de collisions avec callbacks

---

## Composants utilisés

### Common (Common/Components.hpp)
- **Position** : Position 2D (float x, y)
- **Velocity** : Vélocité 2D (float vx, vy)
- **Hitbox** : Zone de collision (float width, height)
- **NetworkId** : ID unique pour synchronisation réseau (int32_t id)
- **Player** : Tag indiquant une entité joueur
- **Enemy** : Tag indiquant une entité ennemie (avec type: BASIC, FAST, TANK)
- **Missile** : Tag indiquant un missile (avec type, owner_id)
- **IsReady** : Tag indiquant qu'un joueur est prêt dans le lobby

### Client (Client/include/ECS/Components.hpp)
- **Sprite** : Sprite SFML pour le rendu (sf::Sprite)
- **Animation** : Données d'animation (frame count, speed, mode: Loop/PingPong/OneShot)
- **VerticalMovementState** : État du mouvement vertical (pour animation vaisseau)
- **ShopEntity** : Tag pour l'entité shop dans le lobby
- **RenderLayer** : Priorité d'affichage (BACKGROUND, ENTITY, FOREGROUND, UI)

### Server (Server/include/ECS/Components.hpp)
- **Health** : Points de vie (int32_t current, max)
- **Damage** : Dégâts infligés (int32_t amount)

---

## Systèmes actifs

### Client
1. **MovementSystem** : Applique la vélocité à la position (deltaTime)
2. **AnimationSystem** : Gère l'animation des sprites (Loop, PingPong, OneShot)
3. **PlayerShipAnimationSystem** : Animation du vaisseau basée sur input vertical (Z/S)
4. **RenderSystem** : Affichage avec filtrage par RenderLayer et noms de joueurs
5. **ShopMovementSystem** : Mouvement du shop dans le lobby

### Serveur
1. **MovementSystem** : Applique la vélocité (utilisé pour les missiles et ennemis)
2. **CollisionSystem** : Détection de collisions (joueur-ennemi, missile-ennemi) avec callbacks
3. **EnemySpawnSystem** : Génère les ennemis selon la file d'attente du niveau
4. **LevelSystem** : Gère la logique des niveaux et progression des vagues

---

## Architecture des niveaux (Serveur)

### Interface ILevel (Server/include/Gameplay/ILevel.hpp)

Chaque niveau doit implémenter cette interface :

```cpp
class ILevel {
public:
    virtual void update(entt::registry& registry, float deltaTime, float currentTime) = 0;
    virtual bool isCompleted() const = 0;
    virtual int getEnemyCount() const = 0;
    virtual void onEnemyKilled() = 0;          // Appelé lors de la mort d'un ennemi
    virtual int getCurrentWave() const = 0;     // Retourne le numéro de vague actuel
    virtual int getTotalWaves() const = 0;      // Retourne le nombre total de vagues
};
```

### Level1 : Système de vagues

Level1 implémente un système de 3 vagues progressives :

- **Vague 1** : 3 ennemis BASIC
- **Vague 2** : 5 ennemis (2 BASIC, 2 FAST, 1 TANK)
- **Vague 3** : 7 ennemis (2 BASIC, 3 FAST, 2 TANK)

**Variables de tracking** :
```cpp
int _currentWave = 0;              // Vague actuelle (0 = pas encore commencée)
int _totalWaves = 3;               // Nombre total de vagues
int _enemiesSpawnedInWave = 0;    // Ennemis apparus dans la vague actuelle
int _enemiesKilledInWave = 0;     // Ennemis tués dans la vague actuelle
```

**Méthodes clés** :
- `startWave(int waveNumber, float currentTime)` : Configure la file de spawn pour la vague
- `checkWaveCompleted()` : Vérifie si tous les ennemis de la vague sont morts
- `onEnemyKilled()` : Appelé par le CollisionSystem lors de la mort d'un ennemi

**Progression automatique** :
Lorsque tous les ennemis d'une vague sont morts, la vague suivante démarre automatiquement après un délai de 2 secondes.

---

## Entités créées

### Client (EntityFactory)
- **PlayerShip** : Vaisseau joueur avec animation verticale custom
- **Shop** : Entité de shop dans le lobby
- **Missile** : Projectile (3 types avec animations différentes)
- **Explosion** : Effet d'explosion (types 2 et 3)
- **Enemy** : Entité ennemie (BASIC, FAST, TANK) avec sprite approprié

### Serveur (Création directe via entt::registry)
- **Player** : Entité joueur avec Position, Velocity, Hitbox, NetworkId, Player, Health
- **Enemy** : Entité ennemie avec Position, Velocity, Hitbox, NetworkId, Enemy, Health
- **Missile** : Missile avec Position, Velocity, Hitbox, NetworkId, Missile

---

## Synchronisation réseau

Le serveur envoie des messages au client pour synchroniser l'état du jeu. Voir [BINARY_PROTOCOL.md](../BINARY_PROTOCOL.md) pour les détails.

**Messages principaux** :
- **PLAYER_UPDATE (0x04)** : Positions de tous les joueurs (envoyé chaque frame)
- **ENEMY_SPAWN (0x12)** : Apparition d'un nouvel ennemi
- **ENEMY_UPDATE (0x13)** : Positions de tous les ennemis
- **ENEMY_DESTROY (0x14)** : Destruction d'un ennemi
- **MISSILE_SPAWN (0x10)** : Apparition d'un missile
- **MISSILE_DISPAWN (0x11)** : Disparition d'un missile
- **GAME_INFO (0x19)** : Informations sur le niveau (level, wave, enemies remaining)

**Callbacks réseau** :

Le client définit des callbacks pour réagir aux messages réseau (voir [CallBacksSystem.md](CallBacksSystem.md)) :

```cpp
_controller.setOnEnemySpawn([this](int32_t id, float x, float y, uint8_t type) {
    _ecs_manager.createEnemy(id, x, y, type, _enemy_textures[type]);
});

_controller.setOnGameInfo([this](uint8_t level, uint8_t wave, uint8_t total, int32_t enemies) {
    updateGameInfo(level, wave, total, enemies);
});
```

---

## Utilisation dans GameController

```cpp
    // Création d'entités
    _ecs_manager.createPlayerShip(client_id, x, y, _ship_texture);
    _ecs_manager.createShop(x, y, _shop_texture);
    _ecs_manager.createMissile(id, x, y, type, vx, _missile_texture);
    _ecs_manager.createExplosion(x, y, type, _explosion_texture);

    // Mise à jour (appelé dans GameController::update)
    _ecs_manager.update(dt, window_width, window_height);
    // Appelle : AnimationSystem, MovementSystem, ShopMovementSystem
    
    // Animation du vaisseau joueur (appelé dans handleMovementInput)
    float vertical_input = /* -1.0 (Z), 0.0 (neutre), 1.0 (S) */;
    Systems::PlayerShipAnimationSystem::update(_ecs_manager.getRegistry(), vertical_input);

    // Rendu avec filtrage par layer
    _ecs_manager.render(window, player_names, Components::RenderLayer::LOBBY_ONLY);
    _ecs_manager.render(window, player_names, Components::RenderLayer::GAME_ONLY);

    // Synchronisation réseau
    _ecs_manager.updatePlayerPosition(client_id, x, y);
    _ecs_manager.removePlayerShip(client_id);
    _ecs_manager.removeMissile(missile_id);
    
    // Accès au registry pour opérations avancées
    auto& registry = _ecs_manager.getRegistry();
```

## Intégration LobbyMenu

```cpp
    // Dans GameController::render() pour le lobby
    case LOBBY:
        _lobby_menu->render(_window, _ecs_manager.getRegistry(), _client.getClientId());
        // RenderSystem avec filtrage LOBBY_ONLY (ships + shop)
        _ecs_manager.render(_window, _player_names, Components::RenderLayer::LOBBY_ONLY);
        _debug_hud.update(_fps, _client.getPacketLoss(), _client.getPing());
        _debug_hud.render(_window);
        break;
    
    // Dans GameController::render() pour le jeu
    case GAME_PLAY:
        _game->render(_window);
        // RenderSystem avec filtrage GAME_ONLY (missiles, explosions, ennemis)
        _ecs_manager.render(_window, _player_names, Components::RenderLayer::GAME_ONLY);
        break;
```

## Prochaines étapes possibles

Quand vous aurez besoin d'ajouter d'autres types d'entités :

1. **Ajouter les composants nécessaires** dans `Components.hpp`
2. **Créer les systèmes** dans `Systems.hpp/cpp` (ex: MovementSystem, CollisionSystem)
3. **Ajouter les factory functions** dans `EntityFactory.hpp/cpp` (ex: createEnemyShip, createProjectile)
4. **Exposer dans ECSManager** si besoin de contrôle depuis GameController

Pour ajouter de nouvelles entités, créer les factory functions dans EntityFactory.hpp/cpp et les exposer dans ECSManager si nécessaire.
