/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ServerConfig.hpp - Centralized server configuration constants
*/

#pragma once

#include <chrono>
#include <cstdint>

namespace ServerConfig
{
    constexpr int MAX_CLIENTS = 5;
    constexpr int TICK_RATE = 30; // Hz
    constexpr auto TICK_INTERVAL_MS = std::chrono::milliseconds(1000 / TICK_RATE);
    constexpr int CLIENT_TIMEOUT_SECONDS = 30;
    constexpr auto CLIENT_TIMEOUT = std::chrono::seconds(CLIENT_TIMEOUT_SECONDS);
    constexpr float MAP_WIDTH = 1920.0f;
    constexpr float MAP_HEIGHT = 1080.0f;
    constexpr float PLAYER_MOVE_SPEED = 10.0f;
    constexpr int COLLISION_DAMAGE = 20;
    constexpr int INITIAL_PLAYER_HEALTH = 50001;
    constexpr int SPAWN_BOT_CORRAL_Y = 965;
    constexpr int SPAWN_TOP_CORRAL_Y = 0;

    namespace Missile {
        constexpr float SPAWN_OFFSET_X = 40.0f;
        constexpr float SPAWN_OFFSET_Y = 0.0f;
    }
}
