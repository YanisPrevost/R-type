/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** PowerUpEffects.cpp - Gestion des effets des power-ups
*/

#include "../../include/ECS/Systems.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include "../../Common/Components.hpp"
#include <iostream>

namespace Systems {

    void ApplyPowerUpEffect(entt::registry& registry, int32_t player_id, Components::PowerUpType powerup_type, float current_time, std::function<void(int32_t)> broadcastEnemyDestroy, std::function<void(entt::entity)> onEnemyKilled)
    {
        // Trouver le joueur
        auto player_view = registry.view<Components::Player, Components::NetworkId>();
        entt::entity player_entity = entt::null;

        for (auto entity : player_view) {
            const auto& net_id = player_view.get<Components::NetworkId>(entity);
            if (net_id.id == player_id) {
                player_entity = entity;
                break;
            }
        }

        switch (powerup_type) {
            case Components::PowerUpType::Heart: {
                if (registry.all_of<Components::Health>(player_entity)) {
                    auto& health = registry.get<Components::Health>(player_entity);
                    health.current = std::min(health.current + 100, health.max);
                    std::cout << "[PowerUp] Player " << player_id << " restored 100 HP (current: " << health.current << "/" << health.max << ")" << std::endl;
                }
                break;
            }

            case Components::PowerUpType::InstantKill: {
                // Activer l'instant kill pendant 5 secondes
                if (registry.all_of<Components::InstantKillActive>(player_entity)) {
                    auto& instant_kill = registry.get<Components::InstantKillActive>(player_entity);
                    instant_kill.activation_time = current_time;
                } else {
                    registry.emplace<Components::InstantKillActive>(player_entity, current_time, 5.0f);
                }
                std::cout << "[PowerUp] Player " << player_id << " activated Instant Kill for 5 seconds" << std::endl;
                break;
            }

            case Components::PowerUpType::Shield: {
                // Activer le shield pendant 5 secondes
                if (registry.all_of<Components::ShieldActive>(player_entity)) {
                    auto& shield = registry.get<Components::ShieldActive>(player_entity);
                    shield.activation_time = current_time;
                } else {
                    registry.emplace<Components::ShieldActive>(player_entity, current_time, 5.0f);
                }
                std::cout << "[PowerUp] Player " << player_id << " activated Shield for 5 seconds" << std::endl;
                break;
            }

            case Components::PowerUpType::Nuke: {
                // Détruire tous les ennemis sauf les boss
                auto enemy_view = registry.view<Components::Enemy, Components::EnemyTypeComponent, Components::NetworkId>();
                std::vector<entt::entity> enemies_to_destroy;

                for (auto enemy_entity : enemy_view) {
                    const auto& enemy_type = enemy_view.get<Components::EnemyTypeComponent>(enemy_entity);
                    if (enemy_type.type != Components::EnemyType::Boss && enemy_type.type != Components::EnemyType::Boss2) {
                        enemies_to_destroy.push_back(enemy_entity);
                    }
                }

                for (auto enemy_entity : enemies_to_destroy) {
                    const auto& net_id = registry.get<Components::NetworkId>(enemy_entity);
                    if (broadcastEnemyDestroy) {
                        broadcastEnemyDestroy(net_id.id);
                    }
                    if (onEnemyKilled) { onEnemyKilled(enemy_entity); }
                    registry.destroy(enemy_entity);
                }

                std::cout << "[PowerUp] Player " << player_id << " used Nuke! Destroyed " << enemies_to_destroy.size() << " enemies" << std::endl;
                break;
            }
        }
    }

    void UpdatePowerUpEffects(entt::registry& registry, float current_time)
    {
        // Gérer l'expiration des shields
        auto shield_view = registry.view<Components::ShieldActive>();
        std::vector<entt::entity> expired_shields;

        for (auto entity : shield_view) {
            const auto& shield = shield_view.get<Components::ShieldActive>(entity);
            if (current_time - shield.activation_time >= shield.duration) {
                expired_shields.push_back(entity);
            }
        }

        for (auto entity : expired_shields) {
            registry.remove<Components::ShieldActive>(entity);
            if (auto net_id = registry.try_get<Components::NetworkId>(entity)) {
                std::cout << "[PowerUp] Shield expired for player " << net_id->id << std::endl;
            }
        }

        // Gérer l'expiration des instant kills
        auto instant_kill_view = registry.view<Components::InstantKillActive>();
        std::vector<entt::entity> expired_instant_kills;

        for (auto entity : instant_kill_view) {
            const auto& instant_kill = instant_kill_view.get<Components::InstantKillActive>(entity);
            if (current_time - instant_kill.activation_time >= instant_kill.duration) {
                expired_instant_kills.push_back(entity);
            }
        }

        for (auto entity : expired_instant_kills) {
            registry.remove<Components::InstantKillActive>(entity);
            if (auto net_id = registry.try_get<Components::NetworkId>(entity)) {
                std::cout << "[PowerUp] Instant Kill expired for player " << net_id->id << std::endl;
            }
        }
    }

} // namespace Systems
