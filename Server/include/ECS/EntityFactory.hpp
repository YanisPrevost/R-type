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
        static entt::entity createEnemy(entt::registry& registry, int32_t networkId, uint8_t type, float x, float y, float vx, float vy, Components::CoralOrientation coralOrientation = Components::CoralOrientation::Down);
        static entt::entity createPowerUp(entt::registry& registry, int32_t networkId, Components::PowerUpType type, float x, float y);
};
