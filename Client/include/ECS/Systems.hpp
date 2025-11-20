/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Systems.hpp - ECS Systems
*/

#pragma once

#include <entt.hpp>
#include <SFML/Graphics.hpp>

namespace Systems {

    class AnimationSystem {
        public:
            static void update(entt::registry& registry);
    };

    class RenderSystem {
        public:
            static void update(entt::registry& registry, sf::RenderWindow& window);
    };

} // namespace Systems
