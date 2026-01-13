/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** CallBacks.cpp
*/

#include "../../include/Network/ManageData.hpp"
#include "../../include/Network/ManageClient.hpp"

// ManageData callback setters

void ManageData::setPlayerCountCallback(std::function<void(int)> callback)
{
    _on_player_count_update = callback;
}

void ManageData::setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback)
{
    _on_ships_update = callback;
}

void ManageData::setPlayerNamesCallback(std::function<void(const std::map<int, std::string>&)> callback)
{
    _on_player_names_update = callback;
}

void ManageData::setChatMessageCallback(std::function<void(const std::string&)> callback)
{
    _on_chat_message = callback;
}

void ManageData::setReadyStatesCallback(std::function<void(const std::map<int, bool>&)> callback)
{
    _on_ready_states_update = callback;
}

void ManageData::setGameStartCallback(std::function<void()> callback)
{
    _on_game_start = callback;
}

void ManageData::setConnectionRefusedCallback(std::function<void()> callback)
{
    _on_connection_refused = callback;
}

void ManageData::setOnMissileSpawn(std::function<void(int32_t id, float x, float y, int type, float vx, uint8_t charge_level)> callback)
{
    _on_missile_spawn = callback;
}

void ManageData::setOnMissileDispawn(std::function<void(int32_t id)> callback)
{
    _on_missile_dispawn = callback;
}

void ManageData::setOnLobbyList(std::function<void(const std::vector<BINARY::LobbyInfo>&)> callback)
{
    _on_lobby_list = callback;
}

void ManageData::setOnLobbyCreated(std::function<void(uint16_t)> callback)
{
    _on_lobby_created = callback;
}

void ManageData::setOnEnemySpawn(std::function<void(int32_t, float, float, uint8_t)> callback)
{
    _on_enemy_spawn = callback;
}

void ManageData::setOnEnemyUpdate(std::function<void(const std::vector<BINARY::EnemyPosition>&)> callback)
{
    _on_enemy_update = callback;
}

void ManageData::setOnEnemyDestroy(std::function<void(int32_t)> callback)
{
    _on_enemy_destroy = callback;
}

void ManageData::setOnEnemyHit(std::function<void(int32_t, int32_t, uint8_t, int32_t, float, float)> callback)
{
    _on_enemy_hit = callback;
}

void ManageData::setOnBossAnimationStart(std::function<void(int32_t)> callback)
{
    _on_boss_animation_start = callback;
}

void ManageData::setOnPlayerCollision(std::function<void(int32_t, int32_t, int32_t, float, float)> callback)
{
    _on_player_collision = callback;
}

void ManageData::setOnPlayerDeath(std::function<void(int32_t, uint8_t, float, float)> callback)
{
    _on_player_death = callback;
}

void ManageData::setOnPlayerHats(std::function<void(const std::map<int, uint8_t>&)> callback)
{
    _on_player_hats = callback;
}

void ManageData::setOnGameInfo(std::function<void(uint32_t, int32_t)> callback)
{
    _on_game_info = callback;
}

void ManageData::setOnErrorHandler(std::function<void(BINARY::ErrorCode, const std::string&, uint64_t)> callback)
{
    _on_error_handler = callback;
}

void ManageData::setOnFriendlyFireToggle(std::function<void(bool)> callback)
{
    _on_friendly_fire_toggle = callback;
}

void ManageData::setOnPowerUpSpawn(std::function<void(int32_t, float, float, uint8_t)> callback)
{
    _on_powerup_spawn = callback;
}

void ManageData::setOnPowerUpCollect(std::function<void(int32_t, int32_t)> callback)
{
    _on_powerup_collect = callback;
}

void ManageData::setOnPowerUpDespawn(std::function<void(int32_t)> callback)
{
    _on_powerup_despawn = callback;
}

void ManageData::setOnChargedMissileStart(std::function<void(int32_t, uint8_t)> callback)
{
    _on_charged_missile_start = callback;
}

void ManageData::setOnChargedMissileUpdate(std::function<void(int32_t, uint8_t)> callback)
{
    _on_charged_missile_update = callback;
}

void ManageData::setOnChargedMissileLaunch(std::function<void(int32_t)> callback)
{
    _on_charged_missile_launch = callback;
}

// ManageClient callback setters

void ManageClient::setPlayerCountCallback(std::function<void(int)> callback)
{
    _data_manager->setPlayerCountCallback(callback);
}

void ManageClient::setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback)
{
    _data_manager->setShipsUpdateCallback(callback);
}

