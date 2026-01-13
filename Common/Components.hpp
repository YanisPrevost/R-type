/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Common Components
*/

#pragma once

#include <string>
#include <map>
#include <cstdint>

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
        Heavy = 3,  // E
        BossMissile = 4,  // Missile du boss 1
        Laser = 5,  // R - Laser traversant
        Boss2Missile = 6,  // Missile du boss 2
        ChargedMissile = 7  // F - Missile chargé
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
        float offset_x;
        float offset_y;
        Hitbox(float w = 0.0f, float h = 0.0f, float ox = 0.0f, float oy = 0.0f) : width(w), height(h), offset_x(ox), offset_y(oy) {}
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

    struct Health {
        int current;
        int max;
        Health(int hp = 100) : current(hp), max(hp) {}
    };

    struct CollisionCooldown {
        std::map<int32_t, float> last_collision_time;
        float cooldown_duration = 2.0f;
        CollisionCooldown() = default;
    };

    struct Dead {
        Dead() = default;
    };

    enum class EnemyType : uint8_t {
        Basic = 1,      // Ennemi de base
        Fast = 2,       // Ennemi rapide
        Tank = 3,       // Ennemi résistant
        ToxicCoral = 4, // Corail toxique
        Boss = 5,       // Boss de niveau 1
        Boss2 = 6       // Boss de niveau 2
    };

    struct EnemyTypeComponent {
        EnemyType type;
        EnemyTypeComponent(EnemyType t = EnemyType::Basic) : type(t) {}
    };

    struct Shooter {
        float cooldown;
        float timer;
        M_Type missile_type;
        Shooter(float cd = 2.0f, M_Type m = M_Type::Basic) : cooldown(cd), timer(0.0f), missile_type(m) {}
    };

    struct HatData {
        uint8_t hat_id;
        HatData(uint8_t id = 0) : hat_id(id) {}
    };

    struct ShootCooldown {
        std::map<M_Type, float> last_shoot_times;
        std::map<M_Type, float> cooldowns;
        ShootCooldown() {
            last_shoot_times[M_Type::Basic] = -999.0f;
            last_shoot_times[M_Type::Rocket] = -999.0f;
            last_shoot_times[M_Type::Heavy] = -999.0f;
            last_shoot_times[M_Type::Laser] = -999.0f;
            last_shoot_times[M_Type::ChargedMissile] = -999.0f;
            cooldowns[M_Type::Basic] = 0.15f;
            cooldowns[M_Type::Rocket] = 0.50f;
            cooldowns[M_Type::Heavy] = 1.0f;
            cooldowns[M_Type::Laser] = 6.7f;
            cooldowns[M_Type::ChargedMissile] = 10.0f;
        }
    };

    struct ChargeState {
        bool is_charging;
        float charge_start_time;
        ChargeState() : is_charging(false), charge_start_time(0.0f) {}
    };

    enum class CoralOrientation : uint8_t {
        Down = 0,
        Up = 1
    };

    struct CoralOrientationComponent {
        CoralOrientation orientation;
        CoralOrientationComponent(CoralOrientation o = CoralOrientation::Down) : orientation(o) {}
    };

    struct BossSpawnProtection {
        float spawn_time;
        float protection_duration;
        bool animation_started;
        BossSpawnProtection(float time = 0.0f, float duration = 5.0f) : spawn_time(time), protection_duration(duration), animation_started(false) {}
    };

    enum class PowerUpType : uint8_t {
        Heart = 1,       // +HP restoration
        InstantKill = 2, // One-shot kill ability
        Nuke = 3,        // Clear screen of enemies
        Shield = 4       // Temporary invincibility
    };

    struct PowerUpTypeComponent {
        PowerUpType type;
        PowerUpTypeComponent(PowerUpType t = PowerUpType::Heart) : type(t) {}
    };

    struct PowerUpLifetime {
        float spawn_time;
        float lifetime;
        PowerUpLifetime(float spawn = 0.0f, float life = 8.0f) : spawn_time(spawn), lifetime(life) {}
    };

    struct ShieldActive {
        float activation_time;
        float duration;
        ShieldActive(float time = 0.0f, float dur = 5.0f) : activation_time(time), duration(dur) {}
    };

    struct InstantKillActive {
        float activation_time;
        float duration;
        InstantKillActive(float time = 0.0f, float dur = 5.0f) : activation_time(time), duration(dur) {}
    };

    // Tags
    struct Player {};
    struct Missile {};
    struct Enemy {};
    struct PowerUp {};

} // namespace Components
