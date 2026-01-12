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
#include "Components.hpp"

namespace Systems {

    class AnimationSystem {
        public:
            static void update(entt::registry& registry);
    };

    class RenderSystem {
        public:
            static void update(entt::registry& registry, sf::RenderWindow& window, const std::map<int, std::string>& player_names = {}, int filter_mask = 0, bool hide_shop_entities = false);
        private:
            static void updateHatPositions(entt::registry& registry);
            static void renderSprites(entt::registry& registry, sf::RenderWindow& window, int filter_mask, bool hide_shop_entities);
            static void renderHats(entt::registry& registry, sf::RenderWindow& window, int filter_mask);
            static void renderPlayerInfo(entt::registry& registry, sf::RenderWindow& window, const std::map<int, std::string>& player_names, int filter_mask, sf::Font& font);
            static sf::Color getPlayerNameColor(entt::registry& registry, entt::entity entity, int filter_mask);
            static void renderPlayerName(sf::RenderWindow& window, const std::string& name, const Components::Position& pos, const Components::Sprite& sprite, sf::Color color, sf::Font& font);
            static void renderPlayerHealth(sf::RenderWindow& window, entt::registry& registry, entt::entity entity, const Components::Position& pos, const Components::Sprite& sprite, sf::Font& font);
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
            static void update(entt::registry& registry, float vertical_input, int client_id);
    };

    class VerticalMovementSystem {
        public:
            static void update(entt::registry& registry);
    };
    class FlashSystem {
        public:
            static void update(entt::registry& registry);
    };

    class CoralAnimationSystem {
        public:
            static void update(entt::registry& registry);
    };

    class BossAnimationSystem {
        public:
            static void update(entt::registry& registry);
    };

    class LaserLifetimeSystem {
        public:
            static void update(entt::registry& registry, float deltaTime);
    };

} // namespace Systems
