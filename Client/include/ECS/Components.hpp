/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Components.hpp - ECS Components
*/

#pragma once

#include <SFML/Graphics.hpp>

namespace Components {

    struct Position {
        float x;
        float y;
        Position(float _x = 0.0f, float _y = 0.0f) : x(_x), y(_y) {}
    };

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
        enum class Type { Loop, PingPong};

        sf::Clock clock;
        float animation_speed;
        int animation_direction;
        Type type;

        Animation(float speed = 0.1f, Type t = Type::Loop): animation_speed(speed), animation_direction(1), type(t) {}
    };

    struct NetworkId {
        int client_id;
        NetworkId(int id = -1) : client_id(id) {}
    };

    struct PlayerShip {};
    // struct EnemyShip {}

    struct ShopEntity {
        float movement_time;
        float base_y;
        float horizontal_speed;
        ShopEntity() : movement_time(0.0f), base_y(0.0f), horizontal_speed(0.0f) {}
    };

    struct Velocity {
        float vx;
        float vy;
        Velocity(float _vx = 0.0f, float _vy = 0.0f) : vx(_vx), vy(_vy) {}
    };

} // namespace Components
