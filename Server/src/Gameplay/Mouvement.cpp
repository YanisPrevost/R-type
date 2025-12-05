/*
** EPITECH PROJECT, 2024
** R-Type Server
** File description:
** Mouvement.cpp
*/

#include "../../include/ECS/Systems.hpp"
#include "../../Common/Components.hpp"
#include "../../include/ServerCore.hpp"

namespace Systems {

    std::vector<entt::entity> Movement(entt::registry& registry, float deltaTime)
    {
        std::vector<entt::entity> to_destroy;
        auto view = registry.view<Components::Position, Components::Velocity>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            const auto& vel = view.get<Components::Velocity>(entity);

            pos.x += vel.vx * deltaTime;
            pos.y += vel.vy * deltaTime;

            if (registry.all_of<Components::Player>(entity) && registry.all_of<Components::Hitbox>(entity)) {
                const auto& hitbox = registry.get<Components::Hitbox>(entity);
                if (pos.x < 0.0f) pos.x = 0.0f;
                else if (pos.x + hitbox.width > ServerConfig::MAP_WIDTH) pos.x = ServerConfig::MAP_WIDTH - hitbox.width;
                if (pos.y < 0.0f) pos.y = 0.0f;
                else if (pos.y + hitbox.height > ServerConfig::MAP_HEIGHT) pos.y = ServerConfig::MAP_HEIGHT - hitbox.height;
            }

            if (registry.all_of<Components::Missile>(entity)) {
                if (pos.x < -100.0f || pos.x > ServerConfig::MAP_WIDTH + 100.0f || pos.y < -100.0f || pos.y > ServerConfig::MAP_HEIGHT + 100.0f) {
                    to_destroy.push_back(entity);
                }
            }
        }
        return to_destroy;
    }

}