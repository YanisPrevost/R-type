/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ManageClient.hpp
*/

#pragma once

#include <string>
#include <cstring>
#include <iostream>
#include <thread>
#include <atomic>
#include <memory>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
    typedef SOCKET socket_t;
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    typedef int socket_t;
#endif

#include "ManageData.hpp"

#define BUFFER_SIZE 1024

class ManageClient {
    private:
        socket_t _sock;
        std::string _server_ip;
        int _server_port;
        struct sockaddr_in _server_addr;
        socklen_t _server_addr_len;
        std::atomic<bool> _running;
        std::atomic<bool> _connected;
        std::thread _network_thread;
        int _client_id;
        std::string _network_buffer;
        bool _is_debug_mode;
        std::unique_ptr<ManageData> _data_manager;

        void networkLoop();
        void receiveData();

    public:
        ManageClient(bool debug_mode = false);
        ~ManageClient();
        void connectToServer(const std::string& ip, int port);
        void sendMessage(const std::string& message);
        void stop();
        bool isConnected() const { return _connected; }
        int getClientId() const { return _client_id; }
        // Callbacks for updating game state
        void setPlayerCountCallback(std::function<void(int)> callback);
        void setShipPositionCallback(std::function<void(float, float)> callback);
        void setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback);
        void setPlayerNamesCallback(std::function<void(const std::map<int, std::string>&)> callback);
};
