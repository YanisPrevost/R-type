/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** BinaryProtocol.hpp - Binary protocol serialization/deserialization
*/

#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
#include <map>

namespace BINARY {

/**
 * Binary Protocol Format:
 *
 * All messages start with:
 * [1 byte: MessageType] [payload...]
 *
 * Message Types:
 * - HELLO (0x01): No payload
 * - ID (0x02): [4 bytes: client_id]
 * - PLAYER_COUNT (0x03): [4 bytes: count]
 * - SHIPS (0x04): [4 bytes: ship_count] + for each ship: [4 bytes: id][4 bytes: x][4 bytes: y]
 * - PLAYER_NAMES (0x05): [4 bytes: player_count] + for each: [4 bytes: id][1 byte: name_len][name_len bytes: name]
 * - DISCONNECT (0x06): No payload
 * - SET_NAME (0x07): [1 byte: name_len][name_len bytes: name]
 * - INPUT (0x08): [1 byte: key] (Z=0x01, Q=0x02, S=0x03, D=0x04)
 * - CHAT_MESSAGE (0x0B): [2 bytes: msg_len][msg_len bytes: message]
 */

enum class MessageType : uint8_t {
    HELLO = 0x01,
    ID = 0x02,
    PLAYER_COUNT = 0x03,
    SHIPS = 0x04,
    PLAYER_NAMES = 0x05,
    DISCONNECT = 0x06,
    SET_NAME = 0x07,
    INPUT = 0x08,
    PING = 0x09,
    PONG = 0x0A,
    CHAT_MESSAGE = 0x0B,
    READY = 0x0C,
    READY_PLAYERS = 0x0D,
    GAME_START = 0x0E,
    CONNECTION_REFUSED = 0x0F,
    MISSILE_SPAWN = 0x10,
    MISSILE_DISPAWN = 0x11,
    ENEMY_SPAWN = 0x12,
    ENEMY_UPDATE = 0x13,
    ENEMY_DESTROY = 0x14,
    ENEMY_HIT = 0x15,
    PLAYER_COLLISION = 0x16,
    PLAYER_DEATH = 0x17,
    PLAYER_HATS = 0x18,
    GAME_INFO = 0x19,
    BOSS_ANIMATION_START = 0x1A,
    FRIENDLY_FIRE_TOGGLE = 0x1B,
    POWERUP_SPAWN = 0x1C,
    POWERUP_COLLECT = 0x1D,
    POWERUP_DESPAWN = 0x1E,
    CHARGED_MISSILE_START = 0x1F,
    CHARGED_MISSILE_LAUNCH = 0x20,
    CHARGED_MISSILE_UPDATE = 0x21,
    REQ_LOBBY_LIST = 0x50,
    RES_LOBBY_LIST = 0x51,
    REQ_CREATE_LOBBY = 0x52,
    RES_LOBBY_CREATED = 0x53,
    REQ_JOIN_LOBBY = 0x54,
    ERROR_HANDLER = 0xFF
};

enum class ErrorCode : uint16_t {
    UNKNOWN_ERROR = 0x00,
    PACKET_LOSS = 0x01,
    SERVER_CRASH = 0x02,
    CONNECTION_TIMEOUT = 0x03,
    INVALID_PACKET = 0x04,
    SERVER_FULL = 0x05,
    GAME_ERROR = 0x06,
    NETWORK_ERROR = 0x07,
    AUTHENTICATION_FAILED = 0x08,
    VERSION_MISMATCH = 0x09
};

enum class InputKey : uint8_t {
    Z = 0x01,  // Haut
    Q = 0x02,  // Gauche
    S = 0x03,  // Bas
    D = 0x04,   // Droite
    SPACE = 0x05, // Tir Type 1
    A = 0x06,     // Tir Type 2
    E = 0x07,     // Tir Type 3
    R = 0x08,     // Tir Type 4 - Laser
    F_PRESS = 0x09,   // Début charge missile
    F_RELEASE = 0x0A  // Fin charge missile
};

struct MissileSpawnData {
    int32_t id;
    float x;
    float y;
    uint8_t type;
    float vx;
    uint8_t charge_level;
};

struct EnemySpawnData {
    int32_t id;
    float x;
    float y;
    uint8_t type;
};

struct EnemyPosition {
    int32_t id;
    float x;
    float y;
};

struct EnemyHitData {
    int32_t enemy_id;
    int32_t missile_id;
    uint8_t missile_type;
    int32_t remaining_hp;
    float x;
    float y;
};

struct PlayerCollisionData {
    int32_t player_id;
    int32_t enemy_id;
    int32_t damage;
    int32_t remaining_hp;
    float x;
    float y;
};

struct PlayerDeathData {
    int32_t player_id;
    uint8_t missile_type;
    float x;
    float y;
};

struct PlayerHatData {
    int32_t player_id;
    uint8_t hat_id;  // 0 = no hat, 1-11 = hat number
};

struct GameInfoData {
    uint32_t elapsed_time;
    int32_t enemies_killed;
};

struct PowerUpSpawnData {
    int32_t id;
    float x;
    float y;
    uint8_t type;
};

struct PowerUpCollectData {
    int32_t powerup_id;
    int32_t player_id;
};

struct ChargedMissileStartData {
    int32_t player_id;
    uint8_t charge_level;
};

struct ChargedMissileLaunchData {
    int32_t player_id;
    uint8_t charge_level;
};

struct ShipPosition {
    int32_t client_id;
    float x;
    float y;
};

struct PlayerName {
    int32_t client_id;
    std::string name;
};

struct PlayerReadyState {
    int32_t client_id;
    bool ready;
};

struct LobbyInfo {
    uint16_t port;
    std::string name;
    uint8_t currentPlayers;
    uint8_t maxPlayers;
};

struct ErrorData {
    ErrorCode error_code;
    std::string error_message;
    uint64_t timestamp;
};

class BinaryProtocol {
    public:
        // Serialization methods
        static std::vector<uint8_t> serializeHello();
        static std::vector<uint8_t> serializeID(int32_t client_id);
        static std::vector<uint8_t> serializePlayerCount(int32_t count);
        static std::vector<uint8_t> serializeShips(const std::vector<ShipPosition>& ships, uint32_t sequence_id = 0);
        static std::vector<uint8_t> serializePlayerNames(const std::vector<PlayerName>& players);
        static std::vector<uint8_t> serializeDisconnect();
        static std::vector<uint8_t> serializeSetName(const std::string& name);
        static std::vector<uint8_t> serializeInput(InputKey key);
        static std::vector<uint8_t> serializePing(uint64_t timestamp);
        static std::vector<uint8_t> serializePong(uint64_t timestamp);
        static std::vector<uint8_t> serializeChatMessage(const std::string& message);
        static std::vector<uint8_t> serializeReady(bool ready);
        static std::vector<uint8_t> serializeReadyPlayers(const std::vector<PlayerReadyState>& players);
        static std::vector<uint8_t> serializeGameStart();
        static std::vector<uint8_t> serializeConnectionRefused();
        static std::vector<uint8_t> serializeMissileSpawn(int32_t id, float x, float y, uint8_t type, float vx, uint8_t charge_level = 0);
        static std::vector<uint8_t> serializeMissileDispawn(int32_t id);
        static std::vector<uint8_t> serializeEnemySpawn(int32_t id, float x, float y, uint8_t type);
        static std::vector<uint8_t> serializeEnemyUpdate(const std::vector<EnemyPosition>& enemies);
        static std::vector<uint8_t> serializeEnemyDestroy(int32_t id);
        static std::vector<uint8_t> serializeEnemyHit(const EnemyHitData& hit);
        static std::vector<uint8_t> serializePlayerCollision(const PlayerCollisionData& collision);
        static std::vector<uint8_t> serializePlayerDeath(const PlayerDeathData& death);
        static std::vector<uint8_t> serializePlayerHats(const std::vector<PlayerHatData>& hats);
        static std::vector<uint8_t> serializeGameInfo(const GameInfoData& info);
        static std::vector<uint8_t> serializeBossAnimationStart(int32_t boss_id);
        static std::vector<uint8_t> serializeFriendlyFireToggle(bool enabled);
        static std::vector<uint8_t> serializePowerUpSpawn(int32_t id, float x, float y, uint8_t type);
        static std::vector<uint8_t> serializePowerUpCollect(int32_t powerup_id, int32_t player_id);
        static std::vector<uint8_t> serializePowerUpDespawn(int32_t id);
        static std::vector<uint8_t> serializeChargedMissileStart(int32_t player_id, uint8_t charge_level);
        static std::vector<uint8_t> serializeChargedMissileLaunch(int32_t player_id, uint8_t charge_level);
        static std::vector<uint8_t> serializeChargedMissileUpdate(int32_t player_id, uint8_t charge_level);
        static std::vector<uint8_t> serializeReqLobbyList();
        static std::vector<uint8_t> serializeResLobbyList(const std::vector<LobbyInfo>& lobbies);
        static std::vector<uint8_t> serializeReqCreateLobby(const std::string& name);
        static std::vector<uint8_t> serializeResLobbyCreated(uint16_t port);
        static std::vector<uint8_t> serializeReqJoinLobby(uint16_t port);
        static std::vector<uint8_t> serializeErrorHandler(ErrorCode code, const std::string& message, uint64_t timestamp);

        // Deserialization methods
        static MessageType getMessageType(const uint8_t* data, size_t length);
        static int32_t deserializeID(const uint8_t* data, size_t length);
        static int32_t deserializePlayerCount(const uint8_t* data, size_t length);
        static std::pair<uint32_t, std::vector<ShipPosition>> deserializeShips(const uint8_t* data, size_t length);
        static std::vector<PlayerName> deserializePlayerNames(const uint8_t* data, size_t length);
        static std::string deserializeSetName(const uint8_t* data, size_t length);
        static InputKey deserializeInput(const uint8_t* data, size_t length);
        static uint64_t deserializePingPong(const uint8_t* data, size_t length);
        static std::string deserializeChatMessage(const uint8_t* data, size_t length);
        static bool deserializeReady(const uint8_t* data, size_t length);
        static std::vector<PlayerReadyState> deserializeReadyPlayers(const uint8_t* data, size_t length);
        static void deserializeGameStart(const uint8_t* data, size_t length);
        static MissileSpawnData deserializeMissileSpawn(const uint8_t* data, size_t length);
        static int32_t deserializeMissileDispawn(const uint8_t* data, size_t length);
        static EnemySpawnData deserializeEnemySpawn(const uint8_t* data, size_t length);
        static std::vector<EnemyPosition> deserializeEnemyUpdate(const uint8_t* data, size_t length);
        static int32_t deserializeEnemyDestroy(const uint8_t* data, size_t length);
        static EnemyHitData deserializeEnemyHit(const uint8_t* data, size_t length);
        static PlayerCollisionData deserializePlayerCollision(const uint8_t* data, size_t length);
        static PlayerDeathData deserializePlayerDeath(const uint8_t* data, size_t length);
        static std::vector<PlayerHatData> deserializePlayerHats(const uint8_t* data, size_t length);
        static GameInfoData deserializeGameInfo(const uint8_t* data, size_t length);
        static bool deserializeFriendlyFireToggle(const uint8_t* data, size_t length);
        static int32_t deserializeBossAnimationStart(const uint8_t* data, size_t length);
        static PowerUpSpawnData deserializePowerUpSpawn(const uint8_t* data, size_t length);
        static PowerUpCollectData deserializePowerUpCollect(const uint8_t* data, size_t length);
        static int32_t deserializePowerUpDespawn(const uint8_t* data, size_t length);
        static ChargedMissileStartData deserializeChargedMissileStart(const uint8_t* data, size_t length);
        static ChargedMissileLaunchData deserializeChargedMissileLaunch(const uint8_t* data, size_t length);
        static std::vector<LobbyInfo> deserializeResLobbyList(const uint8_t* data, size_t length);
        static std::string deserializeReqCreateLobby(const uint8_t* data, size_t length);
        static uint16_t deserializeResLobbyCreated(const uint8_t* data, size_t length);
        static uint16_t deserializeReqJoinLobby(const uint8_t* data, size_t length);
        static ErrorData deserializeErrorHandler(const uint8_t* data, size_t length);

    private:
        // Helper functions for writing binary data
        static void writeUint8(std::vector<uint8_t>& buffer, uint8_t value);
        static void writeUint16(std::vector<uint8_t>& buffer, uint16_t value);
        static void writeInt32(std::vector<uint8_t>& buffer, int32_t value);
        static void writeUint32(std::vector<uint8_t>& buffer, uint32_t value);
        static void writeUint64(std::vector<uint8_t>& buffer, uint64_t value);
        static void writeFloat(std::vector<uint8_t>& buffer, float value);
        static void writeString(std::vector<uint8_t>& buffer, const std::string& str);
        static void writeString16(std::vector<uint8_t>& buffer, const std::string& str);

        // Helper functions for reading binary data
        static uint8_t readUint8(const uint8_t* data, size_t& offset);
        static uint16_t readUint16(const uint8_t* data, size_t& offset);
        static int32_t readInt32(const uint8_t* data, size_t& offset);
        static uint32_t readUint32(const uint8_t* data, size_t& offset);
        static uint64_t readUint64(const uint8_t* data, size_t& offset);
        static float readFloat(const uint8_t* data, size_t& offset);
        static std::string readString(const uint8_t* data, size_t& offset, size_t max_length);
        static std::string readString16(const uint8_t* data, size_t& offset, size_t max_length);
    };

} // namespace BINARY
