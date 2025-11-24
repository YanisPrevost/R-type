/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** GameController.cpp
*/

#include "../include/GameController.hpp"
#include <iostream>

GameController::GameController(ManageClient& client) : _client(client), _current_state(MAIN_MENU)
{
    initWindow();
    initMenus();

    // Load and play menu music
    if (!_menu_music.openFromFile("assets/sound/lobby.ogg") || !_menu_select_sound.openFromFile("assets/sound/menu_select.ogg") ||
        !_menu_hover_sound.openFromFile("assets/sound/menu_hover.ogg")) {
        std::cerr << "Erreur: Impossible de charger lobby.ogg" << std::endl;
    } else {
        _menu_music.setLoop(true);
        _menu_music.setVolume(10.f);
        _menu_music.play();
        _menu_select_sound.setVolume(10.f);
        _menu_hover_sound.setVolume(10.f);
    }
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

void GameController::initMenus()
{
    _home_menu = std::make_unique<HomeMenu>(_window_width, _window_height);
    _settings_menu = std::make_unique<SettingsMenu>(_window_width, _window_height);
    _connect_menu = std::make_unique<ConnectMenu>(_window_width, _window_height);
    _lobby_menu = std::make_unique<LobbyMenu>(_window_width, _window_height);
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
        _lobby_menu->setPlayerCount(1);  // TODO: Get real player count from server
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
            _lobby_menu->render(_window);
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
