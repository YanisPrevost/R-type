/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** EntityFactory.cpp - Factory implementation
*/

#include "../../include/ECS/EntityFactory.hpp"
#include "../../include/ECS/Components.hpp"

namespace EntityFactory {

    static int getColorOffsetFromId(int client_id)
    {
        const int color_offsets[] = {0, 18, 36, 54, 72};
        const int num_colors = 5;

        if (client_id < 1 || client_id > 7) {
            return 0;
        }
        return color_offsets[(client_id - 1) % num_colors];
    }

    entt::entity createPlayerShip(entt::registry& registry, int client_id, float x, float y, const sf::Texture& texture)
    {
        auto entity = registry.create();

        // Position
        registry.emplace<Components::Position>(entity, x, y);

        // Sprite
        auto& image = registry.emplace<Components::Sprite>(entity);
        image.texture = &texture;
        image.sprite.setTexture(*image.texture);
        image.current_frame = 0;
        image.total_frames = 5;
        image.frame_width = 33;
        image.frame_height = 18;
        image.color_offset_y = getColorOffsetFromId(client_id);
        image.scale = 2.0f;
        image.sprite.setScale(image.scale, image.scale);
        image.sprite.setTextureRect(sf::IntRect(0, image.color_offset_y, 33, 18));

        // Animation
        registry.emplace<Components::Animation>(entity, 0.1f);
        // Network ID
        registry.emplace<Components::NetworkId>(entity, client_id);
        // Tag
        registry.emplace<Components::PlayerShip>(entity);
        return entity;
    }

} // namespace EntityFactory
