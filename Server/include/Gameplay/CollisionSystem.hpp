/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** CollisionSystem.hpp - Système de détection de collision
*/

#pragma once

#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"
#include "../../Common/BinaryProtocol.hpp"
#include "../ECS/Systems.hpp"
#include <vector>

namespace Systems {

    class CollisionSystem {

        private:
            entt::registry& _registry;
            CollisionCallback _callback;
            PlayerCollisionCallback _player_callback;
            PlayerDeathCallback _death_callback;
            MissileDispawnCallback _missile_despawn_callback;
            EnemyKilledCallback _enemy_killed_callback;
            PowerUpCollectCallback _powerup_collect_callback;
            bool _friendly_fire_enabled;
            std::vector<entt::entity> _missiles_to_destroy;
            std::vector<entt::entity> _enemies_to_destroy;
            static bool checkAABBCollision(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2);
            void processMissileEnemyCollision(entt::entity missile_entity, entt::entity enemy_entity, const Components::Position& missile_pos, const Components::Hitbox& missile_hitbox, const Components::Missile_type& missile_type, const Components::NetworkId& missile_net_id);
            void processMissilePlayerCollision(entt::entity missile_entity, entt::entity player_entity, const Components::Position& missile_pos, const Components::Hitbox& missile_hitbox, [[maybe_unused]] const Components::Missile_type& missile_type, [[maybe_unused]] const Components::NetworkId& missile_net_id);
            void processPlayerEnemyCollision(entt::entity player_entity, entt::entity enemy_entity, const Components::Position& player_pos, const Components::Hitbox& player_hitbox, const Components::NetworkId& player_net_id);
            void applyDamage(entt::entity missile_entity, Components::Health& enemy_health, entt::entity enemy_entity);
            void notifyEnemyHit(int32_t enemy_id, int32_t missile_id, const Components::Missile_type& missile_type, const Components::Health& enemy_health, const Components::Position& enemy_pos);
            void notifyPlayerCollision(int32_t player_id, int32_t enemy_id, int damage, const Components::Health& player_health, const Components::Position& collision_pos);
            void checkMissileCollisions();
            void checkPlayerCollisions();
            void checkPowerUpCollisions();
            void destroyMarkedEntities();

            // Sous-méthodes pour processPlayerEnemyCollision
            bool shouldSkipPlayerEnemyCollision(entt::entity player_entity, entt::entity enemy_entity);
            bool checkPlayerEnemyAABB(const Components::Position& player_pos, const Components::Hitbox& player_hitbox, const Components::Position& enemy_pos, const Components::Hitbox& enemy_hitbox);
            bool isCollisionOnCooldown(int32_t enemy_id, Components::CollisionCooldown& cooldown);
            void applyPlayerCollisionDamage(entt::entity enemy_entity, Components::Health& player_health);
            void handlePlayerDeath(entt::entity player_entity, const Components::NetworkId& player_net_id, const Components::Position& player_pos);

            // Sous-méthodes pour processMissilePlayerCollision
            bool shouldSkipMissilePlayerCollision(entt::entity player_entity);
            bool isMissileOwnedByPlayer(entt::entity missile_entity, int32_t player_id);
            bool checkMissilePlayerAABB(const Components::Position& missile_pos, const Components::Hitbox& missile_hitbox, const Components::Position& player_pos, const Components::Hitbox& player_hitbox);
            void destroyMissileAndNotify(entt::entity missile_entity, const Components::NetworkId& missile_net_id);
            void handleMissilePlayerDeath(entt::entity player_entity, const Components::NetworkId& player_net_id, const Components::Position& player_pos, const Components::Missile_type& missile_type);

        public:
            CollisionSystem(entt::registry& registry, CollisionCallback callback, PlayerCollisionCallback playerCallback, PlayerDeathCallback deathCallback, MissileDispawnCallback missileDispawnCallback, EnemyKilledCallback enemyKilledCallback, PowerUpCollectCallback powerUpCollectCallback, bool friendly_fire_enabled = false);
            void process();
    };
} // namespace Systems
