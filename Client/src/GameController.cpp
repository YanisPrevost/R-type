/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** GameController.cpp
*/

#include "../include/GameController.hpp"
#include <iostream>

GameController::GameController(ManageClient& client) : _client(client), _current_state(MAIN_MENU), _player_count(0)
{
    initWindow();
    loadSharedResources();
    initMenus();

    // Load and play menu music
    if (!_menu_music.openFromFile("assets/sound/lobby.ogg")) {
        std::cerr << "Erreur: Impossible de charger lobby.ogg" << std::endl;
    } else {
        _menu_music.setLoop(true);
        _menu_music.setVolume(10.f);
        _menu_music.play();
    }

    _client.setPlayerCountCallback([this](int count) {
        _player_count = count;
    });
    
    _client.setShipPositionCallback([this](float x, float y) {
        addOrUpdateShip(_client.getClientId(), x, y);
    });
    
    _client.setShipsUpdateCallback([this](const std::map<int, ShipData>& ships) {
        // Synchronisation complète: supprime les ships qui ne sont plus dans la liste
        std::map<int, Ship> new_ships;
        
        for (const auto& pair : ships) {
            int client_id = pair.second.client_id;
            float x = pair.second.x;
            float y = pair.second.y;
            
            auto it = _active_ships.find(client_id);
            if (it != _active_ships.end()) {
                // Réutilise le ship existant
                it->second.setPosition(x, y);
                new_ships[client_id] = it->second;
            } else {
                // Crée un nouveau ship
                Ship ship(client_id, x, y);
                ship.setupSprite(_ship_texture, sf::IntRect(0, 0, 33, 18), 2.0f);
                new_ships[client_id] = ship;
            }
        }
        
        _active_ships = new_ships;
    });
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
    if (!_ship_texture.loadFromFile("assets/spaceship/Default/default.png")) {
        std::cerr << "Erreur: Impossible de charger la texture des vaisseaux" << std::endl;
    }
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
    auto it = _active_ships.find(client_id);
    
    if (it != _active_ships.end()) {
        // Mise à jour de la position du ship existant
        it->second.setPosition(x, y);
    } else {
        // Création d'un nouveau ship
        Ship ship(client_id, x, y);
        ship.setupSprite(_ship_texture, sf::IntRect(0, 0, 33, 18), 2.0f);
        _active_ships[client_id] = ship;
    }
}

void GameController::handleMainMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(_window);
        int action = _home_menu->handleClick(mouse_pos.x, mouse_pos.y);
        if (action == 1) {
            _current_state = CONNECTION_MENU;
        } else if (action == 2) {
            _current_state = SETTINGS_MENU;
        } else if (action == 3) {
            _window.close();
        } else if (action == 4) {
            _menu_music.setVolume(std::min(_menu_music.getVolume() + 2.f, 100.f));
        } else if (action == 5) {
            _menu_music.setVolume(std::max(_menu_music.getVolume() - 2.f, 0.f));
        }
    }
    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(_window);
        _home_menu->handleHover(mouse_pos.x, mouse_pos.y);
    }
}

void GameController::handleSettingsMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(_window);
        if (_settings_menu->handleClick(mouse_pos.x, mouse_pos.y)) {
            _current_state = MAIN_MENU;
        }
    }
}

void GameController::handleConnectionMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(_window);

        _connect_menu->handleClick(mouse_pos.x, mouse_pos.y);
        if (_connect_menu->isConnectButtonClicked(mouse_pos.x, mouse_pos.y)) {
            try {
                int port = std::stoi(_connect_menu->getPortInput());
                std::cout << "Tentative de connexion à: " << _connect_menu->getIpInput() << ":" << port << std::endl;
                _client.connectToServer(_connect_menu->getIpInput(), port);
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
        _connect_menu->handleTextInput(event.text.unicode);
    }
}

void GameController::handleLobbyEvents(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            _client.stop();
            _current_state = MAIN_MENU;
        }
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
        
        // Mise à jour de l'animation des ships
        for (auto& pair : _active_ships) {
            pair.second.update();
        }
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
            _lobby_menu->render(_window, _active_ships);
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
