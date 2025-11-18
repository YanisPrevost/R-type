/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** rtype_game.cpp
*/

#include "../include/game.hpp"

RTypeGame::RTypeGame(RTypeClient& client) : _client(client), _current_state(MAIN_MENU), _ip_input_active(false), _port_input_active(false), _player_count(0)
{
    // Obtenir la résolution de l'écran
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    _window_width = static_cast<unsigned int>(desktop.width * 0.6f);
    _window_height = static_cast<unsigned int>(desktop.height * 0.6f);
    float aspect_ratio = static_cast<float>(_window_width) / static_cast<float>(_window_height);
    if (aspect_ratio < 1.333f) {
        _window_width = static_cast<unsigned int>(_window_height * 1.333f);
    }
    _window.create(sf::VideoMode(_window_width, _window_height), "R-Type");
    _window.setFramerateLimit(60);
    _font.loadFromFile("assets/font/arial.ttf");

    // Chargement des backgrounds
    _main_bg_texture.loadFromFile("assets/background/bg-back.png");
    _main_bg_sprite.setTexture(_main_bg_texture);
    sf::Vector2u main_bg_size = _main_bg_texture.getSize();
    _main_bg_sprite.setScale(
        static_cast<float>(_window_width) / main_bg_size.x,
        static_cast<float>(_window_height) / main_bg_size.y
    );
    _settings_bg_texture.loadFromFile("assets/background/setting_bg.png");
    _settings_bg_sprite.setTexture(_settings_bg_texture);
    sf::Vector2u settings_bg_size = _settings_bg_texture.getSize();
    _settings_bg_sprite.setScale(
        static_cast<float>(_window_width) / settings_bg_size.x,
        static_cast<float>(_window_height) / settings_bg_size.y
    );
    _lobby_bg_texture.loadFromFile("assets/background/lobby_bg.png");
    _lobby_bg_sprite.setTexture(_lobby_bg_texture);
    sf::Vector2u lobby_bg_size = _lobby_bg_texture.getSize();
    _lobby_bg_sprite.setScale(
        static_cast<float>(_window_width) / lobby_bg_size.x,
        static_cast<float>(_window_height) / lobby_bg_size.y
    );
    // Menu principal - positions et tailles relatives à la fenêtre
    _main_title_text.setFont(_font);
    _main_title_text.setString("R-TYPE");
    _main_title_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.12f));
    _main_title_text.setFillColor(sf::Color::White);
    _main_title_text.setPosition(_window_width * 0.35f, _window_height * 0.1f);

    // Bouton Play
    _play_button.setSize(sf::Vector2f(_window_width * 0.375f, _window_height * 0.1f));
    _play_button.setPosition(_window_width * 0.3125f, _window_height * 0.35f);
    _play_button.setFillColor(sf::Color(0, 120, 200));
    _play_button_text.setFont(_font);
    _play_button_text.setString("Play");
    _play_button_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.053f)); // ~5.3% de la hauteur
    _play_button_text.setFillColor(sf::Color::White);
    _play_button_text.setPosition(_window_width * 0.45f, _window_height * 0.365f);

    // Bouton Settings
    _settings_button.setSize(sf::Vector2f(_window_width * 0.375f, _window_height * 0.1f));
    _settings_button.setPosition(_window_width * 0.3125f, _window_height * 0.475f);
    _settings_button.setFillColor(sf::Color(0, 120, 200));
    _settings_button_text.setFont(_font);
    _settings_button_text.setString("Settings");
    _settings_button_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.053f));
    _settings_button_text.setFillColor(sf::Color::White);
    _settings_button_text.setPosition(_window_width * 0.4125f, _window_height * 0.49f);

    // Bouton Quit
    _quit_button.setSize(sf::Vector2f(_window_width * 0.375f, _window_height * 0.1f));
    _quit_button.setPosition(_window_width * 0.3125f, _window_height * 0.6f);
    _quit_button.setFillColor(sf::Color(200, 0, 0));
    _quit_button_text.setFont(_font);
    _quit_button_text.setString("Quit");
    _quit_button_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.053f));
    _quit_button_text.setFillColor(sf::Color::White);
    _quit_button_text.setPosition(_window_width * 0.45f, _window_height * 0.615f);

    // Menu Settings
    _settings_title_text.setFont(_font);
    _settings_title_text.setString("SETTINGS");
    _settings_title_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.08f));
    _settings_title_text.setFillColor(sf::Color::White);
    _settings_title_text.setPosition(_window_width * 0.35f, _window_height * 0.1f);

    _back_button.setSize(sf::Vector2f(_window_width * 0.25f, _window_height * 0.083f));
    _back_button.setPosition(_window_width * 0.375f, _window_height * 0.75f);
    _back_button.setFillColor(sf::Color(100, 100, 100));
    _back_button_text.setFont(_font);
    _back_button_text.setString("Back");
    _back_button_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.047f));
    _back_button_text.setFillColor(sf::Color::White);
    _back_button_text.setPosition(_window_width * 0.447f, _window_height * 0.76f);

    // Menu de connexion
    _title_text.setFont(_font);
    _title_text.setString("CONNECT TO SERVER");
    _title_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.06f));
    _title_text.setFillColor(sf::Color::White);
    _title_text.setPosition(_window_width * 0.25f, _window_height * 0.1f);

    // IP Label et Input
    _ip_label.setFont(_font);
    _ip_label.setString("IP du serveur:");
    _ip_label.setCharacterSize(static_cast<unsigned int>(_window_height * 0.033f));
    _ip_label.setFillColor(sf::Color::White);
    _ip_label.setPosition(_window_width * 0.25f, _window_height * 0.25f);

    _ip_input_box.setSize(sf::Vector2f(_window_width * 0.375f, _window_height * 0.067f));
    _ip_input_box.setPosition(_window_width * 0.25f, _window_height * 0.29f);
    _ip_input_box.setFillColor(sf::Color(50, 50, 50));
    _ip_input_box.setOutlineColor(sf::Color::White);
    _ip_input_box.setOutlineThickness(2);

    _ip_input_text.setFont(_font);
    _ip_input_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.033f));
    _ip_input_text.setFillColor(sf::Color::White);
    _ip_input_text.setPosition(_window_width * 0.2625f, _window_height * 0.3f);

    // Port Label et Input
    _port_label.setFont(_font);
    _port_label.setString("Port:");
    _port_label.setCharacterSize(static_cast<unsigned int>(_window_height * 0.033f));
    _port_label.setFillColor(sf::Color::White);
    _port_label.setPosition(_window_width * 0.25f, _window_height * 0.39f);

    _port_input_box.setSize(sf::Vector2f(_window_width * 0.1875f, _window_height * 0.067f));
    _port_input_box.setPosition(_window_width * 0.25f, _window_height * 0.43f);
    _port_input_box.setFillColor(sf::Color(50, 50, 50));
    _port_input_box.setOutlineColor(sf::Color::White);
    _port_input_box.setOutlineThickness(2);

    _port_input_text.setFont(_font);
    _port_input_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.033f));
    _port_input_text.setFillColor(sf::Color::White);
    _port_input_text.setPosition(_window_width * 0.2625f, _window_height * 0.44f);

    // Bouton de connexion
    _connect_button.setSize(sf::Vector2f(_window_width * 0.25f, _window_height * 0.083f));
    _connect_button.setPosition(_window_width * 0.375f, _window_height * 0.6f);
    _connect_button.setFillColor(sf::Color(0, 100, 200));
    _connect_button_text.setFont(_font);
    _connect_button_text.setString("Connecter");
    _connect_button_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.04f));
    _connect_button_text.setFillColor(sf::Color::White);
    _connect_button_text.setPosition(_window_width * 0.415f, _window_height * 0.615f);

    _game_info_text.setFont(_font);
    _game_info_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.033f));
    _game_info_text.setFillColor(sf::Color::White);
    _game_info_text.setPosition(_window_width * 0.0625f, _window_height * 0.083f);

    _ip_input = "127.0.0.1";
    _port_input = "4242";
    _ip_input_text.setString(_ip_input);
    _port_input_text.setString(_port_input);

    // Lobby
    _lobby_info_text.setFont(_font);
    _lobby_info_text.setCharacterSize(static_cast<unsigned int>(_window_height * 0.053f));
    _lobby_info_text.setFillColor(sf::Color::White);
    _lobby_info_text.setPosition(_window_width * 0.3125f, _window_height * 0.417f);
}

RTypeGame::~RTypeGame()
{
    _window.close();
}

void RTypeGame::handleMainMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(_window);
        
        if (_play_button.getGlobalBounds().contains(mouse_pos.x, mouse_pos.y)) {
            _current_state = CONNECTION_MENU;
        } else if (_settings_button.getGlobalBounds().contains(mouse_pos.x, mouse_pos.y)) {
            _current_state = SETTINGS_MENU;
        } else if (_quit_button.getGlobalBounds().contains(mouse_pos.x, mouse_pos.y)) {
            _window.close();
        }
    }
}

void RTypeGame::handleSettingsMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(_window);
        
        if (_back_button.getGlobalBounds().contains(mouse_pos.x, mouse_pos.y)) {
            _current_state = MAIN_MENU;
        }
    }
}

void RTypeGame::handleConnectionMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(_window);
        if (_ip_input_box.getGlobalBounds().contains(mouse_pos.x, mouse_pos.y)) {
            _ip_input_active = true;
            _port_input_active = false;
            _ip_input_box.setOutlineColor(sf::Color::Green);
            _port_input_box.setOutlineColor(sf::Color::White);
        } else if (_port_input_box.getGlobalBounds().contains(mouse_pos.x, mouse_pos.y)) {
            _port_input_active = true;
            _ip_input_active = false;
            _port_input_box.setOutlineColor(sf::Color::Green);
            _ip_input_box.setOutlineColor(sf::Color::White);
        } else {
            _ip_input_active = false;
            _port_input_active = false;
            _ip_input_box.setOutlineColor(sf::Color::White);
            _port_input_box.setOutlineColor(sf::Color::White);
        }
        if (_connect_button.getGlobalBounds().contains(mouse_pos.x, mouse_pos.y)) {
            try {
                int port = std::stoi(_port_input);
                std::cout << "Tentative de connexion à: " << _ip_input << ":" << port << std::endl;
                _client.connectToServer(_ip_input, port);
                sf::sleep(sf::milliseconds(500));
                if (_client.isConnected()) {
                    _current_state = LOBBY;
                    std::cout << "Connexion réussie !" << std::endl;
                }
            } catch (const std::exception& e) {
                std::cerr << "Erreur de connexion: " << e.what() << std::endl;
            }
        }
    }

    if (event.type == sf::Event::TextEntered) {
        if (_ip_input_active) {
            if (event.text.unicode == 8) { // Backspace
                if (!_ip_input.empty()) {
                    _ip_input.pop_back();
                }
            } else if (event.text.unicode == 13) { // Enter
                try {
                    int port = std::stoi(_port_input);
                    _client.connectToServer(_ip_input, port);
                    sf::sleep(sf::milliseconds(500));
                    if (_client.isConnected()) {
                        _current_state = LOBBY;
                    }
                } catch (const std::exception& e) {
                    std::cerr << "Erreur de connexion: " << e.what() << std::endl;
                }
            } else if (event.text.unicode < 128 && event.text.unicode >= 32) {
                _ip_input += static_cast<char>(event.text.unicode);
            }
            _ip_input_text.setString(_ip_input);
        } else if (_port_input_active) {
            if (event.text.unicode == 8) { // Backspace
                if (!_port_input.empty()) {
                    _port_input.pop_back();
                }
            } else if (event.text.unicode == 13) { // Enter
                try {
                    int port = std::stoi(_port_input);
                    _client.connectToServer(_ip_input, port);
                    sf::sleep(sf::milliseconds(500));
                    if (_client.isConnected()) {
                        _current_state = LOBBY;
                    }
                } catch (const std::exception& e) {
                    std::cerr << "Erreur de connexion: " << e.what() << std::endl;
                }
            } else if (event.text.unicode >= '0' && event.text.unicode <= '9') {
                _port_input += static_cast<char>(event.text.unicode);
            }
            _port_input_text.setString(_port_input);
        }
    }
}

