/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** BinaryProtocol.cpp - Binary protocol implementation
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

std::vector<uint8_t> BinaryProtocol::serializeGameStart(int32_t level)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::GAME_START));
    writeInt32(buffer, level);
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeConnectionRefused()
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::CONNECTION_REFUSED));
    return buffer;
}

std::vector<uint8_t> BinaryProtocol::serializeMissileSpawn(int32_t id, float x, float y, uint8_t type, float vx)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::MISSILE_SPAWN));
    writeInt32(buffer, id);
    writeFloat(buffer, x);
    writeFloat(buffer, y);
    writeUint8(buffer, type);
    writeFloat(buffer, vx);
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

int32_t BinaryProtocol::deserializeGameStart(const uint8_t* data, size_t length)
{
    if (length < 5) {  // 1 byte type + 4 bytes level
        throw std::runtime_error("Invalid GAME_START message: too short");
    }
    size_t offset = 1;  // Skip message type
    return readInt32(data, offset);
}

MissileSpawnData BinaryProtocol::deserializeMissileSpawn(const uint8_t* data, size_t length)
{
    if (length < 18) {  // 1 byte type + 4 (id) + 4 (x) + 4 (y) + 1 (type) + 4 (vx)
        throw std::runtime_error("Invalid MISSILE_SPAWN message: too short");
    }
    size_t offset = 1;  // Skip message type
    MissileSpawnData dataStruct;
    dataStruct.id = readInt32(data, offset);
    dataStruct.x = readFloat(data, offset);
    dataStruct.y = readFloat(data, offset);
    dataStruct.type = readUint8(data, offset);
    dataStruct.vx = readFloat(data, offset);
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
    size_t offset = 1;  // Skip message type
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
    size_t offset = 1;  // Skip message type
    int32_t enemy_count = readInt32(data, offset);
    std::vector<EnemyPosition> enemies;
    enemies.reserve(enemy_count);
    for (int32_t i = 0; i < enemy_count; ++i) {
        if (offset + 12 > length) {  // 4 + 4 + 4 bytes per enemy
            throw std::runtime_error("Invalid ENEMY_UPDATE message: incomplete enemy data");
        }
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

std::vector<uint8_t> BinaryProtocol::serializePlayerDeath(const PlayerDeathData& death)
{
    std::vector<uint8_t> buffer;
    writeUint8(buffer, static_cast<uint8_t>(MessageType::PLAYER_DEATH));
    writeInt32(buffer, death.player_id);
    writeFloat(buffer, death.x);
    writeFloat(buffer, death.y);
    return buffer;
}

PlayerDeathData BinaryProtocol::deserializePlayerDeath(const uint8_t* data, size_t length)
{
    if (length < 13) { // 1 + 4 + 4 + 4 = 13
        throw std::runtime_error("Invalid PLAYER_DEATH message: too short");
    }
    size_t offset = 1;
    PlayerDeathData death;
    death.player_id = readInt32(data, offset);
    death.x = readFloat(data, offset);
    death.y = readFloat(data, offset);
    return death;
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
    // Limit message to 65535 characters (2 bytes length)
    uint16_t length = static_cast<uint16_t>(std::min(str.length(), size_t(65535)));
    // Write length as big-endian uint16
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
    // big-endian
    int32_t value = (static_cast<int32_t>(data[offset]) << 24) |
        (static_cast<int32_t>(data[offset + 1]) << 16) |
        (static_cast<int32_t>(data[offset + 2]) << 8) |
        static_cast<int32_t>(data[offset + 3]);
    offset += 4;
    return value;
}

float BinaryProtocol::readFloat(const uint8_t* data, size_t& offset)
{
    // big-endian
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