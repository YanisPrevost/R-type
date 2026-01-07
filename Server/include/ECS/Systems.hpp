/*
** EPITECH PROJECT, 2024
** R-Type Server
** File description:
** Systems.hpp
*/

#pragma once

#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"
#include "../../Common/BinaryProtocol.hpp"
#include <vector>
#include <functional>

namespace Systems
{

    using CollisionCallback = std::function<void(const BINARY::EnemyHitData&)>;
    using PlayerCollisionCallback = std::function<void(const BINARY::PlayerCollisionData&)>;
    using PlayerDeathCallback = std::function<void(const BINARY::PlayerDeathData&)>;
    using MissileDispawnCallback = std::function<void(int32_t)>;
    using EnemyKilledCallback = std::function<void(entt::entity)>;
    using PowerUpDespawnCallback = std::function<void(int32_t)>;

    std::vector<entt::entity> Movement(entt::registry& registry, float deltaTime);
    void EnemyMovement(entt::registry& registry, float deltaTime);

    // helper pour EnemyMovement
    void updateEnemyPosition(Components::Position& pos, const Components::Velocity& vel, float deltaTime);
    void applyRandomDirectionChange(Components::Velocity& vel);
    void handleEnemyBoundaries(entt::entity entity, entt::registry& registry, Components::Position& pos, Components::Velocity& vel);
    void CollisionDetection(entt::registry& registry, CollisionCallback callback, PlayerCollisionCallback playerCallback, PlayerDeathCallback deathCallback, MissileDispawnCallback missileDispawnCallback, EnemyKilledCallback enemyKilledCallback, bool friendly_fire_enabled = false);
    std::vector<int32_t> PowerUpLifetimeSystem(entt::registry& registry, float current_time);
}
