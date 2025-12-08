/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** LevelManager.cpp
*/

#include "../../include/Gameplay/LevelManager.hpp"
#include "../../include/Gameplay/Levels/Level1.hpp"

namespace Gameplay
{
    LevelManager::LevelManager()
        : _current_level(0), _active_level(nullptr), _level_initialized(false)
    {
    }

    LevelManager::~LevelManager()
    {
    }

    void LevelManager::startLevel(
        int level_number,
        entt::registry& registry,
        std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
    )
    {
        _current_level = level_number;
        _active_level = createLevel(level_number);
        _level_initialized = false;

        if (_active_level) {
            _active_level->initialize(registry, broadcastCallback);
            _level_initialized = true;
        }
    }

    void LevelManager::update(
        entt::registry& registry,
        float deltaTime,
        std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
    )
    {
        if (_active_level && _level_initialized) {
            _active_level->update(registry, deltaTime, broadcastCallback);
        }
    }

    int LevelManager::getCurrentLevel() const
    {
        return _current_level;
    }

    bool LevelManager::isLevelActive() const
    {
        return _active_level != nullptr && _level_initialized;
    }

    bool LevelManager::isLevelCompleted() const
    {
        if (_active_level) {
            return _active_level->isCompleted();
        }
        return false;
    }

    std::unique_ptr<BaseLevel> LevelManager::createLevel(int level_number)
    {
        switch (level_number) {
            case 1:
                return std::make_unique<Level1>();
            default:
                return nullptr;
        }
    }

} // namespace Gameplay
