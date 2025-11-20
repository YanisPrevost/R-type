/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** EntityFactory.cpp - Factory implementation
*/

#include "../../include/ECS/EntityFactory.hpp"
#include "../../include/ECS/Components.hpp"

namespace EntityFactory {

    static int getColorOffsetFromId(int client_id) {
        const int color_offsets[] = {0, 18, 36, 54, 72};
        const int num_colors = 5;
        if (client_id < 1 || client_id > 7) {
            return 0;
        }
        return color_offsets[(client_id - 1) % num_colors];
    }

    entt::entity createPlayerShip(entt::registry& registry, int client_id, float x, float y, const sf::Texture& texture) {
        auto entity = registry.create();

        // Position
        registry.emplace<Components::Position>(entity, x, y);

        // Sprite avec animation
        auto& sprite = registry.emplace<Components::Sprite>(entity);
        sprite.texture = &texture;
        sprite.sprite.setTexture(*sprite.texture);
        sprite.current_frame = 0;
        sprite.total_frames = 5;
        sprite.frame_width = 33;
        sprite.frame_height = 18;
        sprite.color_offset_y = getColorOffsetFromId(client_id);
        sprite.scale = 2.0f;
        sprite.sprite.setScale(sprite.scale, sprite.scale);
        sprite.sprite.setTextureRect(sf::IntRect(0, sprite.color_offset_y, 33, 18));

        // Animation
        registry.emplace<Components::Animation>(entity, 0.1f);
        // Network ID
        registry.emplace<Components::NetworkId>(entity, client_id);
        // Tag
        registry.emplace<Components::PlayerShip>(entity);
        return entity;
    }

} // namespace EntityFactory
