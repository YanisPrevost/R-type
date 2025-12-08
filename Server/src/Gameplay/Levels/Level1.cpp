/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level1.cpp
*/

#include "../../../include/Gameplay/Levels/Level1.hpp"
#include "../../../include/ECS/SpawnSystem.hpp"
#include "../../../Common/Components.hpp"

namespace Gameplay
{
    Level1::Level1()
        : _initialized(false), _completed(false)
    {
    }

    void Level1::initialize(
        entt::registry& registry,
        std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
    )
    {
        if (_initialized) {
            return;
        }

        Systems::SpawnSystem::spawnEnemy(
            registry,
            Components::EnemyType::BASIC,
            800.0f,
            200.0f,
            broadcastCallback
        );

        Systems::SpawnSystem::spawnEnemy(
            registry,
            Components::EnemyType::SMALL,
            900.0f,
            400.0f,
            broadcastCallback
        );

        Systems::SpawnSystem::spawnEnemy(
            registry,
            Components::EnemyType::MEDIUM,
            1000.0f,
            600.0f,
            broadcastCallback
        );

        _initialized = true;
    }

    void Level1::update(
        entt::registry& registry,
        float deltaTime,
        std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
    )
    {
        auto view = registry.view<Components::Enemy>();
        
        if (view.empty()) {
            _completed = true;
        }
    }

    bool Level1::isCompleted() const
    {
        return _completed;
    }

} // namespace Gameplay
