/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ClientManager.cpp
*/

#include "../../include/Network/ClientManager.hpp"
#include "../../include/ECS/EntityFactory.hpp"
#include <iostream>
#include <algorithm>

ClientManager::ClientManager(entt::registry& registry) : _registry(registry)
{
    for (int i = 1; i <= ServerConfig::MAX_CLIENTS; ++i) {
        _available_ids.insert(i);
    }
}

ClientManager::~ClientManager()
{
}

int ClientManager::getNextAvailableId()
{
    if (_available_ids.empty()) {
        return -1;
    }
    int id = *_available_ids.begin();
    _available_ids.erase(_available_ids.begin());
    return id;
}

void ClientManager::releaseId(int client_id)
{
    _available_ids.insert(client_id);
}

bool ClientManager::isSameAddress(const struct sockaddr_in& addr1, const struct sockaddr_in& addr2)
{
    return (addr1.sin_addr.s_addr == addr2.sin_addr.s_addr && addr1.sin_port == addr2.sin_port);
}

void ClientManager::PlayerInECS(ClientInfo& client, int new_id)
{
    if (client.entity_id != entt::null)
        return;

    client.entity_id = EntityFactory::createPlayer(_registry, new_id);
}

int ClientManager::findOrCreateClient(const struct sockaddr_in& client_addr)
{
    for (auto& pair : _clients) {
        if (isSameAddress(pair.second.address, client_addr)) {
            pair.second.last_activity = std::chrono::steady_clock::now();
            return pair.second.client_id;
        }
    }
    int new_id = getNextAvailableId();
    if (new_id == -1) {
        std::cout << "[SERVER] Serveur plein, impossible d'accepter un nouveau client" << std::endl;
        return -1;
    }
    ClientInfo new_client;
    new_client.address = client_addr;
    new_client.addr_len = sizeof(client_addr);
    new_client.client_id = new_id;
    new_client.connected = true;
    new_client.last_activity = std::chrono::steady_clock::now();
    PlayerInECS(new_client, new_id);
    _clients[new_client.client_id] = new_client;
    return new_client.client_id;
}

bool ClientManager::hasClient(int client_id) const
{
    return _clients.find(client_id) != _clients.end();
}

ClientInfo* ClientManager::getClient(int client_id)
{
    auto it = _clients.find(client_id);
    if (it != _clients.end()) {
        return &it->second;
    }
    return nullptr;
}

const std::map<int, ClientInfo>& ClientManager::getAllClients() const
{
    return _clients;
}

void ClientManager::updateClientActivity(int client_id)
{
    auto it = _clients.find(client_id);
    if (it != _clients.end()) {
        it->second.last_activity = std::chrono::steady_clock::now();
    }
}

void ClientManager::disconnectClient(int client_id)
{
    auto it = _clients.find(client_id);
    if (it != _clients.end()) {
        std::cout << "[SERVER] Client " << client_id << " déconnecté" << std::endl;
        if (_registry.valid(it->second.entity_id)) {
            _registry.destroy(it->second.entity_id);
        }

        releaseId(client_id);
        _clients.erase(it);
    }
}

size_t ClientManager::getClientCount() const
{
    size_t count = 0;
    for (const auto& pair : _clients) {
        if (pair.second.connected) {
            count++;
        }
    }
    return count;
}

bool ClientManager::isPlayerReady(const ClientInfo& client) const
{
    if (!client.connected)
        return true;
    if (client.entity_id == entt::null)
        return false;
    if (!_registry.all_of<Components::IsReady>(client.entity_id))
        return false;
    return _registry.get<Components::IsReady>(client.entity_id).ready;
}

bool ClientManager::areAllPlayersReady() const
{
    if (_clients.empty()) return false;

    return std::all_of(_clients.begin(), _clients.end(),
        [this](const auto& pair) {
            return isPlayerReady(pair.second);
        });
}

void ClientManager::checkClientTimeouts()
{
    auto now = std::chrono::steady_clock::now();
    std::vector<int> clients_to_disconnect;

    for (const auto& pair : _clients) {
        const ClientInfo& client = pair.second;
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - client.last_activity);

        if (elapsed > ServerConfig::CLIENT_TIMEOUT) {
            clients_to_disconnect.push_back(client.client_id);
        }
    }
    for (int client_id : clients_to_disconnect) {
        std::cout << "[SERVER] Client " << client_id << " timeouté (inactif pendant " << ServerConfig::CLIENT_TIMEOUT_SECONDS << " secondes)" << std::endl;
        disconnectClient(client_id);
    }
}
