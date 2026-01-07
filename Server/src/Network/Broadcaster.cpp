/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** Broadcaster.cpp
*/

#include "../../include/Network/Broadcaster.hpp"

Broadcaster::Broadcaster(ClientManager& client_manager, UdpSocket& socket, entt::registry& registry, uint32_t& sequence_id, bool debug_mode)
    : _client_manager(client_manager), _socket(socket), _registry(registry), _is_debug_mode(debug_mode), _sequence_id(sequence_id)
{
}

Broadcaster::~Broadcaster()
{
}

template<typename ComponentType, typename DataType>
void Broadcaster::broadcastComponentData(
    const std::function<DataType(const ComponentType&, int)>& converter,
    const std::function<std::vector<uint8_t>(const std::vector<DataType>&)>& serializer
) {
    std::vector<DataType> data_list;
    auto view = _registry.view<ComponentType, Components::NetworkId>();

    for (auto entity : view) {
        const auto& component = view.template get<ComponentType>(entity);
        const auto& netId = view.template get<Components::NetworkId>(entity);
        data_list.push_back(converter(component, netId.id));
    }
    auto message = serializer(data_list);
    broadcastToAll(message);
}

void Broadcaster::broadcastToAll(const std::vector<uint8_t>& data)
{
    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected) {
            _socket.sendTo(reinterpret_cast<const char*>(data.data()), data.size(), client.address, client.addr_len);
        }
    }
}

void Broadcaster::broadcastPlayerCount()
{
    size_t player_count = _client_manager.getClientCount();
    auto data = BINARY::BinaryProtocol::serializePlayerCount(static_cast<int32_t>(player_count));

    if (_is_debug_mode) {
        std::cout << "[SERVER] PLAYER_COUNT: " << player_count << " joueurs connectés" << std::endl;
    }

    broadcastToAll(data);
}

void Broadcaster::broadcastShipPositions()
{
    std::vector<BINARY::ShipPosition> ships;
    auto view = _registry.view<Components::Position, Components::NetworkId, Components::Player>();

    for (auto entity : view) {
        const auto& pos = view.get<Components::Position>(entity);
        const auto& netId = view.get<Components::NetworkId>(entity);
        BINARY::ShipPosition ship;
        ship.client_id = netId.id;
        ship.x = pos.x;
        ship.y = pos.y;
        ships.push_back(ship);
    }

    auto message = BINARY::BinaryProtocol::serializeShips(ships, _sequence_id++);
    broadcastToAll(message);
}

void Broadcaster::broadcastPlayerNames()
{
    broadcastComponentData<Components::Name, BINARY::PlayerName>(
        [](const Components::Name& name, int netId) {
            BINARY::PlayerName player;
            player.client_id = netId;
            player.name = name.value;
            return player;
        },
        BINARY::BinaryProtocol::serializePlayerNames
    );
}

void Broadcaster::broadcastPlayerHats()
{
    broadcastComponentData<Components::HatData, BINARY::PlayerHatData>(
        [](const Components::HatData& hat, int netId) {
            BINARY::PlayerHatData player_hat;
            player_hat.player_id = netId;
            player_hat.hat_id = hat.hat_id;
            return player_hat;
        },
        BINARY::BinaryProtocol::serializePlayerHats
    );
}

void Broadcaster::broadcastReadyStates()
{
    broadcastComponentData<Components::IsReady, BINARY::PlayerReadyState>(
        [](const Components::IsReady& ready, int netId) {
            BINARY::PlayerReadyState state;
            state.client_id = netId;
            state.ready = ready.ready;
            return state;
        },
        BINARY::BinaryProtocol::serializeReadyPlayers
    );
}

void Broadcaster::broadcastGameStart()
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeGameStart();
    broadcastToAll(data);
}

void Broadcaster::broadcastMissileDispawn(int32_t id)
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeMissileDispawn(id);
    broadcastToAll(data);
}

void Broadcaster::broadcastEnemySpawn(int32_t id, float x, float y, uint8_t type)
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeEnemySpawn(id, x, y, type);
    broadcastToAll(data);
}

void Broadcaster::broadcastEnemyPositions()
{
    auto view = _registry.view<Components::Enemy, Components::Position, Components::NetworkId>();
    std::vector<BINARY::EnemyPosition> enemies;

    for (auto entity : view) {
        const auto& pos = view.get<Components::Position>(entity);
        const auto& netId = view.get<Components::NetworkId>(entity);
        BINARY::EnemyPosition enemy;
        enemy.id = netId.id;
        enemy.x = pos.x;
        enemy.y = pos.y;
        enemies.push_back(enemy);
    }
    if (!enemies.empty()) {
        auto data = BINARY::BinaryProtocol::serializeEnemyUpdate(enemies);
        broadcastToAll(data);
    }
}

void Broadcaster::broadcastEnemyDestroy(int32_t id)
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeEnemyDestroy(id);
    broadcastToAll(data);
}

void Broadcaster::broadcastEnemyHit(const BINARY::EnemyHitData& hit)
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeEnemyHit(hit);
    broadcastToAll(data);
}
void Broadcaster::broadcastPlayerCollision(const BINARY::PlayerCollisionData& collision)
{
    auto data = BINARY::BinaryProtocol::serializePlayerCollision(collision);
    broadcastToAll(data);
}

void Broadcaster::broadcastPlayerDeath(const BINARY::PlayerDeathData& death)
{
    auto data = BINARY::BinaryProtocol::serializePlayerDeath(death);
    broadcastToAll(data);
}

void Broadcaster::broadcastGameInfo(const BINARY::GameInfoData& info)
{
    auto data = BINARY::BinaryProtocol::serializeGameInfo(info);
    broadcastToAll(data);
}

void Broadcaster::broadcastBossAnimationStart(int32_t boss_id)
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeBossAnimationStart(boss_id);
    broadcastToAll(data);
    if (_is_debug_mode)
        std::cout << "[Broadcaster] Boss animation start broadcasted for boss ID: " << boss_id << std::endl;
}

void Broadcaster::broadcastFriendlyFireToggle(bool enabled)
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeFriendlyFireToggle(enabled);
    broadcastToAll(data);
    if (_is_debug_mode) {
        std::cout << "[Broadcaster] Friendly fire state broadcasted: " << (enabled ? "enabled" : "disabled") << std::endl;
    }
}
void Broadcaster::broadcastPowerUpSpawn(int32_t id, float x, float y, uint8_t type)
{
    auto message = BINARY::BinaryProtocol::serializePowerUpSpawn(id, x, y, type);
    broadcastToAll(message);

    if (_is_debug_mode) {
        std::cout << "[BROADCAST] PowerUp spawn: ID " << id << " Type " << (int)type << " at (" << x << ", " << y << ")" << std::endl;
    }
}

void Broadcaster::broadcastPowerUpCollect(int32_t powerup_id, int32_t player_id)
{
    auto message = BINARY::BinaryProtocol::serializePowerUpCollect(powerup_id, player_id);
    broadcastToAll(message);

    if (_is_debug_mode) {
        std::cout << "[BROADCAST] PowerUp collect: PowerUp " << powerup_id << " by Player " << player_id << std::endl;
    }
}

void Broadcaster::broadcastPowerUpDespawn(int32_t id)
{
    auto message = BINARY::BinaryProtocol::serializePowerUpDespawn(id);
    broadcastToAll(message);

    if (_is_debug_mode) {
        std::cout << "[BROADCAST] PowerUp despawn: ID " << id << std::endl;
    }
}
