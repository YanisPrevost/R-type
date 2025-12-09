/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Systems.hpp - ECS Systems
*/

#pragma once

#include <entt.hpp>
#include <SFML/Graphics.hpp>
#include <map>
#include <string>

namespace Systems {

    class AnimationSystem {
        public:
            static void update(entt::registry& registry);
    };

    class RenderSystem {
        public:
            static void update(entt::registry& registry, sf::RenderWindow& window, const std::map<int, std::string>& player_names = {}, int filter_mask = 0);
    };

    class ShopMovementSystem {
        public:
            static void update(entt::registry& registry, float dt, float window_width, float window_height);
    };

    class MovementSystem {
        public:
            static void update(entt::registry& registry, float dt);
    };

    class PlayerShipAnimationSystem {
        public:
            static void update(entt::registry& registry, float vertical_input);
    };

    class FlashSystem {
        public:
            static void update(entt::registry& registry);
    };

} // namespace Systems
