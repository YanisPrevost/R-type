/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** BaseLevel.hpp
*/

#pragma once

#include "../../External/entt.hpp"
#include <functional>
#include <cstdint>

namespace Gameplay
{
    class BaseLevel {
        public:
            virtual ~BaseLevel() = default;

            virtual void initialize(
                entt::registry& registry,
                std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
            ) = 0;

            virtual void update(
                entt::registry& registry,
                float deltaTime,
                std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
            ) = 0;

            virtual bool isCompleted() const = 0;
    };

} // namespace Gameplay
