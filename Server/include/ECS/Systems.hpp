/*
** EPITECH PROJECT, 2024
** R-Type Server
** File description:
** Systems.hpp
*/

#pragma once

#include "../../External/entt.hpp"
#include "../../Common/BinaryProtocol.hpp"
#include <vector>
#include <functional>

namespace Systems
{
    std::vector<entt::entity> Movement(entt::registry& registry, float deltaTime);
    void EnemyMovement(entt::registry& registry, float deltaTime);
    using CollisionCallback = std::function<void(const BINARY::EnemyHitData&)>;
    using PlayerCollisionCallback = std::function<void(const BINARY::PlayerCollisionData&)>;
    using PlayerDeathCallback = std::function<void(const BINARY::PlayerDeathData&)>;
    using MissileDispawnCallback = std::function<void(int32_t)>;
    void CollisionDetection(entt::registry& registry, CollisionCallback callback, PlayerCollisionCallback playerCallback, PlayerDeathCallback deathCallback, MissileDispawnCallback missileDispawnCallback);
}
