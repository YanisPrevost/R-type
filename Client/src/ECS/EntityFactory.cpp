/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** EntityFactory.cpp - Factory implementation
*/

#include "../../include/ECS/EntityFactory.hpp"
#include "../../include/ECS/Components.hpp"
#include <iostream>
#include <map>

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
        image.current_frame = 2;
        image.total_frames = 5;
        image.frame_width = 33;
        image.frame_height = 18;
        image.color_offset_y = getColorOffsetFromId(client_id);
        image.scale = 2.0f;
        image.sprite.setScale(image.scale, image.scale);
        image.sprite.setTextureRect(sf::IntRect(2 * 33, image.color_offset_y, 33, 18));
        // Centrer l'origine du sprite pour correspondre à la hitbox serveur
        image.sprite.setOrigin(image.frame_width / 2.0f, image.frame_height / 2.0f);
        registry.emplace<Components::VerticalMovementState>(entity);
        registry.emplace<Components::NetworkId>(entity, client_id);
        registry.emplace<Components::Player>(entity);
        registry.emplace<Components::Health>(entity, 500);
        registry.emplace<Components::IsReady>(entity, false);
        registry.emplace<Components::HatData>(entity, 0);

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

    entt::entity createMissile(entt::registry& registry, float x, float y, int type, float vx, const sf::Texture& texture)
    {
        auto entity = registry.create();
        registry.emplace<Components::Position>(entity, x, y);
        registry.emplace<Components::Velocity>(entity, vx, 0.0f);
        registry.emplace<Components::RenderLayer>(entity, Components::RenderLayer::GAME_ONLY);

        auto& sprite = registry.emplace<Components::Sprite>(entity);
        sprite.texture = &texture;
        sprite.sprite.setTexture(texture);
        sprite.scale = 2.0f;

        if (type == 1) {
            sprite.total_frames = 1;
            sprite.frame_width = texture.getSize().x;
            sprite.frame_height = texture.getSize().y;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, sprite.frame_width, sprite.frame_height));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
        } else if (type == 2) {
            sprite.total_frames = 4;
            sprite.frame_width = 20;
            sprite.frame_height = 6;
            sprite.scale = 3.0f;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 20, 6));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.1f, Components::Animation::Type::PingPong);
        } else if (type == 3) {
            sprite.total_frames = 5;
            sprite.custom_frames = {
                sf::IntRect(0, 0, 16, 12),
                sf::IntRect(16, 0, 16, 12),
                sf::IntRect(32, 0, 32, 12),
                sf::IntRect(64, 0, 32, 12),
                sf::IntRect(96, 0, 48, 12)
            };
            sprite.sprite.setTextureRect(sprite.custom_frames[0]);
            sprite.sprite.setOrigin(16.0f, 6.0f); // Centre du premier frame
            registry.emplace<Components::Animation>(entity, 0.1f, Components::Animation::Type::OneShot);
        } else if (type == 4) {
            sprite.total_frames = 4;
            sprite.frame_width = 23;
            sprite.frame_height = 24;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 23, 24));
            sprite.scale = 4;
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.1f, Components::Animation::Type::Loop);
        } else if (type == 5) {
            sprite.total_frames = 1;
            sprite.frame_width = texture.getSize().x;
            sprite.frame_height = texture.getSize().y;
            sprite.scale = 1.7486f;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, sprite.frame_width, sprite.frame_height));
            sprite.sprite.setOrigin(0.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::LaserLifetime>(entity, 0.0f, 1.0f);
        } else if (type == 6) {
            sprite.total_frames = 8;
            sprite.frame_width = 96;
            sprite.frame_height = 8;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 96, 8));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.1f, Components::Animation::Type::Loop);
        }
        if (vx < 0) {
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            sprite.sprite.setRotation(180.0f);
        }
        if (type == 5) sprite.sprite.setScale(1.7486f, 2.0f);
        if (type == 6) sprite.sprite.setScale(3.0f, 7.0f);
        else sprite.sprite.setScale(sprite.scale, sprite.scale);
        return entity;
    }

    entt::entity createChargedMissile(entt::registry& registry, float x, float y, float vx, uint8_t charge_level, const sf::Texture& texture)
    {
        auto entity = registry.create();
        registry.emplace<Components::Position>(entity, x, y);
        registry.emplace<Components::Velocity>(entity, vx, 0.0f);
        registry.emplace<Components::RenderLayer>(entity, Components::RenderLayer::GAME_ONLY);

        auto& sprite = registry.emplace<Components::Sprite>(entity);
        sprite.texture = &texture;
        sprite.sprite.setTexture(texture);
        sprite.total_frames = 8;
        sprite.frame_width = 15;
        sprite.frame_height = 9;
        sprite.scale = 6.0f;

        int line = (charge_level >= 1 && charge_level <= 4) ? (charge_level - 1) : 0;
        sprite.color_offset_y = line * 9;
        sprite.custom_frames.clear();
        for (int i = 0; i < 8; i++) {
            sprite.custom_frames.push_back(sf::IntRect(i * 15, sprite.color_offset_y, 15, 9));
        }

        sprite.current_frame = 0;
        sprite.sprite.setTextureRect(sprite.custom_frames[0]);
        sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
        registry.emplace<Components::Animation>(entity, 0.08f, Components::Animation::Type::OneShot);
        sprite.sprite.setScale(sprite.scale, sprite.scale);
        if (vx < 0) {
            sprite.sprite.setRotation(180.0f);
        }
        return entity;
    }

    entt::entity createExplosion(entt::registry& registry, float x, float y, int type, const sf::Texture& texture)
    {
        auto entity = registry.create();
        registry.emplace<Components::Position>(entity, x, y);
        registry.emplace<Components::RenderLayer>(entity, Components::RenderLayer::GAME_ONLY);

        auto& sprite = registry.emplace<Components::Sprite>(entity);
        sprite.texture = &texture;
        sprite.sprite.setTexture(texture);

        if (type == 1) {
            sprite.total_frames = 5;
            sprite.frame_width = 32;
            sprite.frame_height = 31;
            sprite.scale = 3.0f;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 32, 31));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.15f, Components::Animation::Type::OneShot, true);
        } else if (type == 2) {
            sprite.total_frames = 4;
            sprite.frame_width = 16;
            sprite.frame_height = 14;
            sprite.scale = 4.0f;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 16, 14));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.15f, Components::Animation::Type::OneShot, true);
        } else if (type == 3) {
            sprite.total_frames = 4;
            sprite.custom_frames = {
                sf::IntRect(0, 0, 25, 42),
                sf::IntRect(25, 0, 34, 42),
                sf::IntRect(59, 0, 42, 42),
                sf::IntRect(101, 0, 49, 42)
            };
            sprite.scale = 2.0f;
            sprite.sprite.setTextureRect(sprite.custom_frames[0]);
            sprite.sprite.setOrigin(25.0f, 21.0f);
            registry.emplace<Components::Animation>(entity, 0.15f, Components::Animation::Type::OneShot, true);
        }
        sprite.sprite.setScale(sprite.scale, sprite.scale);
        return entity;
    }

    entt::entity createEnemy(entt::registry& registry, int32_t network_id, float x, float y, uint8_t type, const std::map<uint8_t, const sf::Texture*>& enemy_textures)
    {
        auto entity = registry.create();
        registry.emplace<Components::Position>(entity, x, y);
        registry.emplace<Components::NetworkId>(entity, network_id);
        registry.emplace<Components::Enemy>(entity);
        registry.emplace<Components::RenderLayer>(entity, Components::RenderLayer::GAME_ONLY);

        Components::EnemyType enemy_type = static_cast<Components::EnemyType>(type);
        registry.emplace<Components::EnemyTypeComponent>(entity, enemy_type);

        auto texture_it = enemy_textures.find(type);
        if (texture_it == enemy_textures.end()) {
            registry.destroy(entity);
            return entt::null;
        }

        auto& sprite = registry.emplace<Components::Sprite>(entity);
        sprite.texture = texture_it->second;
        sprite.current_frame = 0;
        sprite.color_offset_y = 0;
        sprite.sprite.setTexture(*sprite.texture);
        sprite.scale = 2.5f;

        if (enemy_type == Components::EnemyType::Basic) {
            sprite.total_frames = 7;
            sprite.frame_width = 21;
            sprite.frame_height = 24;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 21, 24));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.1f, Components::Animation::Type::PingPong);
        } else if (enemy_type == Components::EnemyType::Fast) {
            sprite.total_frames = 16;
            sprite.frame_width = 33;
            sprite.frame_height = 34;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 33, 34));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.08f, Components::Animation::Type::Loop);
        } else if (enemy_type == Components::EnemyType::Tank) {
            sprite.total_frames = 6;
            sprite.frame_width = 33;
            sprite.frame_height = 29;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 33, 29));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.12f, Components::Animation::Type::Loop);
        } else if (enemy_type == Components::EnemyType::ToxicCoral) {
            sprite.total_frames = 5;
            sprite.frame_width = 62;
            sprite.frame_height = 24;
            sprite.scale = 5.0f;
            Components::CoralOrientation orientation;
            int y_offset;
            if (y > 700.0f) {
                orientation = Components::CoralOrientation::Up;
                y_offset = 25;
            } else {
                orientation = Components::CoralOrientation::Down;
                y_offset = 0;
            }
            sprite.color_offset_y = y_offset;
            sprite.sprite.setTextureRect(sf::IntRect(0, y_offset, 62, 24));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::CoralAnimation>(entity, 0.15f, orientation);
        } else if (enemy_type == Components::EnemyType::Boss) {
            sprite.total_frames = 8;
            sprite.frame_width = 155;
            sprite.frame_height = 204;
            sprite.scale = 2.5f;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 155, 204));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::BossAnimation>(entity, 0.35f);
        } else if (enemy_type == Components::EnemyType::Boss2) {
            sprite.total_frames = 5;
            sprite.frame_width = 64;
            sprite.frame_height = 64;
            sprite.scale = 6.0f;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 64, 64));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.15f, Components::Animation::Type::PingPong);
        }
        sprite.sprite.setScale(sprite.scale, sprite.scale);

        return entity;
    }

    entt::entity createPowerUp(entt::registry& registry, int32_t network_id, float x, float y, uint8_t type, const std::map<uint8_t, const sf::Texture*>& powerup_textures)
    {
        auto entity = registry.create();
        registry.emplace<Components::Position>(entity, x, y);
        registry.emplace<Components::NetworkId>(entity, network_id);
        registry.emplace<Components::PowerUp>(entity);
        registry.emplace<Components::RenderLayer>(entity, Components::RenderLayer::GAME_ONLY);

        Components::PowerUpType powerup_type = static_cast<Components::PowerUpType>(type);
        registry.emplace<Components::PowerUpTypeComponent>(entity, powerup_type);

        auto texture_it = powerup_textures.find(type);
        if (texture_it == powerup_textures.end()) {
            registry.destroy(entity);
            return entt::null;
        }

        auto& sprite = registry.emplace<Components::Sprite>(entity);
        sprite.texture = texture_it->second;
        sprite.current_frame = 0;
        sprite.color_offset_y = 0;
        sprite.sprite.setTexture(*sprite.texture);
        sprite.scale = 2.0f;

        if (powerup_type == Components::PowerUpType::Heart) {
            sprite.total_frames = 14;
            sprite.frame_width = 20;
            sprite.frame_height = 20;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 20, 20));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.08f, Components::Animation::Type::Loop);
        } else if (powerup_type == Components::PowerUpType::InstantKill) {
            sprite.total_frames = 27;
            sprite.frame_width = 17;
            sprite.frame_height = 14;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 17, 14));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.08f, Components::Animation::Type::Loop);
        } else if (powerup_type == Components::PowerUpType::Nuke) {
            sprite.total_frames = 12;
            sprite.frame_width = 17;
            sprite.frame_height = 8;
            sprite.scale = 3.0f;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 17, 8));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.1f, Components::Animation::Type::PingPong);
        } else if (powerup_type == Components::PowerUpType::Shield) {
            sprite.total_frames = 12;
            sprite.frame_width = 16;
            sprite.frame_height = 16;
            sprite.sprite.setTextureRect(sf::IntRect(0, 0, 16, 16));
            sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
            registry.emplace<Components::Animation>(entity, 0.08f, Components::Animation::Type::Loop);
        }
        sprite.sprite.setScale(sprite.scale, sprite.scale);
        return entity;
    }

} // namespace EntityFactory

