/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityFactory.cpp
*/

#include "../../include/ECS/EntityFactory.hpp"
#include "../../include/ServerConfig.hpp"
#include <string>
#include <iostream>

entt::entity EntityFactory::createPlayer(entt::registry& registry, int networkId)
{
    entt::entity entity = registry.create();

    registry.emplace<Components::Position>(entity, 100.0f, 100.0f);
    registry.emplace<Components::Velocity>(entity, 0.0f, 0.0f);
    registry.emplace<Components::Hitbox>(entity, 66.0f, 36.0f, -33.0f, -18.0f);     // Taille ship (33x18 * 2), centré
    registry.emplace<Components::NetworkId>(entity, networkId);
    registry.emplace<Components::Name>(entity, "Player" + std::to_string(networkId));
    registry.emplace<Components::Player>(entity); // Tag
    registry.emplace<Components::IsReady>(entity, false);
    registry.emplace<Components::Health>(entity, ServerConfig::INITIAL_PLAYER_HEALTH);
    registry.emplace<Components::HatData>(entity, 0);

    return entity;
}

entt::entity EntityFactory::createMissile(entt::registry& registry, int ownerId, float x, float y, Components::M_Type type)
{
    auto missile = registry.create();
    float speed = 0.0f;
    int dmg = 0;

    switch (type) {
        case Components::M_Type::Basic:
            speed = 1700.0f;
            dmg = 20;
            registry.emplace<Components::Hitbox>(missile, 32.0f, 12.0f, -16.0f, -6.0f); // 16x6 * 2, centré
            break;
        case Components::M_Type::Rocket:
            speed = 1000.0f;
            dmg = 60;
            registry.emplace<Components::Hitbox>(missile, 60.0f, 18.0f, -30.0f, -9.0f); // 20x6 * 3, centré
            break;
        case Components::M_Type::Heavy:
            speed = 1150.0f;
            dmg = 100;
            registry.emplace<Components::Hitbox>(missile, 32.0f, 24.0f, -16.0f, -12.0f); // 16x12 * 2, centré
            break;
        case Components::M_Type::BossMissile:
            speed = 600.0f;
            dmg = 120;
            registry.emplace<Components::Hitbox>(missile, 92.0f, 96.0f, -46.0f, -48.0f); // 23x24 * 4, centré
            break;
        case Components::M_Type::Laser:
            speed = 0.0f;
            dmg = 70;
            // Laser : origine à gauche, centré verticalement
            registry.emplace<Components::Hitbox>(missile, 1920.0f, 6.0f, 0.0f, -3.0f);
            break;
        case Components::M_Type::Boss2Missile:
            speed = 700.0f;
            dmg = 500;
            // Hitbox centrée : offset = -(largeur/2, hauteur/2) pour correspondre au sprite centré côté client
            registry.emplace<Components::Hitbox>(missile, 288.0f, 56.0f, -144.0f, -28.0f); // 96*3 x 8*7, centré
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

entt::entity EntityFactory::createEnemy(entt::registry& registry, int32_t networkId, uint8_t type, float x, float y, float vx, float vy, Components::CoralOrientation coralOrientation)
{
    auto entity = registry.create();

    // Composants de base
    registry.emplace<Components::Position>(entity, x, y);
    registry.emplace<Components::Velocity>(entity, vx, vy);
    registry.emplace<Components::NetworkId>(entity, networkId);
    registry.emplace<Components::Enemy>(entity);

    Components::EnemyType enemyType = static_cast<Components::EnemyType>(type);
    registry.emplace<Components::EnemyTypeComponent>(entity, enemyType);

    switch (enemyType) {
        case Components::EnemyType::Basic:
            registry.emplace<Components::Health>(entity, 20);
            registry.emplace<Components::Hitbox>(entity, 52.5f, 60.0f, -26.25f, -30.0f); // 21x24 * 2.5, centré
            registry.emplace<Components::Shooter>(entity, 2.0f, Components::M_Type::Basic);
            break;
        case Components::EnemyType::Fast:
            registry.emplace<Components::Health>(entity, 60);
            registry.emplace<Components::Hitbox>(entity, 82.5f, 85.0f, -41.25f, -42.5f); // 33x34 * 2.5, centré
            registry.emplace<Components::Shooter>(entity, 2.5f, Components::M_Type::Rocket);
            break;
        case Components::EnemyType::Tank:
            registry.emplace<Components::Health>(entity, 100);
            registry.emplace<Components::Hitbox>(entity, 82.5f, 72.5f, -41.25f, -36.25f); // 33x29 * 2.5, centré
            registry.emplace<Components::Damage>(entity, 25);
            registry.emplace<Components::Shooter>(entity, 3.0f, Components::M_Type::Heavy);
            break;
        case Components::EnemyType::ToxicCoral:
            registry.emplace<Components::Health>(entity, 400);
            registry.emplace<Components::Hitbox>(entity, 310.0f, 120.0f, -155.0f, -60.0f); // 62x24 * 5.0 scale, centré
            registry.emplace<Components::Damage>(entity, 70);
            registry.emplace<Components::CoralOrientationComponent>(entity, coralOrientation);
            break;
        case Components::EnemyType::Boss:
            registry.emplace<Components::Health>(entity, 500);
            // Boss : hitbox centrée sur le sprite (155x204 * 2.5 = 387.5x510)
            registry.emplace<Components::Hitbox>(entity, 90.0f, 90.0f, -45.0f, -45.0f); // Hitbox centrée sur le boss
            registry.emplace<Components::Damage>(entity, 100);
            registry.emplace<Components::Shooter>(entity, 4.0f, Components::M_Type::BossMissile);
            registry.emplace<Components::BossSpawnProtection>(entity, 0.0f, 5.0f);
            break;
        case Components::EnemyType::Boss2:
            registry.emplace<Components::Health>(entity, 800);
            registry.emplace<Components::Hitbox>(entity, 384.0f, 384.0f, -192.0f, -192.0f); // 64x64 x6, centré
            registry.emplace<Components::Damage>(entity, 150);
            registry.emplace<Components::Shooter>(entity, 2.0f, Components::M_Type::Boss2Missile);
            break;
    }
    return entity;
}

entt::entity EntityFactory::createPowerUp(entt::registry& registry, int32_t networkId, Components::PowerUpType type, float x, float y)
{
    auto entity = registry.create();

    registry.emplace<Components::Position>(entity, x, y);
    registry.emplace<Components::NetworkId>(entity, networkId);
    registry.emplace<Components::PowerUpTypeComponent>(entity, type);
    registry.emplace<Components::PowerUp>(entity);

    float lifetime = 8.0f; // Par défaut
    switch (type) {
        case Components::PowerUpType::Heart:
            lifetime = 8.0f;
            registry.emplace<Components::Hitbox>(entity, 40.0f, 40.0f, -20.0f, -20.0f); // 20x20 * 2, centré
            break;
        case Components::PowerUpType::InstantKill:
            lifetime = 5.0f;
            registry.emplace<Components::Hitbox>(entity, 51.0f, 42.0f, -25.5f, -21.0f); // 17x14 * 3, centré
            break;
        case Components::PowerUpType::Nuke:
            lifetime = 3.0f;
            registry.emplace<Components::Hitbox>(entity, 51.0f, 24.0f, -25.5f, -12.0f); // 17x8 * 3, centré
            break;
        case Components::PowerUpType::Shield:
            lifetime = 8.0f;
            registry.emplace<Components::Hitbox>(entity, 32.0f, 32.0f, -16.0f, -16.0f); // 16x16 * 2, centré
            break;
    }
    registry.emplace<Components::PowerUpLifetime>(entity, 0.0f, lifetime);
    return entity;
}
