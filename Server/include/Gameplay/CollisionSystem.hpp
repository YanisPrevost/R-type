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
            std::vector<entt::entity> _missiles_to_destroy;
            std::vector<entt::entity> _enemies_to_destroy;
            static bool checkAABBCollision(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2);
            void processMissileEnemyCollision(entt::entity missile_entity, entt::entity enemy_entity, const Components::Position& missile_pos, const Components::Hitbox& missile_hitbox, const Components::Missile_type& missile_type, const Components::NetworkId& missile_net_id);
            void applyDamage(entt::entity missile_entity, Components::Health& enemy_health);
            void notifyEnemyHit(int32_t enemy_id, int32_t missile_id, const Components::Missile_type& missile_type, const Components::Health& enemy_health, const Components::Position& enemy_pos);
            void checkMissileCollisions();
            void destroyMarkedEntities();

        public:
            CollisionSystem(entt::registry& registry, CollisionCallback callback);
            void process();
    };
} // namespace Systems
