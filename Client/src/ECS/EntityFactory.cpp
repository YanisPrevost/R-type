/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** EntityFactory.cpp - Factory implementation
*/

#include "../../include/ECS/EntityFactory.hpp"
#include "../../include/ECS/Components.hpp"
#include <iostream>

namespace EntityFactory {

    static int getColorOffsetFromId(int client_id)
    {
        const int color_offsets[] = {0, 18, 35, 52, 70};
        const int num_colors = 5;

        if (client_id < 1 || client_id > 7) {
            return 0;
        }
        return color_offsets[(client_id - 1) % num_colors];
    }

    entt::entity createPlayerShip(entt::registry& registry, int client_id, float x, float y, const sf::Texture& texture)
    {
        auto entity = registry.create();

        registry.emplace<Components::Position>(entity, x, y);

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

        registry.emplace<Components::Animation>(entity, 0.1f, Components::Animation::Type::PingPong);
        registry.emplace<Components::NetworkId>(entity, client_id);
        registry.emplace<Components::Player>(entity);
        registry.emplace<Components::IsReady>(entity, false);

        return entity;
    }

    entt::entity createShop(entt::registry& registry, float x, float y, const sf::Texture& texture)
    {
        auto entity = registry.create();

        registry.emplace<Components::Position>(entity, x, y);

        auto& sprite = registry.emplace<Components::Sprite>(entity);
        sprite.texture = &texture;
        sprite.sprite.setTexture(*sprite.texture);
        sprite.current_frame = 0;
        sprite.total_frames = 1;
        sprite.frame_width = static_cast<int>(texture.getSize().x);
        sprite.frame_height = static_cast<int>(texture.getSize().y);
        sprite.color_offset_y = 0;
        sprite.scale = 0.4f;
        sprite.sprite.setScale(sprite.scale, sprite.scale);
        sprite.sprite.setTextureRect(sf::IntRect(0, 0, sprite.frame_width, sprite.frame_height));

        auto& shop = registry.emplace<Components::ShopEntity>(entity);
        shop.base_y = y;
        shop.horizontal_speed = -50.0f;
        registry.emplace<Components::RenderLayer>(entity, Components::RenderLayer::LOBBY_ONLY);

        return entity;
    }

} // namespace EntityFactory
