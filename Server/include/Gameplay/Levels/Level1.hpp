/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level1.hpp - Premier niveau avec 3 types d'ennemis
*/

#pragma once

#include "../ILevel.hpp"
#include <vector>

namespace Gameplay {

class Level1 : public ILevel {
    private:
        std::vector<EnemySpawnDefinition> _spawnQueue;
        int32_t _nextEnemyId;
        bool _completed;
        // Système de vagues
        int _currentWave;
        int _enemiesSpawnedInWave;
        int _enemiesKilledInWave;
        float _waveStartTime;
        bool _waveInProgress;

    public:
        Level1();
        ~Level1() override = default;
        void update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback = nullptr) override;
        void updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback) override;
        int getLevelNumber() const override { return 1; }
        const char* getLevelName() const override { return "Level 1 - Formation de Base"; }
        void reset() override;
        bool isCompleted() const override { return _completed; }
        void onEnemyKilled(entt::entity entity, entt::registry& registry) override;
        int getCurrentWave() const override { return _currentWave; }
        int getTotalWaves() const override { return 4; }
    private:
        void initializeSpawnQueue();
        void startWave(int waveNumber, float currentTime);
        bool checkWaveCompleted();

        // Sous methodes
        void spawnWave1(float currentTime, float delay);
        void spawnWave2(float currentTime, float delay);
        void spawnWave3(float currentTime, float delay);
        void spawnWave4(float currentTime, float delay);
        void spawnToxicCorals(float currentTime);
        void spawnRegularEnemies(float currentTime, float delay);
    };

} // namespace Gameplay
