/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** InfiniteLevel.hpp - Mode infini avec spawn progressif
*/

#pragma once

#include "../../../External/entt.hpp"
#include "../../../Common/Components.hpp"
#include <functional>
#include <cstdint>
#include <map>
#include <random>
#include <vector>

#define BASIC 1
#define FAST 2
#define TANK 3
#define TOXIC_CORAL 4
#define BOSS1 5
#define BOSS2 6

namespace Gameplay {

    using BroadcastEnemySpawnCallback = std::function<void(int32_t id, float x, float y, uint8_t type)>;
    using RegisterMissileCallback = std::function<void(entt::entity missile)>;
    using BroadcastBossAnimationCallback = std::function<void(int32_t boss_id)>;
    using BroadcastEnemyDestroyCallback = std::function<void(int32_t id)>;
    using BroadcastPowerUpSpawnCallback = std::function<void(int32_t id, float x, float y, uint8_t type)>;
    using BroadcastPowerUpDespawnCallback = std::function<void(int32_t id)>;

    struct CoralSpawn {
        float x;
        float y;
        Components::CoralOrientation orientation;
    };

    class InfiniteLevel {

        private:
            int32_t _nextEnemyId;
            int32_t _nextPowerUpId;
            int _totalEnemiesKilled;
            float _lastBasicSpawnTime;
            float _lastFastSpawnTime;
            float _lastTankSpawnTime;
            float _lastBossSpawnTime;
            float _lastBoss2SpawnTime;
            float _lastPowerUpSpawnTime;
            int _playerCount;

            std::map<int32_t, std::vector<int32_t>> _bossCorals;
            mutable std::mt19937 _randomEngine;
            mutable std::uniform_real_distribution<float> _yDistribution;
            mutable std::uniform_int_distribution<int> _percentDistribution;

            float getDifficultyMultiplier() const;
            float getSpawnInterval(float currentTime, float baseInterval) const;
            float getEnemySpeed(float currentTime, float baseSpeed) const;
            uint8_t selectEnemyType(float currentTime) const;
            int getMaxEnemies() const;

            void updateBossAnimations(entt::registry& registry, float currentTime, BroadcastBossAnimationCallback bossAnimCallback);
            void spawnBoss(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastEnemyDestroyCallback destroyCallback = nullptr);
            void spawnBoss2(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback);
            void spawnRegularEnemies(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback);
            void spawnAdditionalWaves(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback);
            void spawnPowerUps(entt::registry& registry, float currentTime, BroadcastPowerUpSpawnCallback broadcastCallback);
            void autoDespawnPowerUps(entt::registry& registry, float currentTime, BroadcastPowerUpDespawnCallback callback);
            void spawnCoralsAroundBoss(entt::registry& registry, int32_t bossNetworkId, BroadcastEnemySpawnCallback broadcastCallback);
            void destroyAllCorals(entt::registry& registry, std::function<void(int32_t)> destroyCallback);
            int countLivingEnemies(entt::registry& registry) const;
            bool isBoss2Alive(entt::registry& registry) const;
            bool isBoss1Alive(entt::registry& registry) const;

        public:
            InfiniteLevel();
            ~InfiniteLevel() = default;

            void update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback = nullptr, BroadcastEnemyDestroyCallback destroyCallback = nullptr, BroadcastPowerUpSpawnCallback powerUpCallback = nullptr, BroadcastPowerUpDespawnCallback despawnCallback = nullptr);
            void updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback);
            int getLevelNumber() const { return 1; }
            const char* getLevelName() const { return "Infinite Mode"; }
            void reset();
            void onEnemyKilled(entt::entity entity, entt::registry& registry, BroadcastEnemyDestroyCallback destroyCallback = nullptr);
            int getEnemiesKilled() const { return _totalEnemiesKilled; }
            void setPlayerCount(int playerCount);
    };

} // namespace Gameplay
