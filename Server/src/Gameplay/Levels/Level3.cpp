/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level3.cpp - Implémentation du niveau 3
*/

#include "../../include/Gameplay/Levels/Level3.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include "../../../Common/Components.hpp"
#include <iostream>

namespace Gameplay {

    Level3::Level3() : _nextEnemyId(30000), _completed(false)
    {
        initializeSpawnQueue();
    }

    void Level3::initializeSpawnQueue()
    {
        _spawnQueue.clear();

        std::cout << "[Level3] " << _spawnQueue.size() << " ennemis programmés" << std::endl;
    }

    void Level3::update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback)
    {
        for (auto& spawnDef : _spawnQueue) {
            if (!spawnDef.spawned && currentTime >= spawnDef.spawnTime) {
                auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, spawnDef.type, spawnDef.x, spawnDef.y, spawnDef.vx, spawnDef.vy);
                auto& netId = registry.get<Components::NetworkId>(entity);
                if (broadcastCallback) {
                    broadcastCallback(netId.id, spawnDef.x, spawnDef.y, spawnDef.type);
                }
                spawnDef.spawned = true;
            }
        }
        bool allSpawned = true;
        for (const auto& spawnDef : _spawnQueue) {
            if (!spawnDef.spawned) {
                allSpawned = false;
                break;
            }
        }
        if (allSpawned && !_completed) {
            _completed = true;
        }
    }

    void Level3::reset()
    {
        _completed = false;
        _nextEnemyId = 30000;
        for (auto& spawnDef : _spawnQueue) {
            spawnDef.spawned = false;
        }
    }

} // namespace Gameplay
