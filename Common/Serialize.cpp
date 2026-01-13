/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** Serialize.cpp - Binary protocol serialization
*/

#include "BinaryProtocol.hpp"
#include <stdexcept>

namespace BINARY {

std::vector<uint8_t> BinaryProtocol::serializeHello()
{
    std::vector<uint8_t> buffer;

    writeUint8(buffer, static_cast<uint8_t>(MessageType::HELLO));
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeID(int32_t client_id)
{
    std::vector<uint8_t> buffer;

    writeUint8(buffer, static_cast<uint8_t>(MessageType::ID));
    writeInt32(buffer, client_id);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePlayerCount(int32_t count)
{
    std::vector<uint8_t> buffer;

    writeUint8(buffer, static_cast<uint8_t>(MessageType::PLAYER_COUNT));
    writeInt32(buffer, count);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeShips(const std::vector<ShipPosition>& ships, uint32_t sequence_id)
{
    std::vector<uint8_t> buffer;

    writeUint8(buffer, static_cast<uint8_t>(MessageType::SHIPS));
    writeUint32(buffer, sequence_id);
    writeInt32(buffer, static_cast<int32_t>(ships.size()));
    for (const auto& ship : ships) {
        writeInt32(buffer, ship.client_id);
        writeFloat(buffer, ship.x);
        writeFloat(buffer, ship.y);
    }
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePlayerNames(const std::vector<PlayerName>& players)
{
    std::vector<uint8_t> buffer;

    writeUint8(buffer, static_cast<uint8_t>(MessageType::PLAYER_NAMES));
    writeInt32(buffer, static_cast<int32_t>(players.size()));
    for (const auto& player : players) {
        writeInt32(buffer, player.client_id);
        writeString(buffer, player.name);
    }
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeDisconnect()
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::DISCONNECT));
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeSetName(const std::string& name)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::SET_NAME));
    writeString(buffer, name);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeInput(InputKey key)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::INPUT));
    writeUint8(buffer, static_cast<uint8_t>(key));
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePing(uint64_t timestamp)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::PING));
    writeUint64(buffer, timestamp);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePong(uint64_t timestamp)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::PONG));
    writeUint64(buffer, timestamp);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeChatMessage(const std::string& message)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::CHAT_MESSAGE));
    writeString16(buffer, message);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeReady(bool ready)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::READY));
    writeUint8(buffer, ready ? 1 : 0);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeReadyPlayers(const std::vector<PlayerReadyState>& players)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::READY_PLAYERS));
    writeInt32(buffer, static_cast<int32_t>(players.size()));
    for (const auto& player : players) {
        writeInt32(buffer, player.client_id);
        writeUint8(buffer, player.ready ? 1 : 0);
    }
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeGameStart()
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::GAME_START));
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeConnectionRefused()
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::CONNECTION_REFUSED));
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeMissileSpawn(int32_t id, float x, float y, uint8_t type, float vx, uint8_t charge_level)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::MISSILE_SPAWN));
    writeInt32(buffer, id);
    writeFloat(buffer, x);
    writeFloat(buffer, y);
    writeUint8(buffer, type);
    writeFloat(buffer, vx);
    writeUint8(buffer, charge_level);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeMissileDispawn(int32_t id)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::MISSILE_DISPAWN));
    writeInt32(buffer, id);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeEnemySpawn(int32_t id, float x, float y, uint8_t type)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::ENEMY_SPAWN));
    writeInt32(buffer, id);
    writeFloat(buffer, x);
    writeFloat(buffer, y);
    writeUint8(buffer, type);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeEnemyUpdate(const std::vector<EnemyPosition>& enemies)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::ENEMY_UPDATE));
    writeInt32(buffer, static_cast<int32_t>(enemies.size()));
    for (const auto& enemy : enemies) {
        writeInt32(buffer, enemy.id);
        writeFloat(buffer, enemy.x);
        writeFloat(buffer, enemy.y);
    }
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeEnemyDestroy(int32_t id)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::ENEMY_DESTROY));
    writeInt32(buffer, id);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeEnemyHit(const EnemyHitData& hit)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::ENEMY_HIT));
    writeInt32(buffer, hit.enemy_id);
    writeInt32(buffer, hit.missile_id);
    writeUint8(buffer, hit.missile_type);
    writeInt32(buffer, hit.remaining_hp);
    writeFloat(buffer, hit.x);
    writeFloat(buffer, hit.y);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePlayerCollision(const PlayerCollisionData& collision)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::PLAYER_COLLISION));
    writeInt32(buffer, collision.player_id);
    writeInt32(buffer, collision.enemy_id);
    writeInt32(buffer, collision.damage);
    writeInt32(buffer, collision.remaining_hp);
    writeFloat(buffer, collision.x);
    writeFloat(buffer, collision.y);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePlayerDeath(const PlayerDeathData& death)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::PLAYER_DEATH));
    writeInt32(buffer, death.player_id);
    writeUint8(buffer, death.missile_type);
    writeFloat(buffer, death.x);
    writeFloat(buffer, death.y);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePlayerHats(const std::vector<PlayerHatData>& hats)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::PLAYER_HATS));
    writeInt32(buffer, static_cast<int32_t>(hats.size()));
    for (const auto& hat : hats) {
        writeInt32(buffer, hat.player_id);
        writeUint8(buffer, hat.hat_id);
    }
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeGameInfo(const GameInfoData& info)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::GAME_INFO));
    writeUint32(buffer, info.elapsed_time);
    writeInt32(buffer, info.enemies_killed);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeBossAnimationStart(int32_t boss_id)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::BOSS_ANIMATION_START));
    writeInt32(buffer, boss_id);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeFriendlyFireToggle(bool enabled)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::FRIENDLY_FIRE_TOGGLE));
    writeUint8(buffer, enabled ? 1 : 0);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePowerUpSpawn(int32_t id, float x, float y, uint8_t type)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::POWERUP_SPAWN));
    writeInt32(buffer, id);
    writeFloat(buffer, x);
    writeFloat(buffer, y);
    writeUint8(buffer, type);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePowerUpCollect(int32_t powerup_id, int32_t player_id)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::POWERUP_COLLECT));
    writeInt32(buffer, powerup_id);
    writeInt32(buffer, player_id);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializePowerUpDespawn(int32_t id)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::POWERUP_DESPAWN));
    writeInt32(buffer, id);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeChargedMissileStart(int32_t player_id, uint8_t charge_level)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::CHARGED_MISSILE_START));
    writeInt32(buffer, player_id);
    writeUint8(buffer, charge_level);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeChargedMissileLaunch(int32_t player_id, uint8_t charge_level)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::CHARGED_MISSILE_LAUNCH));
    writeInt32(buffer, player_id);
    writeUint8(buffer, charge_level);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeChargedMissileUpdate(int32_t player_id, uint8_t charge_level)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::CHARGED_MISSILE_UPDATE));
    writeInt32(buffer, player_id);
    writeUint8(buffer, charge_level);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeReqLobbyList()
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::REQ_LOBBY_LIST));
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeResLobbyList(const std::vector<LobbyInfo>& lobbies)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::RES_LOBBY_LIST));
    writeUint16(buffer, static_cast<uint16_t>(lobbies.size()));
    for (const auto& lobby : lobbies) {
        writeUint16(buffer, lobby.port);
        writeString(buffer, lobby.name);
        writeUint8(buffer, lobby.currentPlayers);
        writeUint8(buffer, lobby.maxPlayers);
    }
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeReqCreateLobby(const std::string& name)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::REQ_CREATE_LOBBY));
    writeString(buffer, name);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeResLobbyCreated(uint16_t port)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::RES_LOBBY_CREATED));
    writeUint16(buffer, port);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeReqJoinLobby(uint16_t port)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::REQ_JOIN_LOBBY));
    writeUint16(buffer, port);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeErrorHandler(ErrorCode code, const std::string& message, uint64_t timestamp)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::ERROR_HANDLER));
    writeUint16(buffer, static_cast<uint16_t>(code));
    writeString16(buffer, message);
    writeUint64(buffer, timestamp);
    return buffer;
}

