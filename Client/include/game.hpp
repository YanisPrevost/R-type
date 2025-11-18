/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** menus.hpp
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
#include "client.hpp"


class RTypeGame {
    private:
        RTypeClient& _client;
        sf::RenderWindow _window;
        enum GameState {
            MAIN_MENU,
            SETTINGS_MENU,
            CONNECTION_MENU,
            LOBBY
        };
        GameState _current_state;
        // Dimensions de la fenêtre (dynamiques)
        unsigned int _window_width;
        unsigned int _window_height;
        // Textures et backgrounds
        sf::Texture _main_bg_texture;
        sf::Sprite _main_bg_sprite;
        sf::Texture _settings_bg_texture;
        sf::Sprite _settings_bg_sprite;
        sf::Texture _lobby_bg_texture;
        sf::Sprite _lobby_bg_sprite;

        // Menu principal
        sf::Font _font;
        sf::Text _main_title_text;
        sf::RectangleShape _play_button;
        sf::Text _play_button_text;
        sf::RectangleShape _settings_button;
        sf::Text _settings_button_text;
        sf::RectangleShape _quit_button;
        sf::Text _quit_button_text;

        // Menu Settings
        sf::Text _settings_title_text;
        sf::RectangleShape _back_button;
        sf::Text _back_button_text;

        // Menu de connexion
        sf::Text _title_text;
        sf::Text _ip_label;
        sf::Text _ip_input_text;
        sf::RectangleShape _ip_input_box;
        sf::Text _port_label;
        sf::Text _port_input_text;
        sf::RectangleShape _port_input_box;
        sf::Text _connect_button_text;
        sf::Text _game_info_text;
        sf::RectangleShape _connect_button;

        std::string _ip_input;
        std::string _port_input;
        bool _ip_input_active;
        bool _port_input_active;

        // Lobby
        sf::Text _lobby_info_text;
        int _player_count;

    public:
        RTypeGame(RTypeClient& client);
        ~RTypeGame();
        void run();
        void handleEvents();
        void update();
        void render();
        void renderMainMenu();
        void renderSettingsMenu();
        void renderConnectionMenu();
        void renderLobby();
        void handleMainMenuEvents(const sf::Event& event);
        void handleSettingsMenuEvents(const sf::Event& event);
        void handleConnectionMenuEvents(const sf::Event& event);
        void handleLobbyEvents(const sf::Event& event);
};
