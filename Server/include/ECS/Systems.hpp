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
    void CollisionDetection(entt::registry& registry, CollisionCallback callback);
}
