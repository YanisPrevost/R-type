/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level2.hpp - Niveau intermédiaire
*/

#pragma once

#include "../ILevel.hpp"
#include <vector>

namespace Gameplay {

    class Level2 : public ILevel {
        private:
            std::vector<EnemySpawnDefinition> _spawnQueue;
            int32_t _nextEnemyId;
            bool _completed;

        public:
            Level2();
            ~Level2() override = default;

            void update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback = nullptr) override;
            void updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback) override;
            int getLevelNumber() const override { return 2; }
            const char* getLevelName() const override { return "Level 2 - Assaut Coordonné"; }
            void reset() override;
            bool isCompleted() const override { return _completed; }
            void onEnemyKilled(entt::entity, entt::registry&) override {}
            int getCurrentWave() const override { return 1; }
            int getTotalWaves() const override { return 1; }
        private:
            void initializeSpawnQueue();
    };

} // namespace Gameplay
