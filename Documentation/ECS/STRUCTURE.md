# Structure ECS Simplifiée

## Organisation des fichiers

### Common (Common/)
- **Components.hpp** : Composants partagés (Position, Velocity, Hitbox, NetworkId, Tags...)
- **Systems/MovementSystem.hpp** : Système de mouvement partagé
- **BinaryProtocol.hpp** : Protocole réseau partagé

### Headers (Client/include/ECS/)
- **Components.hpp** : Composants spécifiques Client (Sprite, Animation, ShopEntity...)
- **Systems.hpp** : Déclaration des systèmes Client (AnimationSystem, RenderSystem...)
- **EntityFactory.hpp** : Déclaration de la factory
- **ECSManager.hpp** : Déclaration du gestionnaire ECS

### Implémentation (Client/src/ECS/)
- **Systems.cpp** : Implémentation des systèmes Client
- **EntityFactory.cpp** : Implémentation de la factory (ex: createPlayerShip)
- **ECSManager.cpp** : Implémentation du gestionnaire ECS

## Composants utilisés

**Common/Components.hpp** : Position, Velocity, Hitbox, NetworkId, Player, Enemy, Missile, IsReady

**Client/include/ECS/Components.hpp** : Sprite, Animation, VerticalMovementState, ShopEntity, RenderLayer

## Systèmes actifs

1. **MovementSystem** : Applique la vélocité à la position
2. **AnimationSystem** : Gère l'animation des sprites (Loop, PingPong, OneShot)
3. **PlayerShipAnimationSystem** : Animation du vaisseau basée sur input vertical
4. **RenderSystem** : Affichage avec filtrage par RenderLayer et noms de joueurs
5. **ShopMovementSystem** : Mouvement du shop dans le lobby

## Entités créées

- **PlayerShip** : Vaisseau joueur avec animation verticale custom
- **Shop** : Entité de shop dans le lobby
- **Missile** : Projectile (3 types avec animations différentes)
- **Explosion** : Effet d'explosion (types 2 et 3)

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
