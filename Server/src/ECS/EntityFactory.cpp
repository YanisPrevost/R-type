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

entt::entity EntityFactory::createEnemy(entt::registry& registry, int networkId, float x, float y, Components::EnemyType type)
{
    auto enemy = registry.create();

    // Composants de base
    registry.emplace<Components::Position>(enemy, x, y);
    registry.emplace<Components::Velocity>(enemy, 0.0f, 0.0f);
    registry.emplace<Components::NetworkId>(enemy, networkId);
    registry.emplace<Components::Enemy_Type>(enemy, type);
    registry.emplace<Components::Enemy>(enemy);

    float hitboxWidth = 33.0f;
    float hitboxHeight;
    int health = 100;
    switch (type) {
        case Components::EnemyType::BASIC:
            health = 50;
            hitboxWidth = 21.0f;
            hitboxHeight = 24.0f;
            break;
        case Components::EnemyType::SMALL:
            health = 75;
            hitboxHeight = 34.0f;
            break;
        case Components::EnemyType::MEDIUM:
            health = 100;
            hitboxHeight = 29.0f;
            break;
    }
    registry.emplace<Components::Hitbox>(enemy, hitboxWidth, hitboxHeight);
    registry.emplace<Components::Health>(enemy, health);
    registry.emplace<Components::AIPattern>(enemy);

    return enemy;
}
