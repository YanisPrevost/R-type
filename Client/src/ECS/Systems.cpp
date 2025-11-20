/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Systems.cpp - ECS Systems implementation
*/

#include "../../include/ECS/Systems.hpp"
#include "../../include/ECS/Components.hpp"

namespace Systems {

    void AnimationSystem::update(entt::registry& registry) {
        auto view = registry.view<Components::Sprite, Components::Animation>();
        for (auto entity : view) {
            auto& sprite = view.get<Components::Sprite>(entity);
            auto& anim = view.get<Components::Animation>(entity);

            if (sprite.total_frames > 1 && anim.clock.getElapsedTime().asSeconds() >= anim.animation_speed) {
                sprite.current_frame = (sprite.current_frame + 1) % sprite.total_frames;
                sprite.sprite.setTextureRect(sf::IntRect(
                    sprite.current_frame * sprite.frame_width,
                    sprite.color_offset_y,
                    sprite.frame_width,
                    sprite.frame_height
                ));
                anim.clock.restart();
            }
        }
    }

    void RenderSystem::update(entt::registry& registry, sf::RenderWindow& window) {
        auto view = registry.view<Components::Position, Components::Sprite>();
        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            auto& sprite_comp = view.get<Components::Sprite>(entity);
            sprite_comp.sprite.setPosition(pos.x, pos.y);
            window.draw(sprite_comp.sprite);
        }
    }

} // namespace Systems
