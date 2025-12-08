/*
** EPITECH PROJECT, 2024
** R-Type Server
** File description:
** Systems.hpp
*/

#pragma once

#include "../../External/entt.hpp"

namespace Systems
{
    std::vector<entt::entity> Movement(entt::registry& registry, float deltaTime);
    void EnemyMovement(entt::registry& registry, float deltaTime);
}
