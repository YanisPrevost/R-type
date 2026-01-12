/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** Collisions.cpp - Système de détection de collision
*/

#include "../../include/Gameplay/CollisionSystem.hpp"
#include "../../include/ServerConfig.hpp"
#include <algorithm>
#include <iostream>
#include <chrono>

namespace Systems {

    bool CollisionSystem::checkAABBCollision(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2)
    {
        return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
    }

    CollisionSystem::CollisionSystem(entt::registry& registry, CollisionCallback callback, PlayerCollisionCallback playerCallback, PlayerDeathCallback deathCallback, MissileDispawnCallback missileDispawnCallback, EnemyKilledCallback enemyKilledCallback, PowerUpCollectCallback powerUpCollectCallback, bool friendly_fire_enabled)
        : _registry(registry), _callback(callback), _player_callback(playerCallback), _death_callback(deathCallback), _missile_despawn_callback(missileDispawnCallback), _enemy_killed_callback(enemyKilledCallback), _powerup_collect_callback(powerUpCollectCallback), _friendly_fire_enabled(friendly_fire_enabled)
    {
    }

    void CollisionSystem::processMissileEnemyCollision(entt::entity missile_entity, entt::entity enemy_entity, const Components::Position& missile_pos, const Components::Hitbox& missile_hitbox, const Components::Missile_type& missile_type, const Components::NetworkId& missile_net_id)
    {
        auto& enemy_pos = _registry.get<Components::Position>(enemy_entity);
        const auto& enemy_hitbox = _registry.get<Components::Hitbox>(enemy_entity);
        auto& enemy_health = _registry.get<Components::Health>(enemy_entity);
        const auto& enemy_net_id = _registry.get<Components::NetworkId>(enemy_entity);

        if (auto boss_protection = _registry.try_get<Components::BossSpawnProtection>(enemy_entity)) {
            if (!boss_protection->animation_started) {
                return;
            }
        }
        if (auto owner = _registry.try_get<Components::Owner>(missile_entity)) {
            if (owner->entityId == enemy_net_id.id) {
                return;
            }
            bool ownerIsEnemy = false;
            auto enemy_view_check = _registry.view<Components::Enemy, Components::NetworkId>();
            for (auto e : enemy_view_check) {
                const auto& nid = enemy_view_check.get<Components::NetworkId>(e);
                if (nid.id == owner->entityId) {
                    ownerIsEnemy = true;
                    break;
                }
            }
            if (ownerIsEnemy) {
                return;
            }
        }

        if (!checkAABBCollision(
            missile_pos.x + missile_hitbox.offset_x, missile_pos.y + missile_hitbox.offset_y, missile_hitbox.width, missile_hitbox.height,
            enemy_pos.x + enemy_hitbox.offset_x, enemy_pos.y + enemy_hitbox.offset_y, enemy_hitbox.width, enemy_hitbox.height)) {
            return;
        }
        applyDamage(missile_entity, enemy_health, enemy_entity);
        notifyEnemyHit(enemy_net_id.id, missile_net_id.id, missile_type, enemy_health, enemy_pos);

        bool is_laser = (missile_type.type == Components::M_Type::Laser);
        if (!is_laser) {
            _missiles_to_destroy.push_back(missile_entity);
            // despawn missile au client
            if (_missile_despawn_callback) {
                _missile_despawn_callback(missile_net_id.id);
            }
        }

        if (enemy_health.current <= 0) {
            _enemies_to_destroy.push_back(enemy_entity);
        }
    }

    void CollisionSystem::applyDamage(entt::entity missile_entity, Components::Health& health, entt::entity target_entity)
    {
        auto* damage_comp = _registry.try_get<Components::Damage>(missile_entity);
        int damage = damage_comp ? damage_comp->value : 10;

        bool is_enemy = _registry.any_of<Components::Enemy>(target_entity);
        bool is_boss = false;

        if (is_enemy) {
            if (auto enemy_type = _registry.try_get<Components::EnemyTypeComponent>(target_entity)) {
                is_boss = (enemy_type->type == Components::EnemyType::Boss);
            }
            if (!is_boss) {
                if (auto owner = _registry.try_get<Components::Owner>(missile_entity)) {
                    auto player_view = _registry.view<Components::Player, Components::NetworkId, Components::InstantKillActive>();
                    for (auto player_entity : player_view) {
                        const auto& player_net_id = player_view.get<Components::NetworkId>(player_entity);
                        if (player_net_id.id == owner->entityId) {
                            health.current = 0;
                            return;
                        }
                    }
                }
            }
        }
        health.current -= damage;
        if (health.current < 0) {
            health.current = 0;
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

    void CollisionSystem::processPlayerEnemyCollision(entt::entity player_entity, entt::entity enemy_entity, const Components::Position& player_pos, const Components::Hitbox& player_hitbox, const Components::NetworkId& player_net_id)
    {
        if (shouldSkipPlayerEnemyCollision(player_entity, enemy_entity)) { return; }
        auto& enemy_pos = _registry.get<Components::Position>(enemy_entity);
        const auto& enemy_hitbox = _registry.get<Components::Hitbox>(enemy_entity);
        const auto& enemy_net_id = _registry.get<Components::NetworkId>(enemy_entity);
        auto& player_health = _registry.get<Components::Health>(player_entity);

        if (!checkPlayerEnemyAABB(player_pos, player_hitbox, enemy_pos, enemy_hitbox)) {
            return;
        }
        auto* cooldown = _registry.try_get<Components::CollisionCooldown>(player_entity);
        if (!cooldown) {
            cooldown = &_registry.emplace<Components::CollisionCooldown>(player_entity);
        }

        if (isCollisionOnCooldown(enemy_net_id.id, *cooldown)) { return; }
        applyPlayerCollisionDamage(enemy_entity, player_health);
        notifyPlayerCollision(player_net_id.id, enemy_net_id.id, 0, player_health, player_pos);
        if (player_health.current <= 0) {
            handlePlayerDeath(player_entity, player_net_id, player_pos);
        }
    }

    bool CollisionSystem::shouldSkipPlayerEnemyCollision(entt::entity player_entity, entt::entity enemy_entity)
    {
        if (_registry.any_of<Components::Dead>(player_entity)) {
            return true;
        }
        if (_registry.any_of<Components::ShieldActive>(player_entity)) {
            return true;
        }

        if (auto boss_protection = _registry.try_get<Components::BossSpawnProtection>(enemy_entity)) {
            if (!boss_protection->animation_started) {
                return true;
            }
        }
        return false;
    }

    bool CollisionSystem::checkPlayerEnemyAABB(const Components::Position& player_pos, const Components::Hitbox& player_hitbox, const Components::Position& enemy_pos, const Components::Hitbox& enemy_hitbox)
    {
        return checkAABBCollision(
            player_pos.x + player_hitbox.offset_x, player_pos.y + player_hitbox.offset_y, player_hitbox.width, player_hitbox.height,
            enemy_pos.x + enemy_hitbox.offset_x, enemy_pos.y + enemy_hitbox.offset_y, enemy_hitbox.width, enemy_hitbox.height);
    }

    bool CollisionSystem::isCollisionOnCooldown(int32_t enemy_id, Components::CollisionCooldown& cooldown)
    {
        static auto start_time = std::chrono::steady_clock::now();
        auto current_time_point = std::chrono::steady_clock::now();
        float current_time = std::chrono::duration<float>(current_time_point - start_time).count();
        auto it = cooldown.last_collision_time.find(enemy_id);

        if (it != cooldown.last_collision_time.end()) {
            float time_since_last = current_time - it->second;
            if (time_since_last < cooldown.cooldown_duration) {
                return true;
            }
        }
        cooldown.last_collision_time[enemy_id] = current_time;
        return false;
    }

    void CollisionSystem::applyPlayerCollisionDamage(entt::entity enemy_entity, Components::Health& player_health)
    {
        int damage = ServerConfig::COLLISION_DAMAGE;
        auto* enemy_damage = _registry.try_get<Components::Damage>(enemy_entity);
        if (enemy_damage) {
            damage = enemy_damage->value;
        }
        player_health.current -= damage;
        if (player_health.current < 0) {
            player_health.current = 0;
        }
    }

    void CollisionSystem::handlePlayerDeath(entt::entity player_entity, const Components::NetworkId& player_net_id, const Components::Position& player_pos)
    {
        std::cout << "[COLLISION] Player " << player_net_id.id << " died from collision!" << std::endl;
        if (!_registry.any_of<Components::Dead>(player_entity)) {
            _registry.emplace<Components::Dead>(player_entity);
        }
        if (_death_callback) {
            BINARY::PlayerDeathData death_data;
            death_data.player_id = player_net_id.id;
            death_data.missile_type = 0;  // 0 = collision avec ennemi
            death_data.x = player_pos.x;
            death_data.y = player_pos.y;
            _death_callback(death_data);
        }
    }

    void CollisionSystem::notifyPlayerCollision(int32_t player_id, int32_t enemy_id, int damage, const Components::Health& player_health, const Components::Position& collision_pos)
    {
        if (!_player_callback)
            return;
        BINARY::PlayerCollisionData collision_data;
        collision_data.player_id = player_id;
        collision_data.enemy_id = enemy_id;
        collision_data.damage = damage;
        collision_data.remaining_hp = player_health.current;
        collision_data.x = collision_pos.x;
        collision_data.y = collision_pos.y;

        _player_callback(collision_data);
    }

    void CollisionSystem::checkMissileCollisions()
    {
        auto missile_view = _registry.view<Components::Missile, Components::Position, Components::Hitbox, Components::Missile_type, Components::NetworkId>();
        auto enemy_view = _registry.view<Components::Enemy, Components::Position, Components::Hitbox, Components::Health, Components::NetworkId>();
        auto player_view = _registry.view<Components::Player, Components::Position, Components::Hitbox, Components::Health, Components::NetworkId>();
        std::vector<entt::entity> lasers_to_destroy;

        for (auto missile_entity : missile_view) {
            const auto& missile_pos = missile_view.get<Components::Position>(missile_entity);
            const auto& missile_hitbox = missile_view.get<Components::Hitbox>(missile_entity);
            const auto& missile_type = missile_view.get<Components::Missile_type>(missile_entity);
            const auto& missile_net_id = missile_view.get<Components::NetworkId>(missile_entity);
            bool is_laser = (missile_type.type == Components::M_Type::Laser);
            // check la collision entre les ennemis
            for (auto enemy_entity : enemy_view) {
                processMissileEnemyCollision(missile_entity, enemy_entity, missile_pos, missile_hitbox, missile_type, missile_net_id);
                if (std::find(_missiles_to_destroy.begin(), _missiles_to_destroy.end(), missile_entity) != _missiles_to_destroy.end()) {
                    break;
                }
            }
            // si le missile n'est pas détruit check la collision avec les joueurs
            if (std::find(_missiles_to_destroy.begin(), _missiles_to_destroy.end(), missile_entity) == _missiles_to_destroy.end()) {
                for (auto player_entity : player_view) {
                    processMissilePlayerCollision(missile_entity, player_entity, missile_pos, missile_hitbox, missile_type, missile_net_id);
                    if (std::find(_missiles_to_destroy.begin(), _missiles_to_destroy.end(), missile_entity) != _missiles_to_destroy.end()) {
                        break;
                    }
                }
            }
            if (is_laser) lasers_to_destroy.push_back(missile_entity);
        }
        for (auto laser_entity : lasers_to_destroy) {
            if (_registry.valid(laser_entity)) {
                if (auto net_id = _registry.try_get<Components::NetworkId>(laser_entity)) {
                }
                _registry.destroy(laser_entity);
            }
        }
    }

    void CollisionSystem::processMissilePlayerCollision(entt::entity missile_entity, entt::entity player_entity, const Components::Position& missile_pos, const Components::Hitbox& missile_hitbox, const Components::Missile_type& missile_type, const Components::NetworkId& missile_net_id)
    {
        if (shouldSkipMissilePlayerCollision(player_entity))
            return;
        auto& player_pos = _registry.get<Components::Position>(player_entity);
        const auto& player_hitbox = _registry.get<Components::Hitbox>(player_entity);
        auto& player_health = _registry.get<Components::Health>(player_entity);
        const auto& player_net_id = _registry.get<Components::NetworkId>(player_entity);

        if (!checkMissilePlayerAABB(missile_pos, missile_hitbox, player_pos, player_hitbox)) { return; }
        if (isMissileOwnedByPlayer(missile_entity, player_net_id.id)) { return; }
        if (!_friendly_fire_enabled) {
            if (auto owner = _registry.try_get<Components::Owner>(missile_entity)) {
                auto player_view = _registry.view<Components::Player, Components::NetworkId>();
                for (auto potential_owner : player_view) {
                    auto& owner_net_id = player_view.get<Components::NetworkId>(potential_owner);
                    if (owner_net_id.id == owner->entityId) { return; }
                }
            }
        }
        applyDamage(missile_entity, player_health, player_entity);
        int32_t owner_id = -1;
        if (auto owner = _registry.try_get<Components::Owner>(missile_entity)) {
            owner_id = owner->entityId;
        }
        notifyPlayerCollision(player_net_id.id, owner_id, 0, player_health, player_pos);
        destroyMissileAndNotify(missile_entity, missile_net_id);
        if (player_health.current <= 0) {
            handleMissilePlayerDeath(player_entity, player_net_id, player_pos, missile_type);
        }
    }

    bool CollisionSystem::shouldSkipMissilePlayerCollision(entt::entity player_entity)
    {
        return _registry.any_of<Components::Dead>(player_entity) || _registry.any_of<Components::ShieldActive>(player_entity);
    }

    bool CollisionSystem::isMissileOwnedByPlayer(entt::entity missile_entity, int32_t player_id)
    {
        if (auto owner = _registry.try_get<Components::Owner>(missile_entity)) {
            return owner->entityId == player_id;
        }
        return false;
    }

    bool CollisionSystem::checkMissilePlayerAABB(const Components::Position& missile_pos, const Components::Hitbox& missile_hitbox, const Components::Position& player_pos, const Components::Hitbox& player_hitbox)
    {
        return checkAABBCollision(
            missile_pos.x + missile_hitbox.offset_x, missile_pos.y + missile_hitbox.offset_y, missile_hitbox.width, missile_hitbox.height,
            player_pos.x + player_hitbox.offset_x, player_pos.y + player_hitbox.offset_y, player_hitbox.width, player_hitbox.height
        );
    }

    void CollisionSystem::destroyMissileAndNotify(entt::entity missile_entity, const Components::NetworkId& missile_net_id)
    {
        _missiles_to_destroy.push_back(missile_entity);
        if (_missile_despawn_callback)
            _missile_despawn_callback(missile_net_id.id);
    }

    void CollisionSystem::handleMissilePlayerDeath(entt::entity player_entity, const Components::NetworkId& player_net_id, const Components::Position& player_pos, const Components::Missile_type& missile_type)
    {
        if (!_registry.any_of<Components::Dead>(player_entity)) {
            _registry.emplace<Components::Dead>(player_entity);
        }
        if (_death_callback) {
            BINARY::PlayerDeathData death_data;
            death_data.player_id = player_net_id.id;
            death_data.missile_type = static_cast<uint8_t>(missile_type.type);
            death_data.x = player_pos.x;
            death_data.y = player_pos.y;
            _death_callback(death_data);
        }
    }

    void CollisionSystem::checkPlayerCollisions()
    {
        auto player_view = _registry.view<Components::Player, Components::Position, Components::Hitbox, Components::Health, Components::NetworkId>();
        auto enemy_view = _registry.view<Components::Enemy, Components::Position, Components::Hitbox, Components::NetworkId>();

        for (auto player_entity : player_view) {
            const auto& player_pos = player_view.get<Components::Position>(player_entity);
            const auto& player_hitbox = player_view.get<Components::Hitbox>(player_entity);
            const auto& player_net_id = player_view.get<Components::NetworkId>(player_entity);

            for (auto enemy_entity : enemy_view) {
                processPlayerEnemyCollision(player_entity, enemy_entity, player_pos, player_hitbox, player_net_id);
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
                if (_enemy_killed_callback) {
                    _enemy_killed_callback(entity);
                }
                _registry.destroy(entity);
            }
        }
    }

    void CollisionSystem::process()
    {
        _missiles_to_destroy.clear();
        _enemies_to_destroy.clear();
        checkMissileCollisions();
        checkPlayerCollisions();
        checkPowerUpCollisions();
        destroyMarkedEntities();
    }

    void CollisionSystem::checkPowerUpCollisions()
    {
        auto player_view = _registry.view<Components::Player, Components::Position, Components::Hitbox, Components::NetworkId>();
        auto powerup_view = _registry.view<Components::PowerUp, Components::Position, Components::Hitbox, Components::NetworkId, Components::PowerUpTypeComponent>();

        for (auto player_entity : player_view) {
            const auto& player_pos = player_view.get<Components::Position>(player_entity);
            const auto& player_hitbox = player_view.get<Components::Hitbox>(player_entity);
            const auto& player_net_id = player_view.get<Components::NetworkId>(player_entity);

            for (auto powerup_entity : powerup_view) {
                const auto& powerup_pos = powerup_view.get<Components::Position>(powerup_entity);
                const auto& powerup_hitbox = powerup_view.get<Components::Hitbox>(powerup_entity);
                const auto& powerup_net_id = powerup_view.get<Components::NetworkId>(powerup_entity);
                const auto& powerup_type_comp = powerup_view.get<Components::PowerUpTypeComponent>(powerup_entity);

                if (checkAABBCollision(player_pos.x, player_pos.y, player_hitbox.width, player_hitbox.height, powerup_pos.x, powerup_pos.y, powerup_hitbox.width, powerup_hitbox.height)) {
                    uint8_t powerup_type = static_cast<uint8_t>(powerup_type_comp.type);
                    if (_powerup_collect_callback) {
                        _powerup_collect_callback(powerup_net_id.id, player_net_id.id, powerup_type);
                    }
                    std::cout << "[COLLISION] Player " << player_net_id.id << " collected Power-Up " << powerup_net_id.id << " of type " << static_cast<int>(powerup_type) << std::endl;
                    _registry.destroy(powerup_entity);
                }
            }
        }
    }

    void CollisionDetection(entt::registry& registry, CollisionCallback callback, PlayerCollisionCallback playerCallback, PlayerDeathCallback deathCallback, MissileDispawnCallback missileDispawnCallback, EnemyKilledCallback enemyKilledCallback, PowerUpCollectCallback powerUpCollectCallback, bool friendly_fire_enabled)
    {
        CollisionSystem system(registry, callback, playerCallback, deathCallback, missileDispawnCallback, enemyKilledCallback, powerUpCollectCallback, friendly_fire_enabled);
        system.process();
    }

} // namespace Systems