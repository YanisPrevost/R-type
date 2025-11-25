/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** GameController.cpp
*/

#include "../include/Controller/GameController.hpp"
#include "../include/ECS/Components.hpp"
#include "../include/Network/BinaryProtocol.hpp"
#include <iostream>
#include <set>

GameController::GameController(ManageClient& client) : _client(client), _current_state(MAIN_MENU), _player_count(0)
{
    initWindow();
    loadSharedResources();
    initMenus();
    initMusic();
    setupNetworkCallbacks();
}

GameController::~GameController()
{
    _client.stop();
    _window.close();
}

void GameController::initWindow()
{
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

    _window_width = static_cast<unsigned int>(desktop.width * 0.8f);
    _window_height = static_cast<unsigned int>(desktop.height * 0.8f);
    float aspect_ratio = static_cast<float>(_window_width) / static_cast<float>(_window_height);
    if (aspect_ratio < 1.333f) {
        _window_width = static_cast<unsigned int>(_window_height * 1.333f);
    }
    _window.create(sf::VideoMode(_window_width, _window_height), "R-Type");
    _window.setFramerateLimit(60);
}

void GameController::loadSharedResources()
{
    if (!_ship_texture.loadFromFile("assets/spaceship/Default/default.png")) {
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/Default/default.png" << std::endl;
    }
    if (!_shop_texture.loadFromFile("assets/spaceship/shop/ship_skin.png")) {
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/shop/ship_skin.png" << std::endl;
    }
    if (!_font.loadFromFile("assets/font/arial.ttf")) {
        std::cerr << "[ERROR] Impossible de charger assets/font/arial.ttf" << std::endl;
    } else {
        _debug_text.setFont(_font);
        _debug_text.setCharacterSize(16);
        _debug_text.setFillColor(sf::Color::White);
        _debug_text.setPosition(10.0f, 10.0f);
    }
}

void GameController::initMenus()
{
    _home_menu = std::make_unique<HomeMenu>(_window_width, _window_height);
#ifdef AUDIO_ENABLED
    _settings_menu = std::make_unique<SettingsMenu>(_window_width, _window_height, &_menu_music);
#else
    _settings_menu = std::make_unique<SettingsMenu>(_window_width, _window_height, nullptr);
#endif
    _connect_menu = std::make_unique<ConnectMenu>(_window_width, _window_height);
    _lobby_menu = std::make_unique<LobbyMenu>(_window_width, _window_height);
}

void GameController::handleEvents()
{
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            if (_client.isConnected()) {
                auto disconnect_msg = BINARY::BinaryProtocol::serializeDisconnect();
                _client.sendBinaryMessage(disconnect_msg);
            }
            _window.close();
        }
        if (event.type == sf::Event::Resized) {
            _window_width = event.size.width;
            _window_height = event.size.height;
            _window.setView(sf::View(sf::FloatRect(0, 0, _window_width, _window_height)));
            _home_menu->updatePositions(_window_width, _window_height);
            _settings_menu->updatePositions(_window_width, _window_height);
            _connect_menu->updatePositions(_window_width, _window_height);
            _lobby_menu->updatePositions(_window_width, _window_height);
        }
        switch (_current_state) {
            case MAIN_MENU:
                handleMainMenuEvents(event);
                break;
            case SETTINGS_MENU:
                handleSettingsMenuEvents(event);
                break;
            case CONNECTION_MENU:
                handleConnectionMenuEvents(event);
                break;
            case LOBBY:
                handleLobbyEvents(event);
                break;
        }
    }
}

void GameController::update()
{
    if (_current_state == LOBBY) {
        _lobby_menu->setPlayerCount(_player_count);

        handlePlayerInput();

        float dt = 1.0f / 60.0f; // 60 FPS
        _ecs_manager.update(dt, static_cast<float>(_window_width), static_cast<float>(_window_height));
    }

    // FPS Calculation
    _frame_count++;
    if (_fps_clock.getElapsedTime().asSeconds() >= 1.0f) {
        _fps = static_cast<float>(_frame_count) / _fps_clock.getElapsedTime().asSeconds();
        _frame_count = 0;
        _fps_clock.restart();
    }
}

void GameController::handlePlayerInput()
{
    if (_current_state == LOBBY && _lobby_menu->isShopOpen()) { return; }

    if (_input_clock.getElapsedTime().asMilliseconds() < 30) { return; }

    bool input_sent = false;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::Z);
        _client.sendBinaryMessage(input_msg);
        input_sent = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::S);
        _client.sendBinaryMessage(input_msg);
        input_sent = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::Q);
        _client.sendBinaryMessage(input_msg);
        input_sent = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::D);
        _client.sendBinaryMessage(input_msg);
        input_sent = true;
    }
    if (input_sent) { _input_clock.restart(); }
}

void GameController::render()
{
    _window.clear(sf::Color(20, 20, 20));

    switch (_current_state) {
        case MAIN_MENU:
            _home_menu->render(_window);
            break;
        case SETTINGS_MENU:
            _settings_menu->render(_window);
            break;
        case CONNECTION_MENU:
            _connect_menu->render(_window);
            break;
        case LOBBY:
            _lobby_menu->render(_window, _ecs_manager.getRegistry(), _player_names);
            _ecs_manager.render(_window);

            // Draw Debug Info (FPS & Packet Loss)
            {
                float packet_loss = _client.getPacketLoss();
                std::string debug_str = "FPS: " + std::to_string(static_cast<int>(_fps)) + 
                                      "\nPacket Loss: " + std::to_string(static_cast<int>(packet_loss)) + "%";
                _debug_text.setString(debug_str);
                _window.draw(_debug_text);
            }
            break;
    }
    _window.display();
}

void GameController::run()
{
    while (_window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}
