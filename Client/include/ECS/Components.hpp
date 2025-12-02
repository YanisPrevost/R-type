/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Components.hpp - ECS Components
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "../../../Common/Components.hpp"

namespace Components {

    struct Sprite {
        const sf::Texture* texture;
        sf::Sprite sprite;
        int current_frame;
        int total_frames;
        int frame_width;
        int frame_height;
        int color_offset_y;
        float scale;
        Sprite() : texture(nullptr), current_frame(0), total_frames(1), frame_width(0), frame_height(0), color_offset_y(0), scale(1.0f) {}
    };

    struct Animation {
        enum class Type {Loop, PingPong};

        sf::Clock clock;
        float animation_speed;
        int animation_direction;
        Type type;

        Animation(float speed = 0.1f, Type t = Type::Loop): animation_speed(speed), animation_direction(1), type(t) {}
    };

    struct ShopEntity {
        float movement_time;
        float base_y;
        float horizontal_speed;
        ShopEntity() : movement_time(0.0f), base_y(0.0f), horizontal_speed(0.0f) {}
    };

    // Détermine dans quels états du jeu l'entité doit être visible
    struct RenderLayer {
        enum Layer {
            LOBBY_ONLY = 1 << 0,      // Visible uniquement dans le lobby
            GAME_ONLY = 1 << 1,        // Visible uniquement en jeu
            ALWAYS = LOBBY_ONLY | GAME_ONLY  // Toujours visible
        };
        int visibility_mask;
        RenderLayer(int mask = ALWAYS) : visibility_mask(mask) {}
    };

} // namespace Components
