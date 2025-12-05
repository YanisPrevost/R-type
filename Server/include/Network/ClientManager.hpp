/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ClientManager.hpp
*/

#pragma once

#include <map>
#include <set>
#include <chrono>
#include <iostream>
#include "NetworkSocket.hpp"
#include "../../External/entt.hpp"
#include "../ECS/Systems.hpp"
#include "../../Common/Components.hpp"
#include "../ServerConfig.hpp"

struct ClientInfo {
    struct sockaddr_in address;
    socklen_t addr_len;
    int client_id;
    bool connected;
    std::chrono::steady_clock::time_point last_activity;
    bool has_joined = false;
    entt::entity entity_id = entt::null;
};

class ClientManager {
    private:
        std::map<int, ClientInfo> _clients;
        std::set<int> _available_ids;
        entt::registry& _registry;

        bool isSameAddress(const struct sockaddr_in& addr1, const struct sockaddr_in& addr2);
        int getNextAvailableId();
        void releaseId(int client_id);
        bool isPlayerReady(const ClientInfo& client) const;

    public:
        ClientManager(entt::registry& registry);
        ~ClientManager();
        int findOrCreateClient(const struct sockaddr_in& client_addr);
        void PlayerInECS(ClientInfo& client, int new_id);
        bool hasClient(int client_id) const;
        ClientInfo* getClient(int client_id);
        const std::map<int, ClientInfo>& getAllClients() const;
        void updateClientActivity(int client_id);
        void disconnectClient(int client_id);
        size_t getClientCount() const;
        bool areAllPlayersReady() const;
        void checkClientTimeouts();
};
