/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityFactory.hpp
*/

#pragma once

#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"

class EntityFactory {
    public:
        static entt::entity createPlayer(entt::registry& registry, int networkId);
        static entt::entity createMissile(entt::registry& registry, int ownerId, float x, float y, Components::M_Type type);
        static entt::entity createEnemy(entt::registry& registry, int networkId, float x, float y, Components::EnemyType type);
};
