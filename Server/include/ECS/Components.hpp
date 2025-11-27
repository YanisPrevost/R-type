/*
** EPITECH PROJECT, 2024
** R-Type Server
** File description:
** Components.hpp
*/

#pragma once

namespace Components {

    struct Position {
        float x;
        float y;
    };

    struct Name {
        std::string value;
    };

    struct Velocity {
        float vx;
        float vy;
    };

    struct Hitbox {
        float width;
        float height;
    };

    struct NetworkId {
        int id;
    };

    struct Player {};
    struct Projectile {};
    struct Enemy {};

} // namespace Components
