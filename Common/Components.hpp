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

    enum class M_Type {
        Basic = 1, // SPACE
        Rocket = 2,  // A
        Heavy = 3  // E
    };

    struct Missile_type {
        M_Type type;
        Missile_type(M_Type t = M_Type::Basic) : type(t) {}
    };

    struct Damage {
        int value;
        Damage(int v = 10) : value(v) {}
    };

    struct Owner {
        int entityId; // ID réseau du joueur propriétaire
        Owner(int id = -1) : entityId(id) {}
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

    enum class EnemyType : uint8_t {
        BASIC = 1,
        SMALL = 2,
        MEDIUM = 3
    };

    struct Enemy_Type {
        EnemyType type;
        Enemy_Type(EnemyType t = EnemyType::BASIC) : type(t) {}
    };

    struct Health {
        int current;
        int max;
        Health(int hp = 100) : current(hp), max(hp) {}
    };

    struct AIPattern {
        float movement_time;      // Temps écoulé pour les calculs de mouvement
        float direction_timer;    // Timer pour changer de direction (ZIGZAG)
        int direction;            // Direction actuelle (1 ou -1)
        AIPattern() : movement_time(0.0f), direction_timer(0.0f), direction(1) {}
    };

    // Tags
    struct Player {};
    struct Missile {};
    struct Enemy {};

} // namespace Components
