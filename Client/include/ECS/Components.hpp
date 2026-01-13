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
        std::vector<sf::IntRect> custom_frames;
        Sprite() : texture(nullptr), current_frame(0), total_frames(1), frame_width(0), frame_height(0), color_offset_y(0), scale(1.0f) {}
    };

    struct Animation {
        enum class Type {Loop, PingPong, OneShot};

        sf::Clock clock;
        float animation_speed;
        int animation_direction;
        Type type;
        bool destroyOnEnd;
        bool finished;
        Animation(float speed = 0.1f, Type t = Type::Loop, bool destroy = false): animation_speed(speed), animation_direction(1), type(t), destroyOnEnd(destroy), finished(false) {}
    };

    struct ShopEntity {
        float movement_time;
        float base_y;
        float horizontal_speed;
        ShopEntity() : movement_time(0.0f), base_y(0.0f), horizontal_speed(0.0f) {}
    };

    struct RenderLayer {
        enum Layer {
            LOBBY_ONLY = 1 << 0,      // Visible uniquement dans le lobby
            GAME_ONLY = 1 << 1,        // Visible uniquement en jeu
            ALWAYS = LOBBY_ONLY | GAME_ONLY  // Toujours visible
        };
        int visibility_mask;
        RenderLayer(int mask = ALWAYS) : visibility_mask(mask) {}
    };

    struct VerticalMovementState {
        enum Direction {
            None,
            Up,
            Down
        };
        Direction current_direction;
        Direction previous_direction;
        int target_frame;
        sf::Clock transition_clock;
        float transition_speed;

        VerticalMovementState() :
            current_direction(Direction::None),
            previous_direction(Direction::None),
            target_frame(2),
            transition_speed(0.05f) {}
    };

    struct FlashEffect {
        sf::Clock clock;
        float duration;
        sf::Color flash_color;
        sf::Color original_color;
        bool active;
        FlashEffect(float dur = 0.1f, sf::Color color = sf::Color::Red) : duration(dur), flash_color(color), original_color(sf::Color::White), active(false) {}
    };

    struct HatEntity {
        int owner_client_id;
        sf::Vector2f offset;
        HatEntity(int owner_id = -1) : owner_client_id(owner_id), offset(0.0f, -20.0f) {}
    };

    struct CoralAnimation {
        sf::Clock clock;
        float animation_speed;
        int current_step;
        Components::CoralOrientation orientation;
        const int sequence[8] = {0, 1, 2, 3, 4, 3, 4, 3};
        CoralAnimation(float speed = 0.15f, Components::CoralOrientation orient = Components::CoralOrientation::Down) : animation_speed(speed), current_step(0), orientation(orient) {}
    };

    struct BossAnimation {
        sf::Clock clock;
        float animation_speed;
        int current_step;
        int direction;
        bool initial_done;
        bool animation_started;
        BossAnimation(float speed = 0.25f) : animation_speed(speed), current_step(0), direction(1), initial_done(false), animation_started(false) {}
    };

    struct PowerUpVisualEffect {
        enum class EffectType {
            None,
            ShieldActive,    // Pseudo bleu
            InstantKillActive // Pseudo violet
        };
        EffectType type;
        sf::Clock clock;
        float duration;
        PowerUpVisualEffect(EffectType t = EffectType::None, float dur = 5.0f) : type(t), duration(dur) {}
    };

    struct LaserLifetime {
        float spawn_time;
        float duration;
        LaserLifetime(float time = 0.0f, float dur = 1.0f) : spawn_time(time), duration(dur) {}
    };

    struct ChargingMissileVisual {
        int owner_player_id;
        uint8_t charge_level;  // 1-4
        sf::Vector2f offset;
        ChargingMissileVisual(int owner = -1, uint8_t level = 1)
            : owner_player_id(owner), charge_level(level), offset(50.0f, 0.0f) {}
    };

}
