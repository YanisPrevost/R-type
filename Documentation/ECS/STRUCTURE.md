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

```cpp
// Common/Components.hpp
namespace Components {
    struct Position { float x, y; };
    struct Velocity { float vx, vy; };
    struct Hitbox { float width, height; };
    struct NetworkId { int id; };
    struct Player {}; // Tag
    struct Enemy {}; // Tag
    struct Projectile {}; // Tag
}

// Client/include/ECS/Components.hpp
namespace Components {
    struct Sprite { /* texture, sprite, frames, animation data */ };
    struct Animation { sf::Clock clock; float animation_speed; };
    struct ShopEntity { /* ... */ };
}
```

## Systèmes actifs

1. **MovementSystem** (Common) : Applique la vélocité à la position (Position += Velocity * dt)
2. **AnimationSystem** (Client) : Gère l'animation des sprites (5 frames, 0.1s par frame)
3. **RenderSystem** (Client) : Affiche toutes les entités avec Position + Sprite

## Entités créées

- **Player** : Vaisseau joueur avec animation et couleur basée sur id

## Utilisation dans GameController

```cpp
    // Création
    _ecs_manager.createPlayerShip(client_id, x, y, _ship_texture);

    // Mise à jour
    _ecs_manager.update(dt); // Met à jour AnimationSystem

    // Rendu
    _ecs_manager.render(window); // RenderSystem affiche tout

    // Synchronisation réseau
    _ecs_manager.updatePlayerPosition(client_id, x, y);
    _ecs_manager.removePlayerShip(client_id);
```

## Intégration LobbyMenu

```cpp
    void LobbyMenu::render(sf::RenderWindow& window, entt::registry& registry) {
        window.draw(_bg_sprite);

        // Rendu via ECS
        auto view = registry.view<Components::Position, Components::Sprite>();
        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            auto& sprite_comp = view.get<Components::Sprite>(entity);
            sprite_comp.sprite.setPosition(pos.x, pos.y);
            window.draw(sprite_comp.sprite);
        }

        window.draw(_info_text);
        ...
}
```

## Prochaines étapes possibles

Quand vous aurez besoin d'ajouter d'autres types d'entités :

1. **Ajouter les composants nécessaires** dans `Components.hpp`
2. **Créer les systèmes** dans `Systems.hpp/cpp` (ex: MovementSystem, CollisionSystem)
3. **Ajouter les factory functions** dans `EntityFactory.hpp/cpp` (ex: createEnemyShip, createProjectile)
4. **Exposer dans ECSManager** si besoin de contrôle depuis GameController

Exemple pour ajouter des ennemis :
```cpp
    // Dans include/ECS/Components.hpp
    struct EnemyShip {};

    // Dans EntityFactory.cpp
    entt::entity createEnemyShip(entt::registry& registry, float x, float y, const sf::Texture& texture) {
        auto entity = registry.create();
        registry.emplace<Components::Position>(entity, x, y);
        // ... autres composants
        registry.emplace<Components::EnemyShip>(entity); // Tag
        return entity;
}
```
