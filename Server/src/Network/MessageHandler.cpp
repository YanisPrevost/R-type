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
    initializeHandlers();
}

MessageHandler::~MessageHandler()
{
}

void MessageHandler::initializeHandlers()
{
    _message_handlers[BINARY::MessageType::HELLO] = [this]([[maybe_unused]] const uint8_t* data, [[maybe_unused]] size_t length, int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len) {
        handleConnect(client_id, client_addr, addr_len);
    };
    _message_handlers[BINARY::MessageType::DISCONNECT] = [this]([[maybe_unused]] const uint8_t* data, [[maybe_unused]] size_t length, int client_id, [[maybe_unused]] const struct sockaddr_in& client_addr, [[maybe_unused]] socklen_t addr_len) {
        handleDisconnect(client_id);
    };
    _message_handlers[BINARY::MessageType::SET_NAME] = [this](const uint8_t* data, size_t length, int client_id, [[maybe_unused]] const struct sockaddr_in& client_addr, [[maybe_unused]] socklen_t addr_len) {
        handleSetName(data, length, client_id);
    };
    _message_handlers[BINARY::MessageType::INPUT] = [this](const uint8_t* data, size_t length, int client_id, [[maybe_unused]] const struct sockaddr_in& client_addr, [[maybe_unused]] socklen_t addr_len) {
        handleInput(data, length, client_id);
    };
    _message_handlers[BINARY::MessageType::PING] = [this](const uint8_t* data, size_t length, int client_id, [[maybe_unused]] const struct sockaddr_in& client_addr, [[maybe_unused]] socklen_t addr_len) {
        handlePing(data, length, client_id);
    };
    _message_handlers[BINARY::MessageType::CHAT_MESSAGE] = [this](const uint8_t* data, size_t length, int client_id, [[maybe_unused]] const struct sockaddr_in& client_addr, [[maybe_unused]] socklen_t addr_len) {
        handleChatMessage(data, length, client_id);
    };
    _message_handlers[BINARY::MessageType::READY] = [this](const uint8_t* data, size_t length, int client_id, [[maybe_unused]] const struct sockaddr_in& client_addr, [[maybe_unused]] socklen_t addr_len) {
        handleReady(data, length, client_id);
    };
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
    broadcastPlayerCount();
    broadcastPlayerNames();
    broadcastShipPositions();
    broadcastReadyStates();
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
    if (_server_core)
        _server_core->resetGameStarted();
    broadcastPlayerCount();
    broadcastPlayerNames();
    broadcastReadyStates();

    std::string leave_message = player_name + " est parti.";
    auto chat_data = BINARY::BinaryProtocol::serializeChatMessage(leave_message);
    broadcastToAll(chat_data);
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
            broadcastPlayerNames();
            if (!client->has_joined) {
                client->has_joined = true;
                std::string join_message = name_comp->value + " a rejoint.";
                auto chat_data = BINARY::BinaryProtocol::serializeChatMessage(join_message);
                broadcastToAll(chat_data);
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
        broadcastToAll(chat_data);
    }
}

void MessageHandler::handleInput(const uint8_t* data, size_t length, int client_id)
{
    BINARY::InputKey key = BINARY::BinaryProtocol::deserializeInput(data, length);

    if (key == BINARY::InputKey::Z || key == BINARY::InputKey::Q ||
        key == BINARY::InputKey::S || key == BINARY::InputKey::D) {
        handleMoveInput(key, client_id);
    } else if (key == BINARY::InputKey::SPACE || key == BINARY::InputKey::A ||
        key == BINARY::InputKey::E) {
        handleShootInput(key, client_id);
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

    Components::M_Type type;
    float spawnX = pos->x + ServerConfig::Missile::SPAWN_OFFSET_X;
    float spawnY = pos->y + ServerConfig::Missile::SPAWN_OFFSET_Y;

    switch (key) {
        case BINARY::InputKey::SPACE:
            type = Components::M_Type::Basic;
            break;
        case BINARY::InputKey::A:
            type = Components::M_Type::Rocket;
            break;
        case BINARY::InputKey::E:
            type = Components::M_Type::Heavy;
            spawnY -= 5.0f;
            break;
        default:
            return;
    }

    auto missile = EntityFactory::createMissile(_registry, client_id, spawnX, spawnY, type);
    float speed = 0.0f;
    if (_registry.all_of<Components::Velocity>(missile)) {
        speed = _registry.get<Components::Velocity>(missile).vx;
    }
    auto spawnMsg = BINARY::BinaryProtocol::serializeMissileSpawn(static_cast<int32_t>(missile), spawnX, spawnY, static_cast<uint8_t>(type), speed);
    broadcastToAll(spawnMsg);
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
    broadcastReadyStates();
}
