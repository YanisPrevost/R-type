/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** Mouvement.cpp
*/

#include "../../include/Network/MessageHandler.hpp"
#include "../../Common/BinaryProtocol.hpp"

void MessageHandler::handleInput(const uint8_t* data, size_t length, int client_id, entt::registry& registry)
{
    BINARY::InputKey key = BINARY::BinaryProtocol::deserializeInput(data, length);
    ClientInfo* client = _client_manager.getClient(client_id);

    if (!client || client->entity_id == entt::null || !registry.valid(client->entity_id)) return;

    auto* pos = registry.try_get<Components::Position>(client->entity_id);

    if (!pos) {
        if (_is_debug_mode) std::cerr << "[SERVER] Erreur: Pas de Position sur l'entité du client " << client_id << std::endl;
        return;
    }

    const float move_speed = 10.0f;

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