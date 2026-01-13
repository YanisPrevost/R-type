/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** Deserialize.cpp - Binary protocol deserialization
*/

#include "BinaryProtocol.hpp"
#include <stdexcept>

namespace BINARY {

MessageType BinaryProtocol::getMessageType(const uint8_t* data, size_t length)
{
    if (length < 1) {
        throw std::runtime_error("Invalid message: too short");
    }
    return static_cast<MessageType>(data[0]);
}

int32_t BinaryProtocol::deserializeID(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes int32
        throw std::runtime_error("Invalid ID message: too short");
    }
    size_t offset = 1;  // Skip message type
    return readInt32(data, offset);
}

int32_t BinaryProtocol::deserializePlayerCount(const uint8_t* data, size_t length)
{
    if (length < 5) {
        throw std::runtime_error("Invalid PLAYER_COUNT message: too short");
    }
    size_t offset = 1;
    return readInt32(data, offset);
}

std::pair<uint32_t, std::vector<ShipPosition>> BinaryProtocol::deserializeShips(const uint8_t* data, size_t length)
{
    if (length < 9) {  // 1 byte type + 4 bytes seq + 4 bytes count
        throw std::runtime_error("Invalid SHIPS message: too short");
    }
    size_t offset = 1;  // Skip message type
    uint32_t sequence_id = readUint32(data, offset);
    int32_t ship_count = readInt32(data, offset);

    std::vector<ShipPosition> ships;
    ships.reserve(ship_count);

    for (int32_t i = 0; i < ship_count; ++i) {
        if (offset + 12 > length) {  // 4 + 4 + 4 bytes per ship
            throw std::runtime_error("Invalid SHIPS message: incomplete ship data");
        }
        ShipPosition ship;
        ship.client_id = readInt32(data, offset);
        ship.x = readFloat(data, offset);
        ship.y = readFloat(data, offset);
        ships.push_back(ship);
    }
    return {sequence_id, ships};
}

std::vector<PlayerName> BinaryProtocol::deserializePlayerNames(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes count
        throw std::runtime_error("Invalid PLAYER_NAMES message: too short");
    }
    size_t offset = 1;  // Skip message type
    int32_t player_count = readInt32(data, offset);
    std::vector<PlayerName> players;
    players.reserve(player_count);
    for (int32_t i = 0; i < player_count; ++i) {
        if (offset + 5 > length) {  // At least 4 bytes ID + 1 byte name_len
            throw std::runtime_error("Invalid PLAYER_NAMES message: incomplete player data");
        }
        PlayerName player;
        player.client_id = readInt32(data, offset);
        player.name = readString(data, offset, length - offset);
        players.push_back(player);
    }
    return players;
}

std::string BinaryProtocol::deserializeSetName(const uint8_t* data, size_t length)
{
    if (length < 2) {  // 1 byte type + at least 1 byte name_len
        throw std::runtime_error("Invalid SET_NAME message: too short");
    }
    size_t offset = 1;  // Skip message type
    return readString(data, offset, length - offset);
}

InputKey BinaryProtocol::deserializeInput(const uint8_t* data, size_t length)
{
    if (length < 2) {  // 1 byte type + 1 byte key
        throw std::runtime_error("Invalid INPUT message: too short");
    }
    size_t offset = 1;  // Skip message type
    return static_cast<InputKey>(readUint8(data, offset));
}

uint64_t BinaryProtocol::deserializePingPong(const uint8_t* data, size_t length)
{
    if (length < 9) {  // 1 byte type + 8 bytes timestamp
        throw std::runtime_error("Invalid PING/PONG message: too short");
    }
    size_t offset = 1;
    return readUint64(data, offset);
}

std::string BinaryProtocol::deserializeChatMessage(const uint8_t* data, size_t length)
{
    if (length < 3) {  // 1 byte type + at least 2 bytes msg_len
        throw std::runtime_error("Invalid CHAT_MESSAGE: too short");
    }
    size_t offset = 1;  // Skip message type
    return readString16(data, offset, length - offset);
}

bool BinaryProtocol::deserializeReady(const uint8_t* data, size_t length)
{
    if (length < 2) {  // 1 byte type + 1 byte bool
        throw std::runtime_error("Invalid READY message: too short");
    }
    size_t offset = 1;  // Skip message type
    return readUint8(data, offset) != 0;
}

std::vector<PlayerReadyState> BinaryProtocol::deserializeReadyPlayers(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes count
        throw std::runtime_error("Invalid READY_PLAYERS message: too short");
    }
    size_t offset = 1;  // Skip message type
    int32_t player_count = readInt32(data, offset);
    std::vector<PlayerReadyState> players;
    players.reserve(player_count);
    for (int32_t i = 0; i < player_count; ++i) {
        if (offset + 5 > length) {  // 4 bytes ID + 1 byte ready
            throw std::runtime_error("Invalid READY_PLAYERS message: incomplete player data");
        }
        PlayerReadyState player;
        player.client_id = readInt32(data, offset);
        player.ready = readUint8(data, offset) != 0;
        players.push_back(player);
    }
    return players;
}

void BinaryProtocol::deserializeGameStart(const uint8_t* data, size_t length)
{
    (void)data;
    if (length < 1) {
        throw std::runtime_error("Invalid GAME_START message: too short");
    }
}

MissileSpawnData BinaryProtocol::deserializeMissileSpawn(const uint8_t* data, size_t length)
{
    if (length < 19) {  // 1 byte type + 4 (id) + 4 (x) + 4 (y) + 1 (type) + 4 (vx) + 1 (charge_level)
        throw std::runtime_error("Invalid MISSILE_SPAWN message: too short");
    }
    size_t offset = 1;
    MissileSpawnData dataStruct;
    dataStruct.id = readInt32(data, offset);
    dataStruct.x = readFloat(data, offset);
    dataStruct.y = readFloat(data, offset);
    dataStruct.type = readUint8(data, offset);
    dataStruct.vx = readFloat(data, offset);
    dataStruct.charge_level = readUint8(data, offset);
    return dataStruct;
}

int32_t BinaryProtocol::deserializeMissileDispawn(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes id
        throw std::runtime_error("Invalid MISSILE_DISPAWN message: too short");
    }
    size_t offset = 1;
    return readInt32(data, offset);
}

EnemySpawnData BinaryProtocol::deserializeEnemySpawn(const uint8_t* data, size_t length)
{
    if (length < 14) {  // 1 byte type + 4 (id) + 4 (x) + 4 (y) + 1 (type)
        throw std::runtime_error("Invalid ENEMY_SPAWN message: too short");
    }
    size_t offset = 1;
    EnemySpawnData dataStruct;
    dataStruct.id = readInt32(data, offset);
    dataStruct.x = readFloat(data, offset);
    dataStruct.y = readFloat(data, offset);
    dataStruct.type = readUint8(data, offset);
    return dataStruct;
}

std::vector<EnemyPosition> BinaryProtocol::deserializeEnemyUpdate(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes count
        throw std::runtime_error("Invalid ENEMY_UPDATE message: too short");
    }
    size_t offset = 1;
    int32_t enemy_count = readInt32(data, offset);
    size_t expected_size = 5 + (enemy_count * 12);
    if (length < expected_size) {
        throw std::runtime_error("Invalid ENEMY_UPDATE message: incomplete enemy data (expected " + std::to_string(expected_size) + " bytes, got " + std::to_string(length) + 
            " bytes for " + std::to_string(enemy_count) + " enemies)");
    }

    std::vector<EnemyPosition> enemies;
    enemies.reserve(enemy_count);
    for (int32_t i = 0; i < enemy_count; ++i) {
        EnemyPosition enemy;
        enemy.id = readInt32(data, offset);
        enemy.x = readFloat(data, offset);
        enemy.y = readFloat(data, offset);
        enemies.push_back(enemy);
    }
    return enemies;
}

int32_t BinaryProtocol::deserializeEnemyDestroy(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes id
        throw std::runtime_error("Invalid ENEMY_DESTROY message: too short");
    }
    size_t offset = 1;
    return readInt32(data, offset);
}

EnemyHitData BinaryProtocol::deserializeEnemyHit(const uint8_t* data, size_t length)
{
    if (length < 22) { // 1 + 4 + 4 + 1 + 4 + 4 + 4 = 22
        throw std::runtime_error("Invalid ENEMY_HIT message: too short");
    }
    size_t offset = 1;
    EnemyHitData hit;
    hit.enemy_id = readInt32(data, offset);
    hit.missile_id = readInt32(data, offset);
    hit.missile_type = readUint8(data, offset);
    hit.remaining_hp = readInt32(data, offset);
    hit.x = readFloat(data, offset);
    hit.y = readFloat(data, offset);
    return hit;
}

PlayerCollisionData BinaryProtocol::deserializePlayerCollision(const uint8_t* data, size_t length)
{
    if (length < 25) { // 1 + 4 + 4 + 4 + 4 + 4 + 4 = 25
        throw std::runtime_error("Invalid PLAYER_COLLISION message: too short");
    }
    size_t offset = 1;
    PlayerCollisionData collision;
    collision.player_id = readInt32(data, offset);
    collision.enemy_id = readInt32(data, offset);
    collision.damage = readInt32(data, offset);
    collision.remaining_hp = readInt32(data, offset);
    collision.x = readFloat(data, offset);
    collision.y = readFloat(data, offset);
    return collision;
}

PlayerDeathData BinaryProtocol::deserializePlayerDeath(const uint8_t* data, size_t length)
{
    if (length < 14) { // 1 + 4 + 1 + 4 + 4 = 14
        throw std::runtime_error("Invalid PLAYER_DEATH message: too short");
    }
    size_t offset = 1;
    PlayerDeathData death;
    death.player_id = readInt32(data, offset);
    death.missile_type = readUint8(data, offset);
    death.x = readFloat(data, offset);
    death.y = readFloat(data, offset);
    return death;
}

std::vector<PlayerHatData> BinaryProtocol::deserializePlayerHats(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes count
        throw std::runtime_error("Invalid PLAYER_HATS message: too short");
    }
    size_t offset = 1;
    int32_t count = readInt32(data, offset);

    if (count < 0 || static_cast<size_t>(length) < 5 + static_cast<size_t>(count) * 5) {  // 1 + 4 + count * (4 + 1)
        throw std::runtime_error("Invalid PLAYER_HATS message: invalid count or too short");
    }

    std::vector<PlayerHatData> hats;
    hats.reserve(count);
    for (int32_t i = 0; i < count; ++i) {
        PlayerHatData hat;
        hat.player_id = readInt32(data, offset);
        hat.hat_id = readUint8(data, offset);
        hats.push_back(hat);
    }
    return hats;
}

GameInfoData BinaryProtocol::deserializeGameInfo(const uint8_t* data, size_t length)
{
    if (length < 9) {  // 1 byte type + 4 bytes elapsed_time + 4 bytes enemies_killed
        throw std::runtime_error("Invalid GAME_INFO message: too short");
    }
    size_t offset = 1;
    GameInfoData info;
    info.elapsed_time = readUint32(data, offset);
    info.enemies_killed = readInt32(data, offset);
    return info;
}

int32_t BinaryProtocol::deserializeBossAnimationStart(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes boss_id
        throw std::runtime_error("Invalid BOSS_ANIMATION_START message: too short");
    }
    size_t offset = 1;
    return readInt32(data, offset);
}

bool BinaryProtocol::deserializeFriendlyFireToggle(const uint8_t* data, size_t length)
{
    if (length < 2) {  // 1 byte type + 1 byte enabled
        throw std::runtime_error("Invalid FRIENDLY_FIRE_TOGGLE message: too short");
    }
    size_t offset = 1;
    return readUint8(data, offset) != 0;
}