void BinaryProtocol::writeUint8(std::vector<uint8_t>& buffer, uint8_t value)
{
    buffer.push_back(value);
}

void BinaryProtocol::writeUint16(std::vector<uint8_t>& buffer, uint16_t value)
{
    buffer.push_back((value >> 8) & 0xFF);
    buffer.push_back(value & 0xFF);
}

void BinaryProtocol::writeInt32(std::vector<uint8_t>& buffer, int32_t value)
{
    buffer.push_back((value >> 24) & 0xFF);
    buffer.push_back((value >> 16) & 0xFF);
    buffer.push_back((value >> 8) & 0xFF);
    buffer.push_back(value & 0xFF);
}

void BinaryProtocol::writeFloat(std::vector<uint8_t>& buffer, float value)
{
    uint32_t raw;
    std::memcpy(&raw, &value, sizeof(float));

    buffer.push_back((raw >> 24) & 0xFF);
    buffer.push_back((raw >> 16) & 0xFF);
    buffer.push_back((raw >> 8) & 0xFF);
    buffer.push_back(raw & 0xFF);
}

void BinaryProtocol::writeString(std::vector<uint8_t>& buffer, const std::string& str)
{
    // Limit name to 255 characters (1 byte length)
    uint8_t length = static_cast<uint8_t>(std::min(str.length(), size_t(255)));
    writeUint8(buffer, length);

    for (uint8_t i = 0; i < length; ++i) {
        buffer.push_back(static_cast<uint8_t>(str[i]));
    }
}

void BinaryProtocol::writeString16(std::vector<uint8_t>& buffer, const std::string& str)
{
    uint16_t length = static_cast<uint16_t>(std::min(str.length(), size_t(65535)));
    buffer.push_back((length >> 8) & 0xFF);
    buffer.push_back(length & 0xFF);

    for (uint16_t i = 0; i < length; ++i) {
        buffer.push_back(static_cast<uint8_t>(str[i]));
    }
}

void BinaryProtocol::writeUint32(std::vector<uint8_t>& buffer, uint32_t value)
{
    buffer.push_back((value >> 24) & 0xFF);
    buffer.push_back((value >> 16) & 0xFF);
    buffer.push_back((value >> 8) & 0xFF);
    buffer.push_back(value & 0xFF);
}

void BinaryProtocol::writeUint64(std::vector<uint8_t>& buffer, uint64_t value)
{
    buffer.push_back((value >> 56) & 0xFF);
    buffer.push_back((value >> 48) & 0xFF);
    buffer.push_back((value >> 40) & 0xFF);
    buffer.push_back((value >> 32) & 0xFF);
    buffer.push_back((value >> 24) & 0xFF);
    buffer.push_back((value >> 16) & 0xFF);
    buffer.push_back((value >> 8) & 0xFF);
    buffer.push_back(value & 0xFF);
}

} // namespace BINARY