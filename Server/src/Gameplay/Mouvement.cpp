/*
** EPITECH PROJECT, 2024
** R-Type Server
** File description:
** Mouvement.cpp
*/

#include "../../include/ECS/Systems.hpp"
#include "../../Common/Components.hpp"
#include "../../include/ServerCore.hpp"
#include <random>
#include <cmath>

namespace Systems {

    std::vector<entt::entity> Movement(entt::registry& registry, float deltaTime)
    {
        std::vector<entt::entity> to_destroy;
        auto view = registry.view<Components::Position, Components::Velocity>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            const auto& vel = view.get<Components::Velocity>(entity);

            pos.x += vel.vx * deltaTime;
            pos.y += vel.vy * deltaTime;

            if (registry.all_of<Components::Player>(entity) && registry.all_of<Components::Hitbox>(entity)) {
                const auto& hitbox = registry.get<Components::Hitbox>(entity);
                if (pos.x < 0.0f) pos.x = 0.0f;
                else if (pos.x + hitbox.width > ServerConfig::MAP_WIDTH) pos.x = ServerConfig::MAP_WIDTH - hitbox.width;
                if (pos.y < 0.0f) pos.y = 0.0f;
                else if (pos.y + hitbox.height > ServerConfig::MAP_HEIGHT) pos.y = ServerConfig::MAP_HEIGHT - hitbox.height;
            }

            if (registry.all_of<Components::Missile>(entity)) {
                if (pos.x < -100.0f || pos.x > ServerConfig::MAP_WIDTH + 100.0f || pos.y < -100.0f || pos.y > ServerConfig::MAP_HEIGHT + 100.0f) {
                    to_destroy.push_back(entity);
                }
            }
        }
        return to_destroy;
    }

    void updateEnemyPosition(Components::Position& pos, const Components::Velocity& vel, float deltaTime)
    {
        pos.x += vel.vx * deltaTime;
        pos.y += vel.vy * deltaTime;
    }

    void applyRandomDirectionChange(Components::Velocity& vel)
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_real_distribution<float> change_dir(0.0f, 1.0f);
        static std::uniform_real_distribution<float> angle_dist(-0.5f, 0.5f);

        if (change_dir(gen) < 0.02f) {
            float currentSpeed = std::sqrt(vel.vx * vel.vx + vel.vy * vel.vy);
            float angleChange = angle_dist(gen);
            float currentAngle = std::atan2(vel.vy, vel.vx);
            float newAngle = currentAngle + angleChange;
            vel.vx = currentSpeed * std::cos(newAngle);
            vel.vy = currentSpeed * std::sin(newAngle);
        }
    }

    void handleEnemyBoundaries(entt::entity entity, entt::registry& registry, Components::Position& pos, Components::Velocity& vel)
    {
        // Vérifier si c'est un boss pour exclure du clamping X
        bool isBoss = false;
        if (registry.all_of<Components::EnemyTypeComponent>(entity)) {
            auto& enemyType = registry.get<Components::EnemyTypeComponent>(entity);
            isBoss = (enemyType.type == Components::EnemyType::Boss || enemyType.type == Components::EnemyType::Boss2);
        }

        // X boundaries
        if (pos.x > 1000.0f) {
            if (isBoss) {
                if (pos.x > ServerConfig::MAP_WIDTH + 400.0f) {
                    pos.x = ServerConfig::MAP_WIDTH + 400.0f;
                    vel.vx = -std::abs(vel.vx);
                }
            } else {
                if (pos.x > ServerConfig::MAP_WIDTH - 50.0f) {
                    pos.x = ServerConfig::MAP_WIDTH - 50.0f;
                    vel.vx = -std::abs(vel.vx);
                }
            }
        } else {
            if (vel.vx < 0) {
                vel.vx = -vel.vx * 0.8f;
            }
        }
        // Y boundaries
        if (isBoss) {
            if (pos.y < 0.0f) {
                pos.y = 0.0f;
                vel.vy = std::abs(vel.vy);
            } else if (pos.y > 700.0f) {
                pos.y = 700.0f;
                vel.vy = -std::abs(vel.vy);
            }
        } else if (pos.y < 50.0f) {
            if (!registry.all_of<Components::EnemyTypeComponent>(entity) ||
                registry.get<Components::EnemyTypeComponent>(entity).type != Components::EnemyType::ToxicCoral) {
                pos.y = 50.0f;
                vel.vy = std::abs(vel.vy);
            }
        } else if (pos.y > 1000.0f) {
            if (!registry.all_of<Components::EnemyTypeComponent>(entity) ||
                registry.get<Components::EnemyTypeComponent>(entity).type != Components::EnemyType::ToxicCoral) {
                pos.y = 1000.0f;
                vel.vy = -std::abs(vel.vy);
            }
        }
    }

    void EnemyMovement(entt::registry& registry, float deltaTime)
    {
        auto view = registry.view<Components::Enemy, Components::Position, Components::Velocity>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            auto& vel = view.get<Components::Velocity>(entity);

            updateEnemyPosition(pos, vel, deltaTime);
            applyRandomDirectionChange(vel);
            handleEnemyBoundaries(entity, registry, pos, vel);
        }
    }
}