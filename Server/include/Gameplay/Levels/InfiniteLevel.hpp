/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** InfiniteLevel.hpp - Mode infini avec spawn progressif
*/

#pragma once

#include "../ILevel.hpp"
#include <random>

namespace Gameplay {

    struct CoralSpawn {
        float x;
        float y;
        Components::CoralOrientation orientation;
    };

    class InfiniteLevel : public ILevel {
        private:
            int32_t _nextEnemyId;
            int _totalEnemiesKilled;
            float _lastBasicSpawnTime;
            float _lastFastSpawnTime;
            float _lastTankSpawnTime;
            float _lastBossSpawnTime;

            std::map<int32_t, std::vector<int32_t>> _bossCorals;
            mutable std::mt19937 _randomEngine;
            mutable std::uniform_real_distribution<float> _yDistribution;
            mutable std::uniform_int_distribution<int> _percentDistribution;

            float getSpawnInterval(float currentTime, float baseInterval) const;
            float getEnemySpeed(float currentTime, float baseSpeed) const;
            uint8_t selectEnemyType(float currentTime) const;

            void updateBossAnimations(entt::registry& registry, float currentTime, BroadcastBossAnimationCallback bossAnimCallback);
            void spawnBoss(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastEnemyDestroyCallback destroyCallback = nullptr);
            void spawnRegularEnemies(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback);
            void spawnAdditionalWaves(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback);
            void spawnCoralsAroundBoss(entt::registry& registry, int32_t bossNetworkId, BroadcastEnemySpawnCallback broadcastCallback);
            void destroyAllCorals(entt::registry& registry, std::function<void(int32_t)> destroyCallback);
            int countLivingEnemies(entt::registry& registry) const;

        public:
            InfiniteLevel();
            ~InfiniteLevel() override = default;

            void update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback = nullptr, BroadcastEnemyDestroyCallback destroyCallback = nullptr) override;
            void updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback) override;
            int getLevelNumber() const override { return 1; }
            const char* getLevelName() const override { return "Infinite Mode"; }
            void reset() override;
            void onEnemyKilled(entt::entity entity, entt::registry& registry, BroadcastEnemyDestroyCallback destroyCallback = nullptr) override;
            int getEnemiesKilled() const override { return _totalEnemiesKilled; }
    };

} // namespace Gameplay
