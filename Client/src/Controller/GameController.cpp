/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** GameController.cpp
*/

#include "../include/Controller/GameController.hpp"
#include "../include/ECS/Components.hpp"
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
    _ship_texture.loadFromFile("assets/spaceship/Default/default.png");
}

void GameController::initMenus()
{
    _home_menu = std::make_unique<HomeMenu>(_window_width, _window_height);
    _settings_menu = std::make_unique<SettingsMenu>(_window_width, _window_height);
    _connect_menu = std::make_unique<ConnectMenu>(_window_width, _window_height);
    _lobby_menu = std::make_unique<LobbyMenu>(_window_width, _window_height);
}

void GameController::addOrUpdateShip(int client_id, float x, float y)
{
    auto entity = _ecs_manager.getEntityByClientId(client_id);

    if (entity != entt::null && _ecs_manager.getRegistry().valid(entity)) {
        // Mise à jour de la position de l'entité existante
        _ecs_manager.updatePlayerPosition(client_id, x, y);
    } else {
        // Création d'une nouvelle entité ship
        _ecs_manager.createPlayerShip(client_id, x, y, _ship_texture);
    }
}

void GameController::handleEvents()
{
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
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

        float dt = 1.0f / 60.0f; // 60 FPS
        _ecs_manager.update(dt);
    }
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
            _lobby_menu->render(_window, _ecs_manager.getRegistry());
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
