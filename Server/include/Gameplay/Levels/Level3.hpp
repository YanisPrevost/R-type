/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level3.hpp - Niveau difficile
*/

#pragma once

#include "../ILevel.hpp"
#include <vector>

namespace Gameplay {

class Level3 : public ILevel {

    private:
        std::vector<EnemySpawnDefinition> _spawnQueue;
        int32_t _nextEnemyId;
        bool _completed;

    public:
        Level3();
        ~Level3() override = default;

        void update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback) override;
        int getLevelNumber() const override { return 3; }
        const char* getLevelName() const override { return "Level 3 - Chaos Total"; }
        void reset() override;
        bool isCompleted() const override { return _completed; }

    private:
        void initializeSpawnQueue();
    };

} // namespace Gameplay
