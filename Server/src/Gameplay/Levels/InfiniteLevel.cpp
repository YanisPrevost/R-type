/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** InfiniteLevel.cpp - Mode infini avec spawn progressif
*/

#include "../../include/Gameplay/Levels/InfiniteLevel.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include "../../include/ECS/Systems.hpp"
#include "../../../Common/Components.hpp"
#include "ServerConfig.hpp"
#include <iostream>
#include <cmath>
#include <map>

namespace Gameplay {

    InfiniteLevel::InfiniteLevel()
        : _nextEnemyId(10000),
          _nextPowerUpId(50000),
          _totalEnemiesKilled(0),
          _lastBasicSpawnTime(0.0f),
          _lastFastSpawnTime(0.0f),
          _lastTankSpawnTime(0.0f),
          _lastBossSpawnTime(-30.0f),
          _lastBoss2SpawnTime(-60.0f),
          _lastPowerUpSpawnTime(0.0f),
          _playerCount(1),
          _randomEngine(std::random_device{}()),
          _yDistribution(100.0f, 600.0f),
          _percentDistribution(0, 99)
    {
        std::cout << "[InfiniteLevel] Mode Infini initialisé" << std::endl;
    }

    void InfiniteLevel::setPlayerCount(int playerCount)
    {
        _playerCount = std::max(1, playerCount);
    }

    float InfiniteLevel::getDifficultyMultiplier() const
    {
        return 1.0f + (_playerCount - 1) * 0.4f;
    }

    int InfiniteLevel::getMaxEnemies() const
    {
        return std::min(50, static_cast<int>(30 * getDifficultyMultiplier()));
    }

    float InfiniteLevel::getSpawnInterval(float currentTime, float baseInterval) const
    {
        float factor = 1.0f / (1.0f + currentTime / 60.0f);
        float minInterval = baseInterval * 0.2f;
        return std::max(minInterval, baseInterval * factor);
    }

    float InfiniteLevel::getEnemySpeed(float currentTime, float baseSpeed) const
    {
        float factor = 1.0f + currentTime / 120.0f;
        float maxSpeed = baseSpeed * 2.5f;
        return std::min(maxSpeed, baseSpeed * factor);
    }

    uint8_t InfiniteLevel::selectEnemyType(float currentTime) const
    {
        int random = _percentDistribution(_randomEngine);

        if (currentTime < 20.0f) {
            return (random < 80) ? BASIC : FAST;
        } else if (currentTime < 50.0f) {
            if (random < 50) return BASIC;
            if (random < 80) return FAST;
            return TANK;
        } else {
            if (random < 30) return BASIC;
            if (random < 70) return FAST;
            return TANK;
        }
    }

    void InfiniteLevel::updateBossAnimations(entt::registry& registry, float currentTime, BroadcastBossAnimationCallback bossAnimCallback)
    {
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
    }

    void InfiniteLevel::spawnBoss(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastEnemyDestroyCallback destroyCallback)
    {
        if (isBoss1Alive(registry)) return;
        // Boss1 spawn : 30s minimum, puis toutes les 60s, réduit selon le nombre de joueurs
        float bossInterval = 60.0f / (1.0f + (_playerCount - 1) * 0.3f);
        bossInterval = std::max(30.0f, bossInterval);
        if (currentTime - _lastBossSpawnTime >= bossInterval) {
            destroyAllCorals(registry, destroyCallback);
            float spawnY = 400.0f;
            float spawnX = 2000.0f;
            float speedX = getEnemySpeed(currentTime, -50.0f);
            auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, BOSS1, spawnX, spawnY, speedX, 0.0f);
            auto& netId = registry.get<Components::NetworkId>(entity);
            int32_t bossNetworkId = netId.id;
            if (auto protection = registry.try_get<Components::BossSpawnProtection>(entity)) {
                protection->spawn_time = currentTime;
            }
            if (broadcastCallback) {
                broadcastCallback(bossNetworkId, spawnX, spawnY, BOSS1);
            }
            spawnCoralsAroundBoss(registry, bossNetworkId, broadcastCallback);
            _lastBossSpawnTime = currentTime;
        }
    }

    void InfiniteLevel::spawnBoss2(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback)
    {
        // Boss2 spawn : 60s minimum, puis toutes les 90s, réduit selon le nombre de joueurs
        if (isBoss1Alive(registry)) return;
        float boss2Interval = 100.0f / (1.0f + (_playerCount - 1) * 0.3f);
        boss2Interval = std::max(80.0f, boss2Interval);
        if (currentTime - _lastBoss2SpawnTime >= boss2Interval) {
            float spawnY = 300.0f;
            float spawnX = 2500.0f;
            float speedX = -140.0f;
            auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, BOSS2, spawnX, spawnY, speedX, 50.0f);
            auto& netId = registry.get<Components::NetworkId>(entity);
            if (broadcastCallback) {
                broadcastCallback(netId.id, spawnX, spawnY, BOSS2);
            }
            std::cout << "[InfiniteLevel] Boss2 spawned at " << currentTime << "s with ID " << netId.id << std::endl;
            _lastBoss2SpawnTime = currentTime;
        }
    }

    void InfiniteLevel::spawnCoralsAroundBoss(entt::registry& registry, int32_t bossNetworkId, BroadcastEnemySpawnCallback broadcastCallback)
    {
        std::vector<CoralSpawn> coralPositions = {
            {250.0f, ServerConfig::SPAWN_TOP_CORRAL_Y, Components::CoralOrientation::Down},
            {600.0f, ServerConfig::SPAWN_TOP_CORRAL_Y, Components::CoralOrientation::Down},
            {850.0f, ServerConfig::SPAWN_TOP_CORRAL_Y, Components::CoralOrientation::Down},
            {1100.0f, ServerConfig::SPAWN_TOP_CORRAL_Y, Components::CoralOrientation::Down},

            {300.0f, ServerConfig::SPAWN_BOT_CORRAL_Y, Components::CoralOrientation::Up},
            {600.0f, ServerConfig::SPAWN_BOT_CORRAL_Y, Components::CoralOrientation::Up},
            {1100.0f, ServerConfig::SPAWN_BOT_CORRAL_Y, Components::CoralOrientation::Up},
            {1600.0f, ServerConfig::SPAWN_BOT_CORRAL_Y, Components::CoralOrientation::Up}
        };

        std::vector<int32_t> coralIds;

        for (const auto& spawn : coralPositions) {
            auto coral = EntityFactory::createEnemy(registry, _nextEnemyId++, TOXIC_CORAL, spawn.x, spawn.y, 0.0f, 0.0f, spawn.orientation);
            int32_t coralId = registry.get<Components::NetworkId>(coral).id;
            coralIds.push_back(coralId);
            if (broadcastCallback) {
                broadcastCallback(coralId, spawn.x, spawn.y, TOXIC_CORAL);
            }
        }
        _bossCorals[bossNetworkId] = coralIds;
    }

    void InfiniteLevel::destroyAllCorals(entt::registry& registry, std::function<void(int32_t)> destroyCallback)
    {
        auto coral_view = registry.view<Components::Enemy, Components::EnemyTypeComponent, Components::NetworkId>();
        std::vector<std::pair<entt::entity, int32_t>> coralsToDestroy;
        for (auto coralEntity : coral_view) {
            auto& coralType = registry.get<Components::EnemyTypeComponent>(coralEntity);
            if (coralType.type == Components::EnemyType::ToxicCoral) {
                auto& netId = registry.get<Components::NetworkId>(coralEntity);
                coralsToDestroy.push_back({coralEntity, netId.id});
            }
        }
        for (auto [coralEntity, netId] : coralsToDestroy) {
            if (destroyCallback) {
                destroyCallback(netId);
            }
            registry.destroy(coralEntity);
        }
        _bossCorals.clear();
    }

    int InfiniteLevel::countLivingEnemies(entt::registry& registry) const
    {
        int count = 0;
        auto enemy_view = registry.view<Components::Enemy, Components::EnemyTypeComponent>();
        for (auto entity : enemy_view) {
            auto& enemyType = enemy_view.get<Components::EnemyTypeComponent>(entity);
            if (enemyType.type != Components::EnemyType::Boss) {
                count++;
            }
        }
        return count;
    }

    bool InfiniteLevel::isBoss2Alive(entt::registry& registry) const
    {
        auto boss2_view = registry.view<Components::Enemy, Components::EnemyTypeComponent>();
        for (auto entity : boss2_view) {
            const auto& enemy_type = boss2_view.get<Components::EnemyTypeComponent>(entity);
            if (enemy_type.type == Components::EnemyType::Boss2) {
                return true;
            }
        }
        return false;
    }

    bool InfiniteLevel::isBoss1Alive(entt::registry& registry) const
    {
        auto boss1_view = registry.view<Components::Enemy, Components::EnemyTypeComponent>();
        for (auto entity : boss1_view) {
            const auto& enemy_type = boss1_view.get<Components::EnemyTypeComponent>(entity);
            if (enemy_type.type == Components::EnemyType::Boss) {
                return true;
            }
        }
        return false;
    }

    void InfiniteLevel::spawnRegularEnemies(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback)
    {
        const int MAX_ENEMIES = getMaxEnemies();
        if (countLivingEnemies(registry) >= MAX_ENEMIES) {
            return;
        }

        float basicInterval = getSpawnInterval(currentTime, 4.0f);

        if (currentTime - _lastBasicSpawnTime >= basicInterval) {
            uint8_t type = selectEnemyType(currentTime);
            float spawnY = _yDistribution(_randomEngine);
            float spawnX = 1920.0f;
            float baseSpeed = -150.0f;
            if (type == BASIC)
                baseSpeed = -150.0f;
            else if (type == FAST)
                baseSpeed = -100.0f;
            else if (type == TANK)
                baseSpeed = -80.0f;
            float speedX = getEnemySpeed(currentTime, baseSpeed);
            auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, type, spawnX, spawnY, speedX, 0.0f);
            auto& netId = registry.get<Components::NetworkId>(entity);
            if (broadcastCallback) {
                broadcastCallback(netId.id, spawnX, spawnY, type);
            }
            _lastBasicSpawnTime = currentTime;
        }
    }

    void InfiniteLevel::spawnAdditionalWaves(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback)
    {
        const int MAX_ENEMIES = getMaxEnemies();
        if (countLivingEnemies(registry) >= MAX_ENEMIES) {
            return;
        }

        if (currentTime > 40.0f) {
            float fastInterval = getSpawnInterval(currentTime, 12.0f);
            if (currentTime - _lastFastSpawnTime >= fastInterval) {
                float spawnY = _yDistribution(_randomEngine);
                float spawnX = 1920.0f;
                float speedX = getEnemySpeed(currentTime, -90.0f);
                auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, FAST, spawnX, spawnY, speedX, 0.0f);
                auto& netId = registry.get<Components::NetworkId>(entity);
                if (broadcastCallback) {
                    broadcastCallback(netId.id, spawnX, spawnY, FAST);
                }
                _lastFastSpawnTime = currentTime;
            }
        }
        if (currentTime > 70.0f) {
            float tankInterval = getSpawnInterval(currentTime, 20.0f);
            if (currentTime - _lastTankSpawnTime >= tankInterval) {
                float spawnY = _yDistribution(_randomEngine);
                float spawnX = 1920.0f;
                float speedX = getEnemySpeed(currentTime, -80.0f);
                auto entity = EntityFactory::createEnemy(registry, _nextEnemyId++, TANK, spawnX, spawnY, speedX, 0.0f);
                auto& netId = registry.get<Components::NetworkId>(entity);
                if (broadcastCallback) {
                    broadcastCallback(netId.id, spawnX, spawnY, TANK);
                }
                _lastTankSpawnTime = currentTime;
            }
        }
    }

    void InfiniteLevel::update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback, BroadcastEnemyDestroyCallback destroyCallback, BroadcastPowerUpSpawnCallback powerUpCallback, BroadcastPowerUpDespawnCallback despawnCallback)
    {
        updateBossAnimations(registry, currentTime, bossAnimCallback);

        bool boss2_alive = isBoss2Alive(registry);
        bool boss1_alive = isBoss1Alive(registry);

        // Quand Boss2 est en vie, on gèle les timers des boss
        if (!boss2_alive) {
            spawnBoss(registry, currentTime, broadcastCallback, destroyCallback);
            if (!boss1_alive)
                spawnBoss2(registry, currentTime, broadcastCallback);
        } else {
            _lastBossSpawnTime = currentTime;
            _lastBoss2SpawnTime = currentTime;
        }
        if (!boss2_alive) {
            const int MAX_ENEMIES = 30;
            if (countLivingEnemies(registry) < MAX_ENEMIES) {
                spawnRegularEnemies(registry, currentTime, broadcastCallback);
                spawnAdditionalWaves(registry, currentTime, broadcastCallback);
            }
        }
        spawnPowerUps(registry, currentTime, powerUpCallback);
        autoDespawnPowerUps(registry, currentTime, despawnCallback);
    }

    void InfiniteLevel::onEnemyKilled(entt::entity entity, entt::registry& registry, BroadcastEnemyDestroyCallback destroyCallback)
    {
        if (registry.all_of<Components::EnemyTypeComponent, Components::NetworkId>(entity)) {
            auto& enemyType = registry.get<Components::EnemyTypeComponent>(entity);
            if (enemyType.type == Components::EnemyType::Boss) {
                auto& netId = registry.get<Components::NetworkId>(entity);
                int32_t bossNetworkId = netId.id;
                auto it = _bossCorals.find(bossNetworkId);
                if (it != _bossCorals.end()) {
                    const auto& coralIds = it->second;
                    int destroyed = 0;
                    auto coral_view = registry.view<Components::Enemy, Components::NetworkId, Components::EnemyTypeComponent>();
                    for (auto coralEntity : coral_view) {
                        auto& coralNetId = registry.get<Components::NetworkId>(coralEntity);
                        auto& coralType = registry.get<Components::EnemyTypeComponent>(coralEntity);
                        if (coralType.type == Components::EnemyType::ToxicCoral) {
                            if (std::find(coralIds.begin(), coralIds.end(), coralNetId.id) != coralIds.end()) {
                                if (destroyCallback) { destroyCallback(coralNetId.id); }
                                registry.destroy(coralEntity);
                                destroyed++;
                                if (destroyed == static_cast<int>(coralIds.size())) {
                                    break;
                                }
                            }
                        }
                    }
                    _bossCorals.erase(it);
                }
            }
        }
        bool countsForKill = true;
        if (registry.all_of<Components::EnemyTypeComponent>(entity)) {
            auto& enemyType = registry.get<Components::EnemyTypeComponent>(entity);
            if (enemyType.type == Components::EnemyType::ToxicCoral) {
                countsForKill = false;
            }
        }
        if (countsForKill)
            _totalEnemiesKilled++;
    }

    void InfiniteLevel::reset()
    {
        _nextEnemyId = 10000;
        _nextPowerUpId = 50000;
        _totalEnemiesKilled = 0;
        _lastBasicSpawnTime = 0.0f;
        _lastFastSpawnTime = 0.0f;
        _lastTankSpawnTime = 0.0f;
        _lastBossSpawnTime = 0.0f;
        _lastPowerUpSpawnTime = 0.0f;
        _bossCorals.clear();
        std::cout << "[InfiniteLevel] Mode réinitialisé" << std::endl;
    }

    void InfiniteLevel::updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback)
    {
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
                    float spawnX = pos.x - 20.0f;
                    float spawnY = pos.y;
                    if (shooter.missile_type == Components::M_Type::BossMissile) {
                        spawnX = pos.x + 100.0f;
                        spawnY = pos.y + 50.0f;
                    } else if (shooter.missile_type == Components::M_Type::Boss2Missile) {
                        spawnX = pos.x - 200.0f;
                        spawnY = pos.y;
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

    void InfiniteLevel::spawnPowerUps(entt::registry& registry, float currentTime, BroadcastPowerUpSpawnCallback broadcastCallback)
    {
        float spawnInterval = 20.0f;

        if (currentTime - _lastPowerUpSpawnTime < spawnInterval) { return; }
        int spawnChance = _percentDistribution(_randomEngine);
        if (spawnChance >= 50) { return; }
        std::uniform_int_distribution<int> typeDistribution(1, 4);
        uint8_t powerUpType = static_cast<uint8_t>(typeDistribution(_randomEngine));
        std::uniform_real_distribution<float> xDistribution(100.0f, 1440.0f);
        float spawnX = xDistribution(_randomEngine);
        float spawnY = _yDistribution(_randomEngine);
        Components::PowerUpType type = static_cast<Components::PowerUpType>(powerUpType);

        auto entity = EntityFactory::createPowerUp(registry, _nextPowerUpId, type, spawnX, spawnY);
        if (registry.all_of<Components::PowerUpLifetime>(entity)) {
            auto& lifetime = registry.get<Components::PowerUpLifetime>(entity);
            lifetime.spawn_time = currentTime;
        }
        broadcastCallback(_nextPowerUpId, spawnX, spawnY, powerUpType);
        std::cout << "[InfiniteLevel] Power-up spawned: Type " << (int)powerUpType << " at (" << spawnX << ", " << spawnY << ")" << std::endl;
        _nextPowerUpId++;
        _lastPowerUpSpawnTime = currentTime;
    }

    void InfiniteLevel::autoDespawnPowerUps(entt::registry& registry, float currentTime, BroadcastPowerUpDespawnCallback callback)
    {
        auto expired_powerups = Systems::PowerUpLifetimeSystem(registry, currentTime);
        for (int32_t powerup_id : expired_powerups) {
            callback(powerup_id);
        }
    }

} // namespace Gameplay
