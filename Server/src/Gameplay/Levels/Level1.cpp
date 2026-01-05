/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level1.cpp - Implémentation du niveau 1
*/

#include "../../include/Gameplay/Levels/Level1.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include "../../../Common/Components.hpp"
#include "ServerConfig.hpp"
#include <iostream>

namespace Gameplay {

    Level1::Level1() : _nextEnemyId(10000), _completed(false), _currentWave(0), _enemiesSpawnedInWave(0), _enemiesKilledInWave(0), _waveStartTime(0.0f), _waveInProgress(false)
    {
        initializeSpawnQueue();
    }

    void Level1::initializeSpawnQueue()
    {
        _spawnQueue.clear();
    }

    void Level1::update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback)
    {
        if (!_waveInProgress && _currentWave == 0) {
            startWave(1, currentTime);
        }

        auto boss_view = registry.view<Components::Enemy, Components::BossSpawnProtection, Components::NetworkId>();
        for (auto entity : boss_view) {
            auto& protection = registry.get<Components::BossSpawnProtection>(entity);
            if (!protection.animation_started) {
                float time_since_spawn = currentTime - protection.spawn_time;
                if (time_since_spawn >= protection.protection_duration) {
                    protection.animation_started = true;
                    auto& netId = registry.get<Components::NetworkId>(entity);
                    if (bossAnimCallback) {
                        bossAnimCallback(netId.id);
                    }
                }
            }
        }
        for (auto& spawnDef : _spawnQueue) {
            if (!spawnDef.spawned && currentTime >= spawnDef.spawnTime) {
                auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, spawnDef.type, spawnDef.x, spawnDef.y, spawnDef.vx, spawnDef.vy, spawnDef.coralOrientation);
                auto& netId = registry.get<Components::NetworkId>(entity);
                if (spawnDef.type == BOSS1) {
                    if (auto protection = registry.try_get<Components::BossSpawnProtection>(entity)) {
                        protection->spawn_time = currentTime;
                    }
                }
                if (broadcastCallback) {
                    broadcastCallback(netId.id, spawnDef.x, spawnDef.y, spawnDef.type);
                }
                spawnDef.spawned = true;
                if (spawnDef.countsForWave) {
                    _enemiesSpawnedInWave++;
                }
            }
        }
        if (_waveInProgress && checkWaveCompleted()) {
            std::cout << "[Level1] Passage à la vague suivante..." << std::endl;
            if (_currentWave == 1) {
                startWave(2, currentTime);
            } else if (_currentWave == 2) {
                startWave(3, currentTime);
            } else if (_currentWave == 3) {
                startWave(4, currentTime);
            } else {
                _completed = true;
                _waveInProgress = false;
                std::cout << "[Level1] Niveau terminé!" << std::endl;
            }
        }
    }

    void Level1::startWave(int waveNumber, float currentTime)
    {
        _currentWave = waveNumber;
        _waveStartTime = currentTime;
        _enemiesSpawnedInWave = 0;
        _enemiesKilledInWave = 0;
        _waveInProgress = true;
        _spawnQueue.clear();
        float delay = 0.5f;

        switch (waveNumber) {
            case 1:
                spawnWave1(currentTime, delay);
                break;
            case 2:
                spawnWave2(currentTime, delay);
                break;
            case 3:
                spawnWave3(currentTime, delay);
                break;
            case 4:
                spawnWave4(currentTime, delay);
                break;
            default:
                std::cout << "[Level1] Vague inconnue: " << waveNumber << std::endl;
                break;
        }
    }

    void Level1::spawnWave1(float currentTime, float delay)
    {
        // Vague 1 : 3 ennemis basiques
        std::cout << "[Level1] Démarrage de la vague 1 : 3 ennemis basiques" << std::endl;

        // Coraux toxiques
        _spawnQueue.emplace_back(currentTime + 0.5f, TOXIC_CORAL, 400.0f, ServerConfig::SPAWN_TOP_CORRAL_Y, 0.0f, 0.0f, Components::CoralOrientation::Down);
        _spawnQueue.emplace_back(currentTime + 0.7f, TOXIC_CORAL, 1200.0f, ServerConfig::SPAWN_BOT_CORRAL_Y, 0.0f, 0.0f, Components::CoralOrientation::Up);
        // Ennemis basiques
        _spawnQueue.emplace_back(currentTime + 1.0f, BASIC, 1920.0f, 200.0f, -150.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 1.0f + delay, BASIC, 1920.0f, 300.0f, -150.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 1.0f + delay * 2, BASIC, 1920.0f, 400.0f, -150.0f, 0.0f);
    }

    void Level1::spawnWave2(float currentTime, float delay)
    {
        // Vague 2 : 5 ennemis (3 FAST + 2 BASIC)
        std::cout << "[Level1] Démarrage de la vague 2 : 5 ennemis (3 rapides + 2 basiques)" << std::endl;
        _spawnQueue.emplace_back(currentTime + 2.0f, FAST, 1920.0f, 150.0f, -200.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.0f + delay, BASIC, 1920.0f, 250.0f, -150.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.0f + delay * 2, FAST, 1920.0f, 350.0f, -200.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.0f + delay * 3, BASIC, 1920.0f, 450.0f, -150.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.0f + delay * 4, FAST, 1920.0f, 550.0f, -200.0f, 0.0f);
    }

    void Level1::spawnWave3(float currentTime, float delay)
    {
        // Vague 3 : 7 ennemis (2 TANK + 3 FAST + 2 BASIC)
        std::cout << "[Level1] Démarrage de la vague 3 : 7 ennemis (2 tanks + 3 rapides + 2 basiques)" << std::endl;
        _spawnQueue.emplace_back(currentTime + 2.0f, TANK, 1920.0f, 200.0f, -100.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.0f + delay, FAST, 1920.0f, 280.0f, -200.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.0f + delay * 2, BASIC, 1920.0f, 360.0f, -150.0f, 0.0f);
        spawnRegularEnemies(currentTime, delay);
    }

    void Level1::spawnWave4(float currentTime, float delay)
    {
        // Vague 4 : Boss avec coraux toxiques sur les bordures
        std::cout << "[Level1] Démarrage de la vague 4 : Boss + Coraux toxiques" << std::endl;

        spawnToxicCorals(currentTime);
        spawnRegularEnemies(currentTime, delay);
        _spawnQueue.emplace_back(currentTime + 5.0f, BOSS1, 1920.0f, 400.0f, -50.0f, 0.0f);
    }

    void Level1::spawnToxicCorals(float currentTime)
    {
        _spawnQueue.emplace_back(currentTime + 0.7f, TOXIC_CORAL, 700.0f, ServerConfig::SPAWN_TOP_CORRAL_Y, 0.0f, 0.0f, Components::CoralOrientation::Down);
        _spawnQueue.emplace_back(currentTime + 0.9f, TOXIC_CORAL, 1000.0f, ServerConfig::SPAWN_TOP_CORRAL_Y, 0.0f, 0.0f, Components::CoralOrientation::Down);
        _spawnQueue.emplace_back(currentTime + 1.3f, TOXIC_CORAL, 200.0f, ServerConfig::SPAWN_TOP_CORRAL_Y, 0.0f, 0.0f, Components::CoralOrientation::Down);
        _spawnQueue.emplace_back(currentTime + 0.5f, TOXIC_CORAL, 400.0f, ServerConfig::SPAWN_BOT_CORRAL_Y, 0.0f, 0.0f, Components::CoralOrientation::Up);
        _spawnQueue.emplace_back(currentTime + 1.3f, TOXIC_CORAL, 1600.0f, ServerConfig::SPAWN_BOT_CORRAL_Y, 0.0f, 0.0f, Components::CoralOrientation::Up);
    }

    void Level1::spawnRegularEnemies(float currentTime, float delay)
    {
        // Première salve
        _spawnQueue.emplace_back(currentTime + 2.0f + delay * 2, BASIC, 1920.0f, 360.0f, -150.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.0f + delay * 3, TANK, 1920.0f, 440.0f, -100.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.0f + delay * 4, FAST, 1920.0f, 520.0f, -200.0f, 0.0f);
        // Deuxième salve
        _spawnQueue.emplace_back(currentTime + 2.5f + delay * 2, BASIC, 1920.0f, 360.0f, -150.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.5f + delay * 3, TANK, 1920.0f, 440.0f, -100.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 2.5f + delay * 4, FAST, 1920.0f, 520.0f, -200.0f, 0.0f);
        // Troisième salve
        _spawnQueue.emplace_back(currentTime + 3.0f + delay * 4, FAST, 1920.0f, 520.0f, -200.0f, 0.0f);
        _spawnQueue.emplace_back(currentTime + 3.0f + delay * 4, FAST, 1920.0f, 520.0f, -200.0f, 0.0f);
    }

    bool Level1::checkWaveCompleted()
    {
        bool allSpawned = true;
        for (const auto& spawnDef : _spawnQueue) {
            if (!spawnDef.spawned) {
                allSpawned = false;
                break;
            }
        }
        if (!allSpawned) {
            return false;
        }
        bool completed = (_enemiesKilledInWave >= _enemiesSpawnedInWave);
        if (completed) {
            std::cout << "[Level1] Vague " << _currentWave << " terminée! (" << _enemiesKilledInWave << "/" << _enemiesSpawnedInWave << " ennemis éliminés)" << std::endl;
        }
        return completed;
    }

    void Level1::onEnemyKilled(entt::entity entity, entt::registry& registry)
    {
        if (_waveInProgress) {
            bool countsForWave = true;
            if (registry.all_of<Components::EnemyTypeComponent>(entity)) {
                auto& enemyType = registry.get<Components::EnemyTypeComponent>(entity);
                if (enemyType.type == Components::EnemyType::ToxicCoral) {
                    countsForWave = false;
                }
            }
            if (countsForWave) {
                _enemiesKilledInWave++;
                std::cout << "[Level1] Ennemi tué : " << _enemiesKilledInWave << "/" << _enemiesSpawnedInWave << std::endl;
            }
        }
    }

    void Level1::reset()
    {
        _completed = false;
        _nextEnemyId = 10000;
        _currentWave = 0;
        _enemiesSpawnedInWave = 0;
        _enemiesKilledInWave = 0;
        _waveStartTime = 0.0f;
        _waveInProgress = false;
        for (auto& spawnDef : _spawnQueue) {
            spawnDef.spawned = false;
        }
        std::cout << "[Level1] Niveau réinitialisé" << std::endl;
    }

    void Level1::updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback)
    {
        // Cadence de tir pour le niveau 1 : normale
        auto enemy_view = registry.view<Components::Enemy, Components::Position, Components::NetworkId, Components::Shooter>();
        for (auto entity : enemy_view) {
            auto& pos = registry.get<Components::Position>(entity);
            auto& netId = registry.get<Components::NetworkId>(entity);
            auto& shooter = registry.get<Components::Shooter>(entity);

            bool canShoot = true;
            if (registry.all_of<Components::EnemyTypeComponent>(entity) &&
                registry.get<Components::EnemyTypeComponent>(entity).type == Components::EnemyType::Boss) {
                if (auto protection = registry.try_get<Components::BossSpawnProtection>(entity)) {
                    if (!protection->animation_started) {
                        canShoot = false;
                    }
                }
            }

            if (canShoot) {
                shooter.timer += deltaTime;
                if (shooter.timer >= shooter.cooldown) {
                    shooter.timer = 0.0f;
                    float enemyHeight = 0.0f;
                    if (registry.all_of<Components::Hitbox>(entity)) {
                        auto& hitbox = registry.get<Components::Hitbox>(entity);
                        enemyHeight = hitbox.height;
                    }
                    float spawnX = pos.x - 20.0f;
                    float spawnY = pos.y + (enemyHeight / 2.0f);
                    if (shooter.missile_type == Components::M_Type::BossMissile) {
                        spawnX = pos.x + 200.0f;
                        spawnY = pos.y + 270.0f;
                    }
                    auto missile = EntityFactory::createMissile(registry, netId.id, spawnX, spawnY, shooter.missile_type);
                    if (registry.all_of<Components::Velocity>(missile)) {
                        auto& vel = registry.get<Components::Velocity>(missile);
                        vel.vx = -std::abs(vel.vx);
                    }
                    if (registerCallback) {
                        registerCallback(missile);
                    }
                }
            }
        }
    }

} // namespace Gameplay
