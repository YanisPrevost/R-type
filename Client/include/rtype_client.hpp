/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** rtype_client.hpp
*/

#pragma once

#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <iostream>
#include <thread>
#include <atomic>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

#define BUFFER_SIZE 1024

class RTypeClient {
    private:
        int _sock;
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
    public:
        RTypeClient(bool debug_mode = false);
        ~RTypeClient();
        void connectToServer(const std::string& ip, int port);
        void networkLoop();
        void processMessage(const std::string& message);
        void sendMessage(const std::string& message);
        void stop();
        bool isConnected() const { return _connected; }
        int getClientId() const { return _client_id; }
};

class RTypeGame {
    private:
        RTypeClient& _client;
        sf::RenderWindow _window;
        enum GameState {
            CONNECTION_MENU,
            GAME_ROOM
        };
        GameState _current_state;
        // Menu de connexion
        sf::Font _font;
        sf::Text _title_text;
        sf::Text _ip_label;
        sf::Text _ip_input_text;
        sf::RectangleShape _ip_input_box;
        sf::Text _port_label;
        sf::Text _port_input_text;
        sf::RectangleShape _port_input_box;
        sf::Text _connect_button_text;
        sf::RectangleShape _connect_button;

        std::string _ip_input;
        std::string _port_input;
        bool _ip_input_active;
        bool _port_input_active;

        sf::Text _game_info_text;

    public:
        RTypeGame(RTypeClient& client);
        ~RTypeGame();
        void run();
        void handleEvents();
        void update();
        void render();
        void renderConnectionMenu();
        void renderGameRoom();
        void handleConnectionMenuEvents(const sf::Event& event);
        void handleGameRoomEvents(const sf::Event& event);
};
