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
    public:
        Level1();
        ~Level1() override = default;
        void update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback) override;
        int getLevelNumber() const override { return 1; }
        const char* getLevelName() const override { return "Level 1 - Formation de Base"; }
        void reset() override;
        bool isCompleted() const override { return _completed; }
    private:
        void initializeSpawnQueue();
    };

} // namespace Gameplay
