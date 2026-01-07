/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PowerUpSystem.cpp
*/

#include "../../include/ECS/Systems.hpp"
#include <vector>

namespace Systems {

    std::vector<int32_t> PowerUpLifetimeSystem(entt::registry& registry, float current_time)
    {
        std::vector<int32_t> expired_powerups;
        auto view = registry.view<Components::PowerUp, Components::PowerUpLifetime, Components::NetworkId>();

        for (auto entity : view) {
            auto& lifetime = view.get<Components::PowerUpLifetime>(entity);
            auto& network_id = view.get<Components::NetworkId>(entity);
            // Vérifier si le power-up a expiré
            if (current_time - lifetime.spawn_time >= lifetime.lifetime) {
                expired_powerups.push_back(network_id.id);
                registry.destroy(entity);
            }
        }

        return expired_powerups;
    }

} // namespace Systems
