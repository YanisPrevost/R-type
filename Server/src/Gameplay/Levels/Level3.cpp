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
        // Vagues chaotiques
    }

    void Level3::update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback)
    {
        (void)bossAnimCallback;
        for (auto& spawnDef : _spawnQueue) {
            if (!spawnDef.spawned && currentTime >= spawnDef.spawnTime) {
                auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, spawnDef.type, spawnDef.x, spawnDef.y, spawnDef.vx, spawnDef.vy);
                auto& netId = registry.get<Components::NetworkId>(entity);
                if (broadcastCallback) {
                    broadcastCallback(netId.id, spawnDef.x, spawnDef.y, static_cast<uint8_t>(spawnDef.type));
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

    void Level3::updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback)
    {
        // TODO: Cadence de tir pour le niveau 3 : très rapide/intense
        (void)registry;
        (void)deltaTime;
        (void)registerCallback;
    }

} // namespace Gameplay