void ManageClient::setPlayerNamesCallback(std::function<void(const std::map<int, std::string>&)> callback)
{
    _data_manager->setPlayerNamesCallback(callback);
}

void ManageClient::setChatMessageCallback(std::function<void(const std::string&)> callback)
{
    _data_manager->setChatMessageCallback(callback);
}

void ManageClient::setReadyStatesCallback(std::function<void(const std::map<int, bool>&)> callback)
{
    _data_manager->setReadyStatesCallback(callback);
}

void ManageClient::setGameStartCallback(std::function<void()> callback)
{
    _data_manager->setGameStartCallback(callback);
}

void ManageClient::setConnectionRefusedCallback(std::function<void()> callback)
{
    _data_manager->setConnectionRefusedCallback(callback);
}

void ManageClient::setOnMissileSpawn(std::function<void(int32_t id, float x, float y, int type, float vx, uint8_t charge_level)> callback)
{
    _data_manager->setOnMissileSpawn(callback);
}

void ManageClient::setOnMissileDispawn(std::function<void(int32_t id)> callback)
{
    _data_manager->setOnMissileDispawn(callback);
}

void ManageClient::setOnLobbyList(std::function<void(const std::vector<BINARY::LobbyInfo>&)> callback)
{
    _data_manager->setOnLobbyList(callback);
}

void ManageClient::setOnLobbyCreated(std::function<void(uint16_t)> callback)
{
    _data_manager->setOnLobbyCreated(callback);
}

void ManageClient::setOnEnemySpawn(std::function<void(int32_t, float, float, uint8_t)> callback)
{
    _data_manager->setOnEnemySpawn(callback);
}

void ManageClient::setOnEnemyUpdate(std::function<void(const std::vector<BINARY::EnemyPosition>&)> callback)
{
    _data_manager->setOnEnemyUpdate(callback);
}

void ManageClient::setOnEnemyDestroy(std::function<void(int32_t)> callback)
{
    _data_manager->setOnEnemyDestroy(callback);
}

void ManageClient::setOnEnemyHit(std::function<void(int32_t, int32_t, uint8_t, int32_t, float, float)> callback)
{
    _data_manager->setOnEnemyHit(callback);
}

void ManageClient::setOnBossAnimationStart(std::function<void(int32_t)> callback)
{
    _data_manager->setOnBossAnimationStart(callback);
}

void ManageClient::setOnPlayerCollision(std::function<void(int32_t, int32_t, int32_t, float, float)> callback)
{
    _data_manager->setOnPlayerCollision(callback);
}

void ManageClient::setOnPlayerDeath(std::function<void(int32_t, uint8_t, float, float)> callback)
{
    _data_manager->setOnPlayerDeath(callback);
}

void ManageClient::setOnPlayerHats(std::function<void(const std::map<int, uint8_t>&)> callback)
{
    _data_manager->setOnPlayerHats(callback);
}

void ManageClient::setOnGameInfo(std::function<void(uint32_t, int32_t)> callback)
{
    _data_manager->setOnGameInfo(callback);
}

void ManageClient::setOnErrorHandler(std::function<void(BINARY::ErrorCode, const std::string&, uint64_t)> callback)
{
    _data_manager->setOnErrorHandler(callback);
}

void ManageClient::setOnFriendlyFireToggle(std::function<void(bool)> callback)
{
    _data_manager->setOnFriendlyFireToggle(callback);
}

void ManageClient::setOnPowerUpSpawn(std::function<void(int32_t, float, float, uint8_t)> callback)
{
    _data_manager->setOnPowerUpSpawn(callback);
}

void ManageClient::setOnPowerUpCollect(std::function<void(int32_t, int32_t)> callback)
{
    _data_manager->setOnPowerUpCollect(callback);
}

void ManageClient::setOnPowerUpDespawn(std::function<void(int32_t)> callback)
{
    _data_manager->setOnPowerUpDespawn(callback);
}

void ManageClient::setOnChargedMissileStart(std::function<void(int32_t, uint8_t)> callback)
{
    _data_manager->setOnChargedMissileStart(callback);
}

void ManageClient::setOnChargedMissileUpdate(std::function<void(int32_t, uint8_t)> callback)
{
    _data_manager->setOnChargedMissileUpdate(callback);
}

void ManageClient::setOnChargedMissileLaunch(std::function<void(int32_t)> callback)
{
    _data_manager->setOnChargedMissileLaunch(callback);
}
