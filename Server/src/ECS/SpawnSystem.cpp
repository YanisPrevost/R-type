/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** SpawnSystem.cpp - Implémentation du système de spawn
*/

#include "../../include/ECS/SpawnSystem.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include "../../Common/Components.hpp"

namespace Systems
{
    // Initialisation du compteur d'ID des ennemis
    int32_t SpawnSystem::_next_enemy_id = 1000;

    int32_t SpawnSystem::spawnEnemy(entt::registry& registry, Components::EnemyType type, float x, float y, std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback) {

        int32_t enemyId = getNextEnemyId();
        EntityFactory::createEnemy(registry, enemyId, x, y, type);

        if (broadcastCallback) {
            broadcastCallback(enemyId, x, y, static_cast<uint8_t>(type));
        }
        return enemyId;
    }

    int32_t SpawnSystem::getNextEnemyId() {
        return _next_enemy_id++;
    }

} // namespace Systems
