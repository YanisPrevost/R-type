/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Common Components
*/

#pragma once

#include <string>

namespace Components {

    // Données pures partagées
    struct Position {
        float x;
        float y;
        Position(float _x = 0.0f, float _y = 0.0f) : x(_x), y(_y) {}
    };

    struct Velocity {
        float vx;
        float vy;
        Velocity(float _vx = 0.0f, float _vy = 0.0f) : vx(_vx), vy(_vy) {}
    };

    struct Hitbox {
        float width;
        float height;
        Hitbox(float w = 0.0f, float h = 0.0f) : width(w), height(h) {}
    };

    struct NetworkId {
        int id;
        NetworkId(int _id = -1) : id(_id) {}
    };

    struct Name {
        std::string value;
        Name(std::string v = "") : value(v) {}
    };

    struct IsReady {
        bool ready;
        IsReady(bool r = false) : ready(r) {}
    };

    // Tags partagés (utiles pour la logique commune)
    struct Player {};
    struct Projectile {};
    struct Enemy {};

} // namespace Components
