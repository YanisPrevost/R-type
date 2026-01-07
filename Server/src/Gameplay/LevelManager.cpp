/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** LevelManager.cpp - Implémentation du gestionnaire de niveaux
*/

#include "../../Common/Components.hpp"
#include "../include/Gameplay/LevelManager.hpp"
#include "../include/Gameplay/Levels/InfiniteLevel.hpp"
#include <iostream>

namespace Gameplay {

    LevelManager::LevelManager() : _currentLevel(nullptr), _currentLevelNumber(0), _levelStartTime(0.0f), _totalTime(0.0f), _levelActive(false)
    {
    }

    bool LevelManager::loadLevel()
    {
        _currentLevel.reset();
        _currentLevelNumber = 0;
        _levelActive = false;
        _levelStartTime = 0.0f;

        _currentLevel = std::make_unique<InfiniteLevel>();
        _currentLevelNumber = 1;
        std::cout << "[LevelManager] Mode Infini chargé: " << _currentLevel->getLevelName() << std::endl;
        return true;
    }

    void LevelManager::update(entt::registry& registry, float deltaTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback, BroadcastEnemyDestroyCallback destroyCallback, BroadcastPowerUpSpawnCallback powerUpCallback, BroadcastPowerUpDespawnCallback despawnCallback)
    {
        if (!_currentLevel || !_levelActive) {
            return;
        }
        _totalTime += deltaTime;
        float levelTime = _totalTime - _levelStartTime;
        _currentLevel->update(registry, levelTime, broadcastCallback, bossAnimCallback, destroyCallback, powerUpCallback, despawnCallback);
    }

    void LevelManager::updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback)
    {
        if (!_currentLevel || !_levelActive) {
            return;
        }
        _currentLevel->updateEnemyShooting(registry, deltaTime, registerCallback);
    }

    void LevelManager::startLevel()
    {
        if (!_currentLevel) {
            std::cerr << "[LevelManager] Impossible de démarrer: aucun niveau chargé!" << std::endl;
            return;
        }
        _levelActive = true;
        _levelStartTime = _totalTime;
        std::cout << "[LevelManager] Niveau " << _currentLevelNumber << " démarré!" << std::endl;
    }

    void LevelManager::stopLevel()
    {
        _levelActive = false;
        std::cout << "[LevelManager] Niveau arrêté." << std::endl;
    }

    void LevelManager::resetCurrentLevel()
    {
        if (_currentLevel) {
            _currentLevel->reset();
            _levelStartTime = _totalTime;
            std::cout << "[LevelManager] Niveau " << _currentLevelNumber << " réinitialisé." << std::endl;
        }
    }

    void LevelManager::setPlayerCount(int playerCount)
    {
        if (_currentLevel) {
            _currentLevel->setPlayerCount(playerCount);
        }
    }

    BINARY::GameInfoData LevelManager::getGameInfo() const
    {
        BINARY::GameInfoData info;
        if (_currentLevel && _levelActive) {
            // Mode infini : affichage du temps et ennemis tués
            float elapsed_time = _totalTime - _levelStartTime;
            info.elapsed_time = static_cast<uint32_t>(elapsed_time);
            info.enemies_killed = _currentLevel->getEnemiesKilled();
        } else {
            info.elapsed_time = 0;
            info.enemies_killed = 0;
        }
        return info;
    }

} // namespace Gameplay