void RTypeGame::handleLobbyEvents(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            _client.stop();
            _current_state = MAIN_MENU;
        }
    }
}

void RTypeGame::handleEvents()
{
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
        }
        if (_current_state == MAIN_MENU) {
            handleMainMenuEvents(event);
        } else if (_current_state == SETTINGS_MENU) {
            handleSettingsMenuEvents(event);
        } else if (_current_state == CONNECTION_MENU) {
            handleConnectionMenuEvents(event);
        } else if (_current_state == LOBBY) {
            handleLobbyEvents(event);
        }
    }
}

void RTypeGame::update()
{
    if (_current_state == LOBBY) {
        // Simuler le nombre de joueurs connectés (à remplacer par des données réelles du serveur)
        _player_count = 1; // Le client lui-même
        std::string info = "Players connected: " + std::to_string(_player_count);
        _lobby_info_text.setString(info);
    }
}

void RTypeGame::renderMainMenu()
{
    _window.clear();
    _window.draw(_main_bg_sprite);
    _window.draw(_main_title_text);
    _window.draw(_play_button);
    _window.draw(_play_button_text);
    _window.draw(_settings_button);
    _window.draw(_settings_button_text);
    _window.draw(_quit_button);
    _window.draw(_quit_button_text);
    _window.display();
}

void RTypeGame::renderSettingsMenu()
{
    _window.clear();
    _window.draw(_settings_bg_sprite);
    _window.draw(_settings_title_text);
    _window.draw(_back_button);
    _window.draw(_back_button_text);
    _window.display();
}

void RTypeGame::renderConnectionMenu()
{
    _window.clear(sf::Color(20, 20, 20));
    _window.draw(_title_text);
    _window.draw(_ip_label);
    _window.draw(_ip_input_box);
    _window.draw(_ip_input_text);
    _window.draw(_port_label);
    _window.draw(_port_input_box);
    _window.draw(_port_input_text);
    _window.draw(_connect_button);
    _window.draw(_connect_button_text);
    _window.display();
}

void RTypeGame::renderLobby()
{
    _window.clear();
    _window.draw(_lobby_bg_sprite);
    _window.draw(_lobby_info_text);
    _window.display();
}

void RTypeGame::render()
{
    if (_current_state == MAIN_MENU) {
        renderMainMenu();
    } else if (_current_state == SETTINGS_MENU) {
        renderSettingsMenu();
    } else if (_current_state == CONNECTION_MENU) {
        renderConnectionMenu();
    } else if (_current_state == LOBBY) {
        renderLobby();
    }
}

void RTypeGame::run()
{
    while (_window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}
