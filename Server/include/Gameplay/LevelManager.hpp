/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** LevelManager.hpp - Gestionnaire de niveaux
*/

#pragma once

#include "ILevel.hpp"
#include "../../External/entt.hpp"
#include "../../Common/BinaryProtocol.hpp"
#include <memory>
#include <functional>

namespace Gameplay {

class LevelManager {
    private:
        std::unique_ptr<ILevel> _currentLevel;
        int _currentLevelNumber;
        float _levelStartTime;
        float _totalTime;
        bool _levelActive;

    public:
        LevelManager();
        ~LevelManager() = default;

        bool loadLevel();
        void update(entt::registry& registry, float deltaTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback = nullptr, BroadcastEnemyDestroyCallback destroyCallback = nullptr);
        void updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback);
        void startLevel();
        void stopLevel();
        bool isLevelActive() const { return _levelActive; }
        int getCurrentLevelNumber() const { return _currentLevelNumber; }
        bool hasLevel() const { return _currentLevel != nullptr; }
        ILevel* getCurrentLevel() { return _currentLevel.get(); }
        void resetCurrentLevel();
        BINARY::GameInfoData getGameInfo() const;
    };

} // namespace Gameplay
