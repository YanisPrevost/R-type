/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** LevelManager.hpp
*/

#pragma once

#include "BaseLevel.hpp"
#include "../../External/entt.hpp"
#include <memory>
#include <functional>
#include <cstdint>

namespace Gameplay
{
    class LevelManager {
        private:
            int _current_level;
            std::unique_ptr<BaseLevel> _active_level;
            bool _level_initialized;

        public:
            LevelManager();
            ~LevelManager();

            void startLevel(
                int level_number,
                entt::registry& registry,
                std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
            );

            void update(
                entt::registry& registry,
                float deltaTime,
                std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
            );

            int getCurrentLevel() const;
            bool isLevelActive() const;
            bool isLevelCompleted() const;

        private:
            std::unique_ptr<BaseLevel> createLevel(int level_number);
    };

} // namespace Gameplay
