/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** SpawnSystem.hpp - Gestion du spawn des ennemis
*/

#pragma once

#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"
#include <functional>
#include <vector>
#include <cstdint>

namespace Systems
{
    class SpawnSystem {
        private:
            static int32_t _next_enemy_id;
        public:
            static int32_t spawnEnemy(entt::registry& registry, Components::EnemyType type, float x, float y, std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback );
            static int32_t getNextEnemyId();
    };

} // namespace Systems
