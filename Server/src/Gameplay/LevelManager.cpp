/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** LevelManager.cpp - Implémentation du gestionnaire de niveaux
*/

#include "../../Common/Components.hpp"
#include "../include/Gameplay/LevelManager.hpp"
#include "../include/Gameplay/Levels/Level1.hpp"
#include "../include/Gameplay/Levels/Level2.hpp"
#include "../include/Gameplay/Levels/Level3.hpp"
#include <iostream>

namespace Gameplay {

    LevelManager::LevelManager() : _currentLevel(nullptr), _currentLevelNumber(0), _levelStartTime(0.0f), _totalTime(0.0f), _levelActive(false)
    {
    }

    bool LevelManager::loadLevel(int levelNumber)
    {
        _currentLevel.reset();
        _currentLevelNumber = 0;
        _levelActive = false;
        _levelStartTime = 0.0f;
        switch (levelNumber) {
            case 1:
                _currentLevel = std::make_unique<Level1>();
                break;
            case 2:
                _currentLevel = std::make_unique<Level2>();
                break;
            case 3:
                _currentLevel = std::make_unique<Level3>();
                break;
            default:
                std::cerr << "[LevelManager] Niveau " << levelNumber << " non trouvé!" << std::endl;
                return false;
        }
        _currentLevelNumber = levelNumber;
        std::cout << "[LevelManager] Niveau " << levelNumber << " chargé: " << _currentLevel->getLevelName() << std::endl;
        return true;
    }

    void LevelManager::update(entt::registry& registry, float deltaTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback)
    {
        if (!_currentLevel || !_levelActive) {
            return;
        }
        _totalTime += deltaTime;
        float levelTime = _totalTime - _levelStartTime;
        _currentLevel->update(registry, levelTime, broadcastCallback, bossAnimCallback);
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

    BINARY::GameInfoData LevelManager::getGameInfo(entt::registry& registry) const
    {
        BINARY::GameInfoData info;
        if (_currentLevel && _levelActive) {
            info.level_number = static_cast<uint8_t>(_currentLevelNumber);
            info.current_wave = static_cast<uint8_t>(_currentLevel->getCurrentWave());
            info.total_waves = static_cast<uint8_t>(_currentLevel->getTotalWaves());
            auto enemy_view = registry.view<Components::Enemy>();
            int32_t count = 0;
            for (auto entity : enemy_view) {
                auto* enemy_type = registry.try_get<Components::EnemyTypeComponent>(entity);
                if (enemy_type && enemy_type->type != Components::EnemyType::ToxicCoral) {
                    count++;
                }
            }
            info.enemies_remaining = count;
        } else {
            info.level_number = 0;
            info.current_wave = 0;
            info.total_waves = 0;
            info.enemies_remaining = 0;
        }
        return info;
    }

} // namespace Gameplay
