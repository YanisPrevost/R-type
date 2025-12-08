/*
** EPITECH PROJECT, 2025
** R-Type Server
** File description:
** ILevel.hpp - Interface abstraite pour les niveaux
*/

#pragma once

#include "../../External/entt.hpp"
#include <functional>
#include <cstdint>

namespace Gameplay {

using BroadcastEnemySpawnCallback = std::function<void(int32_t id, float x, float y, uint8_t type)>;

struct EnemySpawnDefinition {
    float spawnTime;     // Temps auquel spawner l'ennemi (secondes)
    uint8_t type;        // Type d'ennemi (1=Basic, 2=Fast, 3=Tank)
    float x;             // Position X de spawn
    float y;             // Position Y de spawn
    float vx;            // Vélocité X
    float vy;            // Vélocité Y
    bool spawned;        // Déjà spawné ?
    EnemySpawnDefinition(float time, uint8_t t, float px, float py, float velx, float vely) : spawnTime(time), type(t), x(px), y(py), vx(velx), vy(vely), spawned(false) {}
};

class ILevel {
    public:
        virtual ~ILevel() = default;
        virtual void update(entt::registry& registry, float currentTime, BroadcastEnemySpawnCallback broadcastCallback) = 0;
        virtual int getLevelNumber() const = 0;
        virtual const char* getLevelName() const = 0;
        virtual void reset() = 0;
        virtual bool isCompleted() const = 0;
    };

} // namespace Gameplay