std::vector<LobbyInfo> BinaryProtocol::deserializeResLobbyList(const uint8_t* data, size_t length)
{
    if (length < 3) { // 1 byte type + 2 bytes count
        throw std::runtime_error("Invalid RES_LOBBY_LIST message: too short");
    }
    size_t offset = 1;
    uint16_t count = readUint16(data, offset);
    std::vector<LobbyInfo> lobbies;
    lobbies.reserve(count);

    for (uint16_t i = 0; i < count; ++i) {
        LobbyInfo lobby;
        lobby.port = readUint16(data, offset);
        lobby.name = readString(data, offset, length - offset);
        lobby.currentPlayers = readUint8(data, offset);
        lobby.maxPlayers = readUint8(data, offset);
        lobbies.push_back(lobby);
    }
    return lobbies;
}

std::string BinaryProtocol::deserializeReqCreateLobby(const uint8_t* data, size_t length)
{
    if (length < 2) {
        throw std::runtime_error("Invalid REQ_CREATE_LOBBY message: too short");
    }
    size_t offset = 1;
    return readString(data, offset, length - offset);
}

uint16_t BinaryProtocol::deserializeResLobbyCreated(const uint8_t* data, size_t length)
{
    if (length < 3) {
        throw std::runtime_error("Invalid RES_LOBBY_CREATED message: too short");
    }
    size_t offset = 1;
    return readUint16(data, offset);
}

uint16_t BinaryProtocol::deserializeReqJoinLobby(const uint8_t* data, size_t length)
{
    if (length < 3) {
        throw std::runtime_error("Invalid REQ_JOIN_LOBBY message: too short");
    }
    size_t offset = 1;
    return readUint16(data, offset);
}

ErrorData BinaryProtocol::deserializeErrorHandler(const uint8_t* data, size_t length)
{
    if (length < 12) {
        throw std::runtime_error("Invalid ERROR_HANDLER message: too short");
    }
    size_t offset = 1;
    ErrorData error;
    error.error_code = static_cast<ErrorCode>(readUint16(data, offset));
    error.error_message = readString16(data, offset, length - offset - 8);
    error.timestamp = readUint64(data, offset);
    return error;
}

PowerUpSpawnData BinaryProtocol::deserializePowerUpSpawn(const uint8_t* data, size_t length)
{
    if (length < 14) { // 1 byte type + 4 bytes id + 4 bytes x + 4 bytes y + 1 byte type
        throw std::runtime_error("Invalid POWERUP_SPAWN message: too short");
    }
    size_t offset = 1;
    PowerUpSpawnData powerup;
    powerup.id = readInt32(data, offset);
    powerup.x = readFloat(data, offset);
    powerup.y = readFloat(data, offset);
    powerup.type = readUint8(data, offset);
    return powerup;
}

PowerUpCollectData BinaryProtocol::deserializePowerUpCollect(const uint8_t* data, size_t length)
{
    if (length < 9) { // 1 byte type + 4 bytes powerup_id + 4 bytes player_id
        throw std::runtime_error("Invalid POWERUP_COLLECT message: too short");
    }
    size_t offset = 1;
    PowerUpCollectData collect;
    collect.powerup_id = readInt32(data, offset);
    collect.player_id = readInt32(data, offset);
    return collect;
}

int32_t BinaryProtocol::deserializePowerUpDespawn(const uint8_t* data, size_t length)
{
    if (length < 5) { // 1 byte type + 4 bytes id
        throw std::runtime_error("Invalid POWERUP_DESPAWN message: too short");
    }
    size_t offset = 1;
    return readInt32(data, offset);
}

ChargedMissileStartData BinaryProtocol::deserializeChargedMissileStart(const uint8_t* data, size_t length)
{
    if (length < 6) { // 1 byte type + 4 bytes player_id + 1 byte charge_level
        throw std::runtime_error("Invalid CHARGED_MISSILE_START message: too short");
    }
    size_t offset = 1;
    ChargedMissileStartData start;
    start.player_id = readInt32(data, offset);
    start.charge_level = readUint8(data, offset);
    return start;
}

