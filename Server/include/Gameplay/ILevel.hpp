/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** ILevel.hpp - Interface abstraite pour les niveaux
*/

#pragma once

#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"
#include <functional>
#include <cstdint>
#define BASIC 1
#define FAST 2
#define TANK 3
#define TOXIC_CORAL 4
#define BOSS1 5

namespace Gameplay {

    using BroadcastEnemySpawnCallback = std::function<void(int32_t id, float x, float y, uint8_t type)>;
    using RegisterMissileCallback = std::function<void(entt::entity missile)>;
    using BroadcastBossAnimationCallback = std::function<void(int32_t boss_id)>;
    using BroadcastEnemyDestroyCallback = std::function<void(int32_t id)>;

    struct EnemySpawnDefinition {
        float spawnTime;
        uint8_t type;
        float x;
        float y;
        float vx;
        float vy;
        bool spawned = false;
        bool countsForWave = true;
        Components::CoralOrientation coralOrientation = Components::CoralOrientation::Down;

        EnemySpawnDefinition(float t, uint8_t tp, float px, float py, float vx_, float vy_)
            : spawnTime(t), type(tp), x(px), y(py), vx(vx_), vy(vy_), spawned(false), countsForWave(true), coralOrientation(Components::CoralOrientation::Down) {}
        EnemySpawnDefinition(float t, uint8_t tp, float px, float py, float vx_, float vy_, Components::CoralOrientation orientation)
            : spawnTime(t), type(tp), x(px), y(py), vx(vx_), vy(vy_), spawned(false), countsForWave(tp != TOXIC_CORAL), coralOrientation(orientation) {}
    };

    class ILevel {
        public:
            virtual ~ILevel() = default;
            virtual void update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback, BroadcastBossAnimationCallback bossAnimCallback = nullptr, BroadcastEnemyDestroyCallback destroyCallback = nullptr) = 0;
            virtual void updateEnemyShooting(entt::registry& registry, float deltaTime, RegisterMissileCallback registerCallback) = 0;
            virtual int getLevelNumber() const = 0;
            virtual const char* getLevelName() const = 0;
            virtual void reset() = 0;
            virtual void onEnemyKilled(entt::entity entity, entt::registry& registry, BroadcastEnemyDestroyCallback destroyCallback = nullptr) = 0;
            virtual int getEnemiesKilled() const = 0;
    };

} // namespace Gameplay
