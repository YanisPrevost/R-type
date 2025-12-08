/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level1.cpp - Implémentation du niveau 1
*/

#include "../../include/Gameplay/Levels/Level1.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include "../../../Common/Components.hpp"
#include <iostream>

namespace Gameplay {

    Level1::Level1() : _nextEnemyId(10000), _completed(false)
    {
        initializeSpawnQueue();
    }

    void Level1::initializeSpawnQueue()
    {
        _spawnQueue.clear();

        _spawnQueue.emplace_back(2.0f, 1, 1920.0f, 200.0f, -150.0f, 0.0f);   // Basic
        _spawnQueue.emplace_back(4.0f, 1, 1920.0f, 300.0f, -150.0f, 0.0f);   // Basic
        _spawnQueue.emplace_back(6.0f, 1, 1920.0f, 400.0f, -150.0f, 0.0f);   // Basic

        std::cout << "[Level1] " << _spawnQueue.size() << " ennemis programmés" << std::endl;
    }

    void Level1::update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback)
    {
        // Parcourt la queue de spawn
        for (auto& spawnDef : _spawnQueue) {
            if (!spawnDef.spawned && currentTime >= spawnDef.spawnTime) {
                auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, spawnDef.type, spawnDef.x, spawnDef.y, spawnDef.vx, spawnDef.vy);
                auto& netId = registry.get<Components::NetworkId>(entity);
                if (broadcastCallback) {
                    broadcastCallback(netId.id, spawnDef.x, spawnDef.y, spawnDef.type);
                }
                spawnDef.spawned = true;
                std::cout << "[Level1] Ennemi spawné - Type: " << (int)spawnDef.type << " ID: " << netId.id << " Pos: (" << spawnDef.x << ", " << spawnDef.y << ")" << std::endl;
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
            std::cout << "[Level1] Tous les ennemis ont été spawnés!" << std::endl;
        }
    }

    void Level1::reset()
    {
        _completed = false;
        _nextEnemyId = 10000;
        for (auto& spawnDef : _spawnQueue) {
            spawnDef.spawned = false;
        }
        std::cout << "[Level1] Niveau réinitialisé" << std::endl;
    }

} // namespace Gameplay