ChargedMissileLaunchData BinaryProtocol::deserializeChargedMissileLaunch(const uint8_t* data, size_t length)
{
    if (length < 6) { // 1 byte type + 4 bytes player_id + 1 byte charge_level
        throw std::runtime_error("Invalid CHARGED_MISSILE_LAUNCH message: too short");
    }
    size_t offset = 1;
    ChargedMissileLaunchData launch;
    launch.player_id = readInt32(data, offset);
    launch.charge_level = readUint8(data, offset);
    return launch;
}

uint8_t BinaryProtocol::readUint8(const uint8_t* data, size_t& offset)
{
    return data[offset++];
}

uint16_t BinaryProtocol::readUint16(const uint8_t* data, size_t& offset)
{
    uint16_t value = (static_cast<uint16_t>(data[offset]) << 8) |
                     static_cast<uint16_t>(data[offset + 1]);
    offset += 2;
    return value;
}

int32_t BinaryProtocol::readInt32(const uint8_t* data, size_t& offset)
{
    int32_t value = (static_cast<int32_t>(data[offset]) << 24) |
        (static_cast<int32_t>(data[offset + 1]) << 16) |
        (static_cast<int32_t>(data[offset + 2]) << 8) |
        static_cast<int32_t>(data[offset + 3]);
    offset += 4;
    return value;
}

float BinaryProtocol::readFloat(const uint8_t* data, size_t& offset)
{
    uint32_t raw = (static_cast<uint32_t>(data[offset]) << 24) |
        (static_cast<uint32_t>(data[offset + 1]) << 16) |
        (static_cast<uint32_t>(data[offset + 2]) << 8) |
        static_cast<uint32_t>(data[offset + 3]);
    offset += 4;
    float value;
    std::memcpy(&value, &raw, sizeof(float));
    return value;
}

std::string BinaryProtocol::readString(const uint8_t* data, size_t& offset, size_t max_length)
{
    if (max_length < 1) {
        throw std::runtime_error("Invalid string: no length byte");
    }
    uint8_t length = readUint8(data, offset);
    if (offset + length > offset + max_length - 1) {
        throw std::runtime_error("Invalid string: length exceeds buffer");
    }
    std::string str;
    str.reserve(length);
    for (uint8_t i = 0; i < length; ++i) {
        str.push_back(static_cast<char>(data[offset++]));
    }
    return str;
}

uint32_t BinaryProtocol::readUint32(const uint8_t* data, size_t& offset)
{
    uint32_t value = (static_cast<uint32_t>(data[offset]) << 24) |
        (static_cast<uint32_t>(data[offset + 1]) << 16) |
        (static_cast<uint32_t>(data[offset + 2]) << 8) |
        static_cast<uint32_t>(data[offset + 3]);
    offset += 4;
    return value;
}

uint64_t BinaryProtocol::readUint64(const uint8_t* data, size_t& offset)
{
    uint64_t value = (static_cast<uint64_t>(data[offset]) << 56) |
        (static_cast<uint64_t>(data[offset + 1]) << 48) |
        (static_cast<uint64_t>(data[offset + 2]) << 40) |
        (static_cast<uint64_t>(data[offset + 3]) << 32) |
        (static_cast<uint64_t>(data[offset + 4]) << 24) |
        (static_cast<uint64_t>(data[offset + 5]) << 16) |
        (static_cast<uint64_t>(data[offset + 6]) << 8) |
        static_cast<uint64_t>(data[offset + 7]);
    offset += 8;
    return value;
}

std::string BinaryProtocol::readString16(const uint8_t* data, size_t& offset, size_t max_length)
{
    if (max_length < 2) {
        throw std::runtime_error("Invalid string16: no length bytes");
    }
    // Read big-endian uint16
    uint16_t length = (static_cast<uint16_t>(data[offset]) << 8) | static_cast<uint16_t>(data[offset + 1]);
    offset += 2;

    if (offset + length > offset + max_length - 2) {
        throw std::runtime_error("Invalid string16: length exceeds buffer");
    }
    std::string str;
    str.reserve(length);
    for (uint16_t i = 0; i < length; ++i) {
        str.push_back(static_cast<char>(data[offset++]));
    }
    return str;
}

} // namespace BINARY