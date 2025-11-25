/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Systems.cpp - ECS Systems implementation
*/

#include "../../include/ECS/Systems.hpp"
#include "../../include/ECS/Components.hpp"
#include <cmath>
#include <iostream>

namespace Systems {

    void AnimationSystem::update(entt::registry& registry)
    {
        auto view = registry.view<Components::Sprite, Components::Animation>();

        for (auto entity : view) {
            auto& sprite = view.get<Components::Sprite>(entity);
            auto& anim = view.get<Components::Animation>(entity);

            if (sprite.total_frames <= 1 || anim.clock.getElapsedTime().asSeconds() < anim.animation_speed) {
                continue;
            }
            switch (anim.type) {
                case Components::Animation::Type::Loop:
                    // Sheet : 0→1→2→3→4→0→...
                    sprite.current_frame = (sprite.current_frame + 1) % sprite.total_frames;
                    break;
                case Components::Animation::Type::PingPong:
                    // Sheet : 0→1→2→3→4→3→2→1→0→...
                    sprite.current_frame += anim.animation_direction;
                    if (sprite.current_frame >= sprite.total_frames - 1) {
                        sprite.current_frame = sprite.total_frames - 1;
                        anim.animation_direction = -1;
                    } else if (sprite.current_frame <= 0) {
                        sprite.current_frame = 0;
                        anim.animation_direction = 1;
                    }
                    break;
            }
            sprite.sprite.setTextureRect(sf::IntRect(
                sprite.current_frame * sprite.frame_width,
                sprite.color_offset_y,
                sprite.frame_width,
                sprite.frame_height
            ));
            anim.clock.restart();
        }
    }

    void RenderSystem::update(entt::registry& registry, sf::RenderWindow& window)
    {
        auto view = registry.view<Components::Position, Components::Sprite>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            auto& sprite_comp = view.get<Components::Sprite>(entity);
            sprite_comp.sprite.setPosition(pos.x, pos.y);
            window.draw(sprite_comp.sprite);
        }
    }

    void ShopMovementSystem::update(entt::registry& registry, float dt, float window_width, float window_height)
    {
        (void)window_height;
        auto view = registry.view<Components::Position, Components::ShopEntity, Components::Sprite>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            auto& shop = view.get<Components::ShopEntity>(entity);
            auto& sprite = view.get<Components::Sprite>(entity);

            shop.movement_time += dt;
            pos.x += shop.horizontal_speed * dt;
            float wave_amplitude = 30.0f;
            float wave_frequency = 3.0f;
            pos.y = shop.base_y + std::sin(shop.movement_time * wave_frequency) * wave_amplitude;
            float sprite_width = sprite.frame_width * sprite.scale;
            if (pos.x > window_width) {
                pos.x = -sprite_width;
            } else if (pos.x + sprite_width < 0) {
                pos.x = window_width;
            }
        }
    }

    void BoundarySystem::update(entt::registry& registry, float window_width, float window_height)
    {
        auto view = registry.view<Components::Position, Components::Sprite>();

        for (auto entity : view) {
            if (registry.any_of<Components::ShopEntity>(entity)) { continue; }
            auto& pos = view.get<Components::Position>(entity);
            auto& sprite = view.get<Components::Sprite>(entity);
            float sprite_width = sprite.frame_width * sprite.scale;
            float sprite_height = sprite.frame_height * sprite.scale;
            if (pos.x < 0) pos.x = 0;
            if (pos.y < 0) pos.y = 0;
            if (pos.x + sprite_width > window_width) pos.x = window_width - sprite_width;
            if (pos.y + sprite_height > window_height) pos.y = window_height - sprite_height;
        }
    }

} // namespace Systems
