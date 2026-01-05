/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level2.cpp - Implémentation du niveau 2
*/

#include "../../include/Gameplay/Levels/Level2.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include "../../../Common/Components.hpp"
#include <iostream>

namespace Gameplay {

    Level2::Level2() : _nextEnemyId(20000), _completed(false)
    {
        initializeSpawnQueue();
    }

    void Level2::initializeSpawnQueue()
    {
        _spawnQueue.clear();
        // Vagues coordonnées de base
    }

    void Level2::update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback)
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

    void Level2::reset()
    {
        _completed = false;
        _nextEnemyId = 20000;
        for (auto& spawnDef : _spawnQueue) {
            spawnDef.spawned = false;
        }
    }

    void Level2::updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback)
    {
        // TODO: Cadence de tir pour le niveau 2 : plus rapide
        (void)registry;
        (void)deltaTime;
        (void)registerCallback;
    }

} // namespace Gameplay
