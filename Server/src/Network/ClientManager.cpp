/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ClientManager.cpp
*/

#include "../../include/Network/ClientManager.hpp"
#include <iostream>

ClientManager::ClientManager() : _next_client_id(1)
{
}

ClientManager::~ClientManager()
{
}

bool ClientManager::isSameAddress(const struct sockaddr_in& addr1, const struct sockaddr_in& addr2)
{
    return (addr1.sin_addr.s_addr == addr2.sin_addr.s_addr && addr1.sin_port == addr2.sin_port);
}

int ClientManager::findOrCreateClient(const struct sockaddr_in& client_addr)
{
    for (auto& pair : _clients) {
        if (isSameAddress(pair.second.address, client_addr)) {
            pair.second.last_activity = std::chrono::steady_clock::now();
            return pair.second.client_id;
        }
    }
    ClientInfo new_client;
    new_client.address = client_addr;
    new_client.addr_len = sizeof(client_addr);
    new_client.client_id = _next_client_id++;
    new_client.connected = true;
    new_client.last_activity = std::chrono::steady_clock::now();
    _clients[new_client.client_id] = new_client;
    std::cout << "[SERVER] Nouveau client connecté - ID: " << new_client.client_id << std::endl;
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
