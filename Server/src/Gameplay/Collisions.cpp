/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** Collisions.cpp - Système de détection de collision
*/

#include "../../include/Gameplay/CollisionSystem.hpp"
#include <algorithm>

namespace Systems {

    bool CollisionSystem::checkAABBCollision(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2)
    {
        return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
    }

    CollisionSystem::CollisionSystem(entt::registry& registry, CollisionCallback callback) : _registry(registry), _callback(callback)
    {
    }

    void CollisionSystem::processMissileEnemyCollision(entt::entity missile_entity, entt::entity enemy_entity, const Components::Position& missile_pos, const Components::Hitbox& missile_hitbox, const Components::Missile_type& missile_type, const Components::NetworkId& missile_net_id)
        {
            auto& enemy_pos = _registry.get<Components::Position>(enemy_entity);
            const auto& enemy_hitbox = _registry.get<Components::Hitbox>(enemy_entity);
            auto& enemy_health = _registry.get<Components::Health>(enemy_entity);
            const auto& enemy_net_id = _registry.get<Components::NetworkId>(enemy_entity);

            if (!checkAABBCollision(missile_pos.x, missile_pos.y, missile_hitbox.width, missile_hitbox.height, enemy_pos.x, enemy_pos.y, enemy_hitbox.width, enemy_hitbox.height)) {
                return;
            }
            applyDamage(missile_entity, enemy_health);
            notifyEnemyHit(enemy_net_id.id, missile_net_id.id, missile_type, enemy_health, enemy_pos);
            _missiles_to_destroy.push_back(missile_entity);
            if (enemy_health.current <= 0) {
                _enemies_to_destroy.push_back(enemy_entity);
            }
        }

    void CollisionSystem::applyDamage(entt::entity missile_entity, Components::Health& enemy_health)
    {
        auto* damage_comp = _registry.try_get<Components::Damage>(missile_entity);
        int damage = damage_comp ? damage_comp->value : 10;

        enemy_health.current -= damage;
        if (enemy_health.current < 0) {
            enemy_health.current = 0;
        }
    }

    void CollisionSystem::notifyEnemyHit(int32_t enemy_id, int32_t missile_id, const Components::Missile_type& missile_type, const Components::Health& enemy_health, const Components::Position& enemy_pos)
 {
        if (!_callback)
            return;
        BINARY::EnemyHitData hit_data;
        hit_data.enemy_id = enemy_id;
        hit_data.missile_id = missile_id;
        hit_data.missile_type = static_cast<uint8_t>(missile_type.type);
        hit_data.remaining_hp = enemy_health.current;
        hit_data.x = enemy_pos.x;
        hit_data.y = enemy_pos.y;

        _callback(hit_data);
    }

    void CollisionSystem::checkMissileCollisions()
    {
        auto missile_view = _registry.view<Components::Missile, Components::Position, Components::Hitbox, Components::Missile_type, Components::NetworkId>();
        auto enemy_view = _registry.view<Components::Enemy, Components::Position, Components::Hitbox, Components::Health, Components::NetworkId>();

        for (auto missile_entity : missile_view) {
            const auto& missile_pos = missile_view.get<Components::Position>(missile_entity);
            const auto& missile_hitbox = missile_view.get<Components::Hitbox>(missile_entity);
            const auto& missile_type = missile_view.get<Components::Missile_type>(missile_entity);
            const auto& missile_net_id = missile_view.get<Components::NetworkId>(missile_entity);

            for (auto enemy_entity : enemy_view) {
                processMissileEnemyCollision(missile_entity, enemy_entity, missile_pos, missile_hitbox, missile_type, missile_net_id);
                if (std::find(_missiles_to_destroy.begin(), _missiles_to_destroy.end(), missile_entity) != _missiles_to_destroy.end()) {
                    break;
                }
            }
        }
    }

    void CollisionSystem::destroyMarkedEntities()
    {
        for (auto entity : _missiles_to_destroy) {
            if (_registry.valid(entity)) {
                _registry.destroy(entity);
            }
        }
        for (auto entity : _enemies_to_destroy) {
            if (_registry.valid(entity)) {
                _registry.destroy(entity);
            }
        }
    }

    void CollisionSystem::process()
    {
        _missiles_to_destroy.clear();
        _enemies_to_destroy.clear();
        checkMissileCollisions();
        destroyMarkedEntities();
    }

    void CollisionDetection(entt::registry& registry, CollisionCallback callback)
    {
        CollisionSystem system(registry, callback);
        system.process();
    }

} // namespace Systems