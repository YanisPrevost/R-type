/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** MessageHandler.cpp
*/

#include "../../include/Network/MessageHandler.hpp"
#include "../../include/ServerCore.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include "../../include/ServerConfig.hpp"
#include <algorithm>

MessageHandler::MessageHandler(ClientManager& client_manager, UdpSocket& socket, entt::registry& registry, bool debug_mode)
    : _client_manager(client_manager), _socket(socket), _registry(registry), _is_debug_mode(debug_mode), _server_core(nullptr)
{
    _broadcaster = std::make_unique<Broadcaster>(_client_manager, _socket, _registry, _sequence_id, debug_mode);
    initializeHandlers();
}

MessageHandler::~MessageHandler()
{
}

void MessageHandler::initializeHandlers()
{
    _message_handlers[BINARY::MessageType::HELLO] = makeConnectHandler();
    _message_handlers[BINARY::MessageType::DISCONNECT] = makeSimpleHandler([this](int client_id) { handleDisconnect(client_id); });
    _message_handlers[BINARY::MessageType::SET_NAME] = makeDataHandler([this](auto* data, auto len, auto id) { handleSetName(data, len, id); });
    _message_handlers[BINARY::MessageType::INPUT] = makeDataHandler([this](auto* data, auto len, auto id) { handleInput(data, len, id); });
    _message_handlers[BINARY::MessageType::PING] = makeDataHandler([this](auto* data, auto len, auto id) { handlePing(data, len, id); });
    _message_handlers[BINARY::MessageType::CHAT_MESSAGE] = makeDataHandler([this](auto* data, auto len, auto id) { handleChatMessage(data, len, id); });
    _message_handlers[BINARY::MessageType::READY] = makeDataHandler([this](auto* data, auto len, auto id) { handleReady(data, len, id); });
    _message_handlers[BINARY::MessageType::PLAYER_HATS] = makeDataHandler([this](auto* data, auto len, auto id) { handlePlayerHats(data, len, id); });
    _message_handlers[BINARY::MessageType::FRIENDLY_FIRE_TOGGLE] = makeDataHandler([this](auto* data, auto len, auto id) { handleFriendlyFireToggle(data, len, id); });
}

void MessageHandler::handleConnect(int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    // Vérifier si une partie est en cours
    if (_server_core && _server_core->isGameStarted()) {
        std::cout << "[SERVER] Connexion refusée pour le client " << client_id << " - Partie en cours" << std::endl;
        auto refused_msg = BINARY::BinaryProtocol::serializeConnectionRefused();
        _socket.sendTo(reinterpret_cast<const char*>(refused_msg.data()), refused_msg.size(), client_addr, addr_len);
        _client_manager.disconnectClient(client_id);
        return;
    }

    auto hello_data = BINARY::BinaryProtocol::serializeHello();
    _socket.sendTo(reinterpret_cast<const char*>(hello_data.data()), hello_data.size(), client_addr, addr_len);
    auto id_data = BINARY::BinaryProtocol::serializeID(client_id);
    _socket.sendTo(reinterpret_cast<const char*>(id_data.data()), id_data.size(), client_addr, addr_len);
    std::cout << "[SERVER] Client " << client_id << " connecté" << std::endl;
    _broadcaster->broadcastPlayerCount();
    _broadcaster->broadcastPlayerNames();
    _broadcaster->broadcastPlayerHats();
    _broadcaster->broadcastShipPositions();
    _broadcaster->broadcastReadyStates();
    auto ff_data = BINARY::BinaryProtocol::serializeFriendlyFireToggle(_server_core->isFriendlyFireEnabled());
    _socket.sendTo(reinterpret_cast<const char*>(ff_data.data()), ff_data.size(), client_addr, addr_len);

}

void MessageHandler::handleDisconnect(int client_id)
{
    std::cout << "[SERVER] Client " << client_id << " demande la déconnexion" << std::endl;

    ClientInfo* client = _client_manager.getClient(client_id);
    std::string player_name = "Player" + std::to_string(client_id);

    if (client && client->entity_id != entt::null && _registry.valid(client->entity_id)) {
        auto* name_comp = _registry.try_get<Components::Name>(client->entity_id);
        if (name_comp && !name_comp->value.empty()) {
            player_name = name_comp->value;
        }
    }
    _client_manager.disconnectClient(client_id);
    _broadcaster->broadcastPlayerCount();
    _broadcaster->broadcastPlayerNames();
    _broadcaster->broadcastReadyStates();
    std::string leave_message = player_name + " est parti.";
    auto chat_data = BINARY::BinaryProtocol::serializeChatMessage(leave_message);
    _broadcaster->broadcastToAll(chat_data);
}

void MessageHandler::handleSetName(const uint8_t* data, size_t length, int client_id)
{
    std::string new_name = BINARY::BinaryProtocol::deserializeSetName(data, length);
    ClientInfo* client = _client_manager.getClient(client_id);

    if (client && client->entity_id != entt::null && _registry.valid(client->entity_id)) {
        auto* name_comp = _registry.try_get<Components::Name>(client->entity_id);
        if (name_comp) {
            if (!new_name.empty()) {
                if (new_name == "Player") name_comp->value = "Player " + std::to_string(client_id);
                else name_comp->value = new_name;
            }
            _broadcaster->broadcastPlayerNames();
            if (!client->has_joined) {
                client->has_joined = true;
                std::string join_message = name_comp->value + " a rejoint.";
                auto chat_data = BINARY::BinaryProtocol::serializeChatMessage(join_message);
                _broadcaster->broadcastToAll(chat_data);
            }
        }
    }
}

void MessageHandler::processMessage(const uint8_t* data, size_t length, int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    if (length < 1) { return; }

    try {
        BINARY::MessageType msg_type = BINARY::BinaryProtocol::getMessageType(data, length);
        auto it = _message_handlers.find(msg_type);

        if (it != _message_handlers.end()) {
            it->second(data, length, client_id, client_addr, addr_len);
        } else if (_is_debug_mode) {
            std::cerr << "[SERVER] Unknown message type: " << static_cast<int>(msg_type) << std::endl;
        }
    } catch (const std::exception& e) {
        if (_is_debug_mode) {
            std::cerr << "[SERVER] Error processing message: " << e.what() << std::endl;
        }
    }
}

void MessageHandler::sendToClient(const std::vector<uint8_t>& data, int client_id)
{
    ClientInfo* client = _client_manager.getClient(client_id);
    if (client && client->connected) {
        _socket.sendTo(reinterpret_cast<const char*>(data.data()), data.size(), client->address, client->addr_len);
    }
}

void MessageHandler::handlePing(const uint8_t* data, size_t length, int client_id)
{
    uint64_t timestamp = BINARY::BinaryProtocol::deserializePingPong(data, length);
    auto pong_msg = BINARY::BinaryProtocol::serializePong(timestamp);
    sendToClient(pong_msg, client_id);
}

void MessageHandler::handleChatMessage(const uint8_t* data, size_t length, int client_id)
{
    std::string message_content = BINARY::BinaryProtocol::deserializeChatMessage(data, length);
    ClientInfo* client = _client_manager.getClient(client_id);

    if (client && client->entity_id != entt::null && _registry.valid(client->entity_id)) {
        std::string sender_name = "Player" + std::to_string(client_id);
        auto* name_comp = _registry.try_get<Components::Name>(client->entity_id);

        if (name_comp && !name_comp->value.empty()) {
            sender_name = name_comp->value;
        }
        std::string formatted_message = sender_name + ": " + message_content;
        if (_is_debug_mode) {
            std::cout << "[SERVER] Chat message from " << sender_name << ": " << message_content << std::endl;
        }
        auto chat_data = BINARY::BinaryProtocol::serializeChatMessage(formatted_message);
        _broadcaster->broadcastToAll(chat_data);
    }
}

void MessageHandler::handleInput(const uint8_t* data, size_t length, int client_id)
{
    BINARY::InputKey key = BINARY::BinaryProtocol::deserializeInput(data, length);

    //si le joueur est mort
    ClientInfo* client = _client_manager.getClient(client_id);
    if (client && client->entity_id != entt::null && _registry.valid(client->entity_id)) {
        if (_registry.any_of<Components::Dead>(client->entity_id))
            return;
    }
    if (key == BINARY::InputKey::Z || key == BINARY::InputKey::Q ||
        key == BINARY::InputKey::S || key == BINARY::InputKey::D) {
        handleMoveInput(key, client_id);
    } else if (key == BINARY::InputKey::SPACE || key == BINARY::InputKey::A ||
        key == BINARY::InputKey::E || key == BINARY::InputKey::R) {
        handleShootInput(key, client_id);
    } else if (key == BINARY::InputKey::F_PRESS) {
        handleChargeStart(client_id);
    } else if (key == BINARY::InputKey::F_RELEASE) {
        handleChargeRelease(client_id);
    }
}

void MessageHandler::handleMoveInput(BINARY::InputKey key, int client_id)
{
    ClientInfo* client = _client_manager.getClient(client_id);

    if (!client || client->entity_id == entt::null || !_registry.valid(client->entity_id)) return;

    auto* pos = _registry.try_get<Components::Position>(client->entity_id);

    if (!pos) {
        if (_is_debug_mode) std::cerr << "[SERVER] Erreur: Pas de Position sur l'entité du client " << client_id << std::endl;
        return;
    }

    const float move_speed = ServerConfig::PLAYER_MOVE_SPEED;

    switch (key) {
        case BINARY::InputKey::Z:
            pos->y -= move_speed;
            break;
        case BINARY::InputKey::S:
            pos->y += move_speed;
            break;
        case BINARY::InputKey::Q:
            pos->x -= move_speed;
            break;
        case BINARY::InputKey::D:
            pos->x += move_speed;
            break;
        default:
            break;
    }
}

void MessageHandler::handleShootInput(BINARY::InputKey key, int client_id)
{
    ClientInfo* client = _client_manager.getClient(client_id);
    if (!client || client->entity_id == entt::null || !_registry.valid(client->entity_id))
        return;
    auto* pos = _registry.try_get<Components::Position>(client->entity_id);
    if (!pos) return;
    Components::M_Type type = getMissileTypeFromKey(key);
    if (type == Components::M_Type::BossMissile)
        return;
    float current_time = _server_core ? _server_core->getGameTime() : 0.0f;
    if (!canShoot(client->entity_id, type, current_time))
        return;
    float spawnX = pos->x + ServerConfig::Missile::SPAWN_OFFSET_X;
    float spawnY = pos->y + ServerConfig::Missile::SPAWN_OFFSET_Y;
    if (type == Components::M_Type::Heavy) { spawnY -= 5.0f; }
    createAndBroadcastMissile(client_id, spawnX, spawnY, type);
}

Components::M_Type MessageHandler::getMissileTypeFromKey(BINARY::InputKey key) const
{
    switch (key) {
        case BINARY::InputKey::SPACE:
            return Components::M_Type::Basic;
        case BINARY::InputKey::A:
            return Components::M_Type::Rocket;
        case BINARY::InputKey::E:
            return Components::M_Type::Heavy;
        case BINARY::InputKey::R:
            return Components::M_Type::Laser;
        default:
            return Components::M_Type::BossMissile; // erreur
    }
}

bool MessageHandler::canShoot(entt::entity player_entity, Components::M_Type type, float current_time)
{
    auto* cooldown = _registry.try_get<Components::ShootCooldown>(player_entity);

    if (!cooldown) {
        cooldown = &_registry.emplace<Components::ShootCooldown>(player_entity);
    }
    float time_since_last_shot = current_time - cooldown->last_shoot_times[type];
    if (time_since_last_shot < cooldown->cooldowns[type]) {
        return false;
    }

    cooldown->last_shoot_times[type] = current_time;
    return true;
}

void MessageHandler::createAndBroadcastMissile(int client_id, float spawnX, float spawnY, Components::M_Type type)
{
    auto missile = EntityFactory::createMissile(_registry, client_id, spawnX, spawnY, type);

    int32_t missile_id = _next_missile_id++;
    _entity_to_missile_id[missile] = missile_id;
    _registry.emplace<Components::NetworkId>(missile, missile_id);
    float speed = 0.0f;
    if (_registry.all_of<Components::Velocity>(missile)) {
        speed = _registry.get<Components::Velocity>(missile).vx;
    }
    auto spawnMsg = BINARY::BinaryProtocol::serializeMissileSpawn(missile_id, spawnX, spawnY, static_cast<uint8_t>(type), speed, 0);
    _broadcaster->broadcastToAll(spawnMsg);
}

void MessageHandler::handleReady(const uint8_t* data, size_t length, int client_id)
{
    bool ready = BINARY::BinaryProtocol::deserializeReady(data, length);
    ClientInfo* client = _client_manager.getClient(client_id);

    if (!client || client->entity_id == entt::null || !_registry.valid(client->entity_id)) return;

    auto* ready_comp = _registry.try_get<Components::IsReady>(client->entity_id);
    if (!ready_comp) {
        _registry.emplace<Components::IsReady>(client->entity_id, ready);
    } else {
        ready_comp->ready = ready;
    }
    if (_is_debug_mode) {
        std::cout << "[SERVER] Client " << client_id << " set ready to: " << (ready ? "true" : "false") << std::endl;
    }
    _broadcaster->broadcastReadyStates();
}

void MessageHandler::handleFriendlyFireToggle(const uint8_t* data, size_t length, int client_id)
{
    bool enabled = BINARY::BinaryProtocol::deserializeFriendlyFireToggle(data, length);

    if (_server_core) {
        _server_core->setFriendlyFire(enabled);
        _broadcaster->broadcastFriendlyFireToggle(enabled);
        if (_is_debug_mode) {
            std::cout << "[SERVER] Friendly fire set to: " << (enabled ? "enabled" : "disabled") << " by client " << client_id << std::endl;
        }
    }
}

void MessageHandler::handlePlayerHats(const uint8_t* data, size_t length, int client_id)
{
    std::vector<BINARY::PlayerHatData> hats = BINARY::BinaryProtocol::deserializePlayerHats(data, length);

    (void)client_id;
    for (const auto& hat : hats) {
        ClientInfo* client = _client_manager.getClient(hat.player_id);
        if (client && client->entity_id != entt::null && _registry.valid(client->entity_id)) {
            if (!_registry.all_of<Components::HatData>(client->entity_id)) {
                _registry.emplace<Components::HatData>(client->entity_id, hat.hat_id);
            } else {
                _registry.get<Components::HatData>(client->entity_id).hat_id = hat.hat_id;
            }
        }
    }
    _broadcaster->broadcastPlayerHats();
}

int32_t MessageHandler::getMissileId(entt::entity entity) const
{
    auto it = _entity_to_missile_id.find(entity);
    if (it != _entity_to_missile_id.end()) {
        return it->second;
    }
    return -1;
}

void MessageHandler::removeMissileIdMapping(entt::entity entity)
{
    _entity_to_missile_id.erase(entity);
}

int32_t MessageHandler::registerMissileEntity(entt::entity missile)
{
    int32_t missile_id = _next_missile_id++;
    _entity_to_missile_id[missile] = missile_id;
    if (!_registry.all_of<Components::NetworkId>(missile)) {
        _registry.emplace<Components::NetworkId>(missile, missile_id);
    } else {
        _registry.get<Components::NetworkId>(missile).id = missile_id;
    }

    float speed = 0.0f;
    if (_registry.all_of<Components::Velocity>(missile)) {
        speed = _registry.get<Components::Velocity>(missile).vx;
    }
    auto& pos = _registry.get<Components::Position>(missile);
    auto& mtype = _registry.get<Components::Missile_type>(missile);
    uint8_t charge_level = 0;
    if (mtype.type == Components::M_Type::ChargedMissile) {
        auto* damage = _registry.try_get<Components::Damage>(missile);
        if (damage) {
            if (damage->value >= 400) charge_level = 4;
            else if (damage->value >= 250) charge_level = 3;
            else if (damage->value >= 150) charge_level = 2;
            else charge_level = 1;
        }
    }
    auto spawnMsg = BINARY::BinaryProtocol::serializeMissileSpawn(missile_id, pos.x, pos.y, static_cast<uint8_t>(mtype.type), speed, charge_level);
    _broadcaster->broadcastToAll(spawnMsg);

    return missile_id;
}

void MessageHandler::handleChargeStart(int client_id)
{
    ClientInfo* client = _client_manager.getClient(client_id);
    if (!client || client->entity_id == entt::null || !_registry.valid(client->entity_id))
        return;
    float current_time = _server_core ? _server_core->getGameTime() : 0.0f;
    if (!canShoot(client->entity_id, Components::M_Type::ChargedMissile, current_time))
        return;
    auto* charge_state = _registry.try_get<Components::ChargeState>(client->entity_id);
    if (!charge_state) {
        charge_state = &_registry.emplace<Components::ChargeState>(client->entity_id);
    } else if (charge_state->is_charging) {
        return;
    }
    charge_state->is_charging = true;
    charge_state->charge_start_time = current_time;

    auto startMsg = BINARY::BinaryProtocol::serializeChargedMissileStart(client_id, 1);
    _broadcaster->broadcastToAll(startMsg);
}

void MessageHandler::handleChargeRelease(int client_id)
{
    ClientInfo* client = _client_manager.getClient(client_id);
    if (!client || client->entity_id == entt::null || !_registry.valid(client->entity_id))
        return;

    auto* charge_state = _registry.try_get<Components::ChargeState>(client->entity_id);
    if (!charge_state || !charge_state->is_charging)
        return;

    float current_time = _server_core ? _server_core->getGameTime() : 0.0f;
    float charge_duration = current_time - charge_state->charge_start_time;
    uint8_t charge_level = 1;
    if (charge_duration >= 3.0f) {
        charge_level = 4;
    } else if (charge_duration >= 2.0f) {
        charge_level = 3;
    } else if (charge_duration >= 1.0f) {
        charge_level = 2;
    }
    if (charge_duration > 4.0f)
        charge_level = 4;

    charge_state->is_charging = false;
    auto* pos = _registry.try_get<Components::Position>(client->entity_id);
    if (!pos) return;
    float spawnX = pos->x + ServerConfig::Missile::SPAWN_OFFSET_X;
    float spawnY = pos->y + ServerConfig::Missile::SPAWN_OFFSET_Y;
    auto missile = EntityFactory::createMissile(_registry, client_id, spawnX, spawnY, Components::M_Type::ChargedMissile);

    int damage = 0;
    switch (charge_level) {
        case 1: damage = 80; break;   // 0-1s
        case 2: damage = 150; break;  // 1-2s
        case 3: damage = 250; break;  // 2-3s
        case 4: damage = 400; break;  // 3-4s
    }
    if (_registry.all_of<Components::Damage>(missile)) {
        _registry.get<Components::Damage>(missile).value = damage;
    }
    registerMissileEntity(missile);
    auto launchMsg = BINARY::BinaryProtocol::serializeChargedMissileLaunch(client_id, charge_level);
    _broadcaster->broadcastToAll(launchMsg);
    auto* cooldown = _registry.try_get<Components::ShootCooldown>(client->entity_id);
    if (cooldown) {
        cooldown->last_shoot_times[Components::M_Type::ChargedMissile] = current_time;
    }
}

void MessageHandler::updateChargeStates(float current_time)
{
    auto view = _registry.view<Components::ChargeState, Components::NetworkId>();
    for (auto entity : view) {
        auto& charge_state = view.get<Components::ChargeState>(entity);
        if (!charge_state.is_charging)
            continue;
        float charge_duration = current_time - charge_state.charge_start_time;
        uint8_t new_level = 1;
        if (charge_duration >= 3.0f)
            new_level = 4;
        else if (charge_duration >= 2.0f)
            new_level = 3;
        else if (charge_duration >= 1.0f)
            new_level = 2;
        static std::unordered_map<entt::entity, uint8_t> last_levels;
        if (last_levels[entity] != new_level) {
            last_levels[entity] = new_level;
            auto& netId = view.get<Components::NetworkId>(entity);
            auto updateMsg = BINARY::BinaryProtocol::serializeChargedMissileUpdate(netId.id, new_level);
            _broadcaster->broadcastToAll(updateMsg);
        }
    }
}
