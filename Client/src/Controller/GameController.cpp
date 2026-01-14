/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** GameController.cpp
*/

#include "../include/Controller/GameController.hpp"
#include "../include/ECS/Components.hpp"
#include "../Common/BinaryProtocol.hpp"
#include <iostream>
#include <set>

GameController::GameController(ManageClient& client) : _client(client), _current_state(MAIN_MENU), _music_manager(), _sound_manager(), _config_parser(), _player_count(0), _is_ready(false), _is_charging_missile(false)
{
    initWindow();
    loadSharedResources();
    initMenus();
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
    _icon.loadFromFile("assets/icon.png");
    _window.setIcon(ICON_SIZE,ICON_SIZE,_icon.getPixelsPtr());
    _window.setFramerateLimit(60);
    _window.setView(sf::View(sf::FloatRect(0, 0, 1920, 1080)));

    if (_cursor_arrow.loadFromSystem(sf::Cursor::Arrow)) {
        _window.setMouseCursor(_cursor_arrow);
    }
    _cursor_hand.loadFromSystem(sf::Cursor::Hand);
}

void GameController::loadSharedResources()
{
    for (uint8_t i = 1; i <= 11; ++i) {
        std::string hat_path = "assets/hats/hat" + std::to_string(i) + ".png";
        if (!_hat_textures[i].loadFromFile(hat_path)) {
            std::cerr << "[CLIENT] Failed to load hat texture: " << hat_path << std::endl;
        }
    }
    if (!_ship_texture.loadFromFile("assets/spaceship/Default/default.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/Default/default.png" << std::endl;
    if (!_shop_texture.loadFromFile("assets/spaceship/shop/ship_skin.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/shop/ship_skin.png" << std::endl;
    if (!_missile1_texture.loadFromFile("assets/spaceship/missiles/Charge_1.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/Charge_1.png" << std::endl;
    if (!_missile2_texture.loadFromFile("assets/spaceship/missiles/Charge_2.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/Charge_2.png" << std::endl;
    if (!_missile3_texture.loadFromFile("assets/spaceship/missiles/Charge_3.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/Charge_3.png" << std::endl;
    if (!_laser_texture.loadFromFile("assets/spaceship/missiles/Lazer.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/Lazer.png" << std::endl;
    if (!_explode1_texture.loadFromFile("assets/spaceship/missiles/Explode_1.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/Explode_1.png" << std::endl;
    if (!_explode2_texture.loadFromFile("assets/spaceship/missiles/Explode_2.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/Explode_2.png" << std::endl;
    if (!_explode3_texture.loadFromFile("assets/spaceship/missiles/Explode_3.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/Explode_3.png" << std::endl;
    if (!_enemie1_texture.loadFromFile("assets/spaceship/Enemies/enemie1.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/Enemies/enemie1.png" << std::endl;
    if (!_enemie2_texture.loadFromFile("assets/spaceship/Enemies/enemie2.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/Enemies/enemie2.png" << std::endl;
    if (!_enemie3_texture.loadFromFile("assets/spaceship/Enemies/enemie3.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/Enemies/enemie3.png" << std::endl;
    if (!_toxic_coral_texture.loadFromFile("assets/Decor/toxic_coral.png"))
        std::cerr << "[ERROR] Impossible de charger assets/Decor/toxic_coral.png" << std::endl;
    if (!_boss_texture.loadFromFile("assets/spaceship/Boss/bosslvl1.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/Boss/bosslvl1.png" << std::endl;
    if (!_boss2_texture.loadFromFile("assets/spaceship/Boss/bosslvl2.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/Boss/bosslvl2.png" << std::endl;
    if (!_boss_missile_texture.loadFromFile("assets/spaceship/missiles/boss1_missile.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/boss1_missile.png" << std::endl;
    if (!_boss2_missile_texture.loadFromFile("assets/spaceship/missiles/boss2_missile.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/boss2_missile.png" << std::endl;
    if (!_charged_missile_texture.loadFromFile("assets/spaceship/missiles/charging_laser.png"))
        std::cerr << "[ERROR] Impossible de charger assets/spaceship/missiles/charging_laser.png" << std::endl;
    _enemy_textures = {
        {1, &_enemie1_texture},
        {2, &_enemie2_texture},
        {3, &_enemie3_texture},
        {4, &_toxic_coral_texture},
        {5, &_boss_texture},
        {6, &_boss2_texture}
    };
    if (!_powerup_heart_texture.loadFromFile("assets/power_up/heart.png"))
        std::cerr << "[ERROR] Impossible de charger assets/power_up/heart.png" << std::endl;
    if (!_powerup_instant_kill_texture.loadFromFile("assets/power_up/instant_kill.png"))
        std::cerr << "[ERROR] Impossible de charger assets/power_up/instant_kill.png" << std::endl;
    if (!_powerup_nuke_texture.loadFromFile("assets/power_up/nuke.png"))
        std::cerr << "[ERROR] Impossible de charger assets/power_up/nuke.png" << std::endl;
    if (!_powerup_shield_texture.loadFromFile("assets/power_up/shield.png"))
        std::cerr << "[ERROR] Impossible de charger assets/power_up/shield.png" << std::endl;
    _powerup_textures = {
        {1, &_powerup_heart_texture},
        {2, &_powerup_instant_kill_texture},
        {3, &_powerup_nuke_texture},
        {4, &_powerup_shield_texture}
    };
}

void GameController::initMenus()
{
    _home_menu = std::make_unique<HomeMenu>(1920, 1080);
    _settings_menu = std::make_unique<SettingsMenu>(1920, 1080, _music_manager);
    _connect_menu = std::make_unique<ConnectMenu>(1920, 1080);
    _server_list_menu = std::make_unique<ServerListMenu>(1920, 1080, _client);
    _lobby_menu = std::make_unique<LobbyMenu>(1920, 1080);
    _lobby_menu->setClient(&_client);
    _game = std::make_unique<GameView>(1920, 1080);
    _cooldown_display.loadFont("assets/font/retro_gaming.ttf");
}

void GameController::handleEvents()
{
    sf::Event event;
    while (_window.pollEvent(event)) {
        handleWindowEvents(event);
        dispatchEventByState(event);
    }
}

void GameController::handleWindowEvents(const sf::Event& event)
{
    if (event.type == sf::Event::Closed) {
        if (_client.isConnected()) {
            auto disconnect_msg = BINARY::BinaryProtocol::serializeDisconnect();
            _client.sendBinaryMessage(disconnect_msg);
        }
        _window.close();
    }
    if (event.type == sf::Event::Resized) {
        handleResizeEvent(event);
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F11) {
        toggleFullscreen();
    }
}

void GameController::handleResizeEvent(const sf::Event& event)
{
    _window_width = event.size.width;
    _window_height = event.size.height;
    if (_window_width < MIN_WIDTH || _window_height < MAX_HEIGHT) {
        _window.setSize(sf::Vector2u(MIN_WIDTH, MAX_HEIGHT));
    }
    _window.setView(sf::View(sf::FloatRect(0, 0, 1920, 1080)));
    updateMenusPositions();
}

void GameController::updateMenusPositions()
{
    _home_menu->updatePositions(1920, 1080);
    _settings_menu->updatePositions(1920, 1080);
    _connect_menu->updatePositions(1920, 1080);
    _server_list_menu->updatePositions(1920, 1080);
    _lobby_menu->updatePositions(1920, 1080);
    _game->updatePositions(1920, 1080);
}

void GameController::dispatchEventByState(const sf::Event& event)
{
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
        case SERVER_LIST:
            handleServerListEvents(event);
            break;
        case LOBBY:
            handleLobbyEvents(event);
            break;
        case GAME_PLAY:
            handleGameEvents(event, _window);
            break;
    }
}

void GameController::update()
{
    processPendingActions();
    static sf::Clock deltaClock;
    float deltaTime = deltaClock.restart().asSeconds();

    if (_current_state == MAIN_MENU) {
        _home_menu->update(deltaTime);
    }
    if (_current_state == LOBBY || _current_state == GAME_PLAY) {
        if (_current_state == LOBBY) {
            _lobby_menu->setPlayerCount(_player_count);
        }
        handlePlayerInput();
        float dt = 1.0f / 60.0f; // 60 FPS
        _ecs_manager.update(dt, 1920.0f, 1080.0f);
        _visual_effects_manager.update();
        _cooldown_display.update(dt);
    }
    _frame_count++;
    if (_fps_clock.getElapsedTime().asSeconds() >= 1.0f) {
        _fps = static_cast<float>(_frame_count) / _fps_clock.getElapsedTime().asSeconds();
        _frame_count = 0;
        _fps_clock.restart();
    }
    // Ping
    if (_ping_clock.getElapsedTime().asSeconds() >= 1.0f) {
        if (_current_state == LOBBY || _current_state == GAME_PLAY)
            _client.sendPing();
        _ping_clock.restart();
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
        case SERVER_LIST:
            _server_list_menu->render(_window);
            break;
        case LOBBY:
            _lobby_menu->render(_window, _ecs_manager.getRegistry(), _client.getClientId());
            _ecs_manager.render(_window, _player_names, Components::RenderLayer::LOBBY_ONLY, _lobby_menu->isShopOpen());
            _debug_hud.update(_fps, _client.getPacketLoss(), _client.getPing());
            _debug_hud.render(_window);
            break;
        case GAME_PLAY:
            _game->render(_window);
            _ecs_manager.render(_window, _player_names, Components::RenderLayer::GAME_ONLY);
            _visual_effects_manager.render(_window);
            _cooldown_display.render(_window);
            _debug_hud.update(_fps, _client.getPacketLoss(), _client.getPing());
            _debug_hud.render(_window);
            if (_game) _game->renderDeathScreen(_window);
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

void GameController::setCursor(bool hand)
{
    if (hand) {
        _window.setMouseCursor(_cursor_hand);
    } else {
        _window.setMouseCursor(_cursor_arrow);
    }
}

void GameController::processPendingActions()
{
    std::lock_guard<std::mutex> lock(_mutex);
    for (const auto& action : _pending_actions) {
        action();
    }
    _pending_actions.clear();
}

void GameController::toggleFullscreen()
{
    static bool is_fullscreen = false;
    _window.close();
    if (is_fullscreen) {
        _window.create(sf::VideoMode(_window_width, _window_height), "R-Type");
        _window.setFramerateLimit(60);
        _window.setIcon(ICON_SIZE,ICON_SIZE,_icon.getPixelsPtr());
    } else {
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        _window.create(sf::VideoMode(desktop.width, desktop.height), "R-Type", sf::Style::Fullscreen);
        _window_width = desktop.width;
        _window_height = desktop.height;
        _window.setFramerateLimit(60);
        _window.setIcon(ICON_SIZE,ICON_SIZE,_icon.getPixelsPtr());
    }
    is_fullscreen = !is_fullscreen;
    _window.setView(sf::View(sf::FloatRect(0, 0, 1920, 1080)));
}