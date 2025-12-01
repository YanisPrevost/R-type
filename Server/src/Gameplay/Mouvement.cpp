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

    void Movement(entt::registry& registry, float deltaTime)
    {
        auto view = registry.view<Components::Position, Components::Velocity>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            const auto& vel = view.get<Components::Velocity>(entity);

            pos.x += vel.vx * deltaTime;
            pos.y += vel.vy * deltaTime;

            // Gestion des limites de la map pour les Joueurs uniquement
            if (registry.all_of<Components::Player>(entity) && registry.all_of<Components::Hitbox>(entity)) {
                const auto& hitbox = registry.get<Components::Hitbox>(entity);

                // Clamp X (gauche et droite)
                if (pos.x < 0.0f) pos.x = 0.0f;
                else if (pos.x + hitbox.width > MAP_WIDTH) pos.x = MAP_WIDTH - hitbox.width;

                // Clamp Y (haut et bas)
                if (pos.y < 0.0f) pos.y = 0.0f;
                else if (pos.y + hitbox.height > MAP_HEIGHT) pos.y = MAP_HEIGHT - hitbox.height;
            }
        }
    }

}