/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** Level1.hpp
*/

#pragma once

#include "../../Gameplay/BaseLevel.hpp"

namespace Gameplay
{
    class Level1 : public BaseLevel {
        private:
            bool _initialized;
            bool _completed;

        public:
            Level1();
            ~Level1() override = default;

            void initialize(
                entt::registry& registry,
                std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
            ) override;

            void update(
                entt::registry& registry,
                float deltaTime,
                std::function<void(int32_t id, float x, float y, uint8_t type)> broadcastCallback
            ) override;

            bool isCompleted() const override;
    };

} // namespace Gameplay
