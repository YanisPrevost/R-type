/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityFactory.cpp
*/

#include "../../include/ECS/EntityFactory.hpp"
#include <string>

entt::entity EntityFactory::createPlayer(entt::registry& registry, int networkId)
{
    entt::entity entity = registry.create();

    registry.emplace<Components::Position>(entity, 100.0f, 100.0f); // Position départ
    registry.emplace<Components::Velocity>(entity, 0.0f, 0.0f);     // Vitesse nulle
    registry.emplace<Components::Hitbox>(entity, 32.0f, 18.0f);     // Taille ship
    registry.emplace<Components::NetworkId>(entity, networkId);     // ID Réseau
    registry.emplace<Components::Name>(entity, "Player" + std::to_string(networkId));
    registry.emplace<Components::Player>(entity); // Tag
    registry.emplace<Components::IsReady>(entity, false);

    return entity;
}

entt::entity EntityFactory::createMissile(entt::registry& registry, int ownerId, float x, float y, Components::M_Type type)
{
    auto missile = registry.create();
    float speed = 0.0f;
    int dmg = 0;

    switch (type) {
        case Components::M_Type::Basic:
            speed = 600.0f;
            dmg = 10;
            break;
        case Components::M_Type::Rocket:
            speed = 600.0f;
            dmg = 30;
            break;
        case Components::M_Type::Heavy:
            speed = 500.0f;
            dmg = 60;
            break;
    }
    registry.emplace<Components::Position>(missile, x, y);
    registry.emplace<Components::Velocity>(missile, speed, 0.0f);
    registry.emplace<Components::Missile_type>(missile, type);
    registry.emplace<Components::Damage>(missile, dmg);
    registry.emplace<Components::Owner>(missile, ownerId);
    registry.emplace<Components::Missile>(missile);

    return missile;
}

entt::entity EntityFactory::createEnemy(entt::registry& registry, int32_t networkId, uint8_t type, float x, float y, float vx, float vy)
{
    auto entity = registry.create();

    // Composants de base
    registry.emplace<Components::Position>(entity, x, y);
    registry.emplace<Components::Velocity>(entity, vx, vy);
    registry.emplace<Components::NetworkId>(entity, networkId);
    registry.emplace<Components::Enemy>(entity);

    // Type d'ennemi
    Components::EnemyType enemyType = static_cast<Components::EnemyType>(type);
    registry.emplace<Components::EnemyTypeComponent>(entity, enemyType);

    // Stats selon le type
    switch (enemyType) {
        case Components::EnemyType::Basic:
            registry.emplace<Components::Health>(entity, 50);      // 50 HP
            registry.emplace<Components::Hitbox>(entity, 21.0f, 24.0f);
            registry.emplace<Components::Damage>(entity, 10);
            break;
        case Components::EnemyType::Fast:
            registry.emplace<Components::Health>(entity, 30);      // 30 HP
            registry.emplace<Components::Hitbox>(entity, 33.0f, 34.0f);
            registry.emplace<Components::Damage>(entity, 15);
            break;
        case Components::EnemyType::Tank:
            registry.emplace<Components::Health>(entity, 150);     // 150 HP
            registry.emplace<Components::Hitbox>(entity, 33.0f, 29.0f);
            registry.emplace<Components::Damage>(entity, 25);
            break;
    }

    return entity;
}
