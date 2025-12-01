/*
** EPITECH PROJECT, 2024
** R-Type Server
** File description:
** Mouvement.cpp
*/

#include "../../include/ECS/Systems.hpp"
#include "../../include/ECS/Components.hpp"

namespace Systems {

    void Movement(entt::registry& registry, float deltaTime)
    {
        auto view = registry.view<Components::Position, Components::Velocity>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            const auto& vel = view.get<Components::Velocity>(entity);
            pos.x += vel.vx * deltaTime;
            pos.y += vel.vy * deltaTime;
        }
    }

}