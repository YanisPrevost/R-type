/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** HandleEvent.cpp
*/

#include "../../include/Controller/GameController.hpp"
#include "../../Common/BinaryProtocol.hpp"

void GameController::changeWindowRatio(float ratioX, float ratioY, unsigned int baseHeight)
{
    unsigned int newWidth = static_cast<unsigned int>(baseHeight * ratioX / ratioY);
    _window.create(sf::VideoMode(newWidth, baseHeight), "R-Type");
    _window.setIcon(ICON_SIZE, ICON_SIZE,_icon.getPixelsPtr());
    _window.setFramerateLimit(60);
    _window_width = newWidth;
    _window_height = baseHeight;
}

void GameController::handleMainMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i pixel_pos = sf::Mouse::getPosition(_window);
        sf::Vector2f world_pos = _window.mapPixelToCoords(pixel_pos);
        int action = _home_menu->handleClick(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y));
        if (action == 1) {
            _current_state = CONNECTION_MENU;
        } else if (action == 2) {
            _current_state = SETTINGS_MENU;
        } else if (action == 3) {
            _window.close();
        } else if (action == 4) {
            _music_manager.setMenuVolume(std::min(_music_manager.getMenuVolume() + 2.f, 100.f));
            _sound_manager.setVolume(_music_manager.getMenuVolume());
            _settings_menu->setVolumeText(_music_manager.getMenuVolume());
        } else if (action == 5) {
            _music_manager.setMenuVolume(std::max(_music_manager.getMenuVolume() - 2.f, 0.f));
            _settings_menu->setVolumeText(_music_manager.getMenuVolume());
            _sound_manager.setVolume(_music_manager.getMenuVolume());
        }
    }
    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2i pixel_pos = sf::Mouse::getPosition(_window);
        sf::Vector2f world_pos = _window.mapPixelToCoords(pixel_pos);
        bool hovered = _home_menu->handleHover(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y));
        setCursor(hovered);
    }
}

void GameController::handleSettingsMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i pixel_pos = sf::Mouse::getPosition(_window);
        sf::Vector2f world_pos = _window.mapPixelToCoords(pixel_pos);
        int action = _settings_menu->handleClick(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y));
        if (action == 1) {
            _current_state = MAIN_MENU;
        } else if (action == 2) {
            _music_manager.setMenuVolume(std::min(_music_manager.getMenuVolume() + 2.f, 100.f));
            _settings_menu->setVolumeText(_music_manager.getMenuVolume());
            _sound_manager.setVolume(_music_manager.getMenuVolume());
        } else if (action == 3) {
            _music_manager.setMenuVolume(std::max(_music_manager.getMenuVolume() - 2.f, 0.f));
            _settings_menu->setVolumeText(_music_manager.getMenuVolume());
            _sound_manager.setVolume(_music_manager.getMenuVolume());
        } else if (action == 6) {
            changeWindowRatio(16.f, 9.f, 768);
        } else if (action == 7) {
            changeWindowRatio(4.f, 3.f, 768);
        }
    }

    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2i pixel_pos = sf::Mouse::getPosition(_window);
        sf::Vector2f world_pos = _window.mapPixelToCoords(pixel_pos);
        bool hovered = _settings_menu->handleHover(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y));
        setCursor(hovered);
    }
}

void GameController::handleConnectionMenuEvents(const sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i pixel_pos = sf::Mouse::getPosition(_window);
        sf::Vector2f world_pos = _window.mapPixelToCoords(pixel_pos);

        int action = _connect_menu->handleClick(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y));
        if (action == 1) {
            _current_state = MAIN_MENU;
            return;
        } else if (action == 2) {
            try {
                int port = std::stoi(_connect_menu->getPortInput());
                std::string pseudo = _connect_menu->getPseudoInput();
                std::cout << "Tentative de connexion à: " << _connect_menu->getIpInput() << ":" << port << std::endl;
                _client.connectToServer(_connect_menu->getIpInput(), port);
                sf::sleep(sf::milliseconds(500));
                if (_client.isConnected()) {
                    if (pseudo.empty()) { pseudo = ""; }
                    _current_state = SERVER_LIST;
                    _server_list_menu->refreshLobbyList();
                }
            } catch (const std::exception& e) {
                std::cerr << "Erreur de connexion: " << e.what() << std::endl;
            }
        }
    }

    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2i pixel_pos = sf::Mouse::getPosition(_window);
        sf::Vector2f world_pos = _window.mapPixelToCoords(pixel_pos);
        bool hovered = _connect_menu->handleHover(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y));
        setCursor(hovered);
    }

    if (event.type == sf::Event::TextEntered) {
        _connect_menu->handleTextInput(event.text.unicode);
    }
}

void GameController::handleServerListEvents(const sf::Event& event)
{
    uint16_t port = _server_list_menu->handleEvents(const_cast<sf::Event&>(event), _window);

    if (_server_list_menu->is_back_button_clicked) {
        _current_state = MAIN_MENU;
        _server_list_menu->is_back_button_clicked = false;
        return;
    } else if (port != 0) {
        std::string ip = _connect_menu->getIpInput();
        _ecs_manager.clear();
        _client.connectToServer(ip, port);

        // Small delay to ensure socket is ready
        sf::sleep(sf::milliseconds(100));

        _lobby_menu->clearChat();
        std::string pseudo = _connect_menu->getPseudoInput();
        if (pseudo.empty()) pseudo = "Player";
        auto set_name_data = BINARY::BinaryProtocol::serializeSetName(pseudo);
        _client.sendBinaryMessage(set_name_data);
        _current_state = LOBBY;
    }
}

void GameController::handleLobbyEvents(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed) {
        _lobby_menu->handleShopInteraction(_ecs_manager.getRegistry(), event.key);
        if (event.key.code == sf::Keyboard::Escape) {
            _lobby_menu->setShopOpen(false);
            _client.stop();
            _ecs_manager.clear();
            _current_state = MAIN_MENU;
        }
        if (event.key.code == sf::Keyboard::Enter) {
            if (!_lobby_menu->isSendingMessage()) {
                _lobby_menu->activateChat();
            }
        }
    }

    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i pixel_pos = sf::Mouse::getPosition(_window);
        sf::Vector2f world_pos = _window.mapPixelToCoords(pixel_pos);
        int action = _lobby_menu->handleClick(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y), _ecs_manager.getRegistry());
        if (action == 1) {
            _is_ready = !_is_ready;
            _client.sendReady(_is_ready);
            _lobby_menu->setReadyState(_is_ready);
        }
        _lobby_menu->handleChatClick(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y));
    }

    if (event.type == sf::Event::TextEntered) {
        _lobby_menu->handleChatInput(event.text.unicode);
    }

    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2i pixel_pos = sf::Mouse::getPosition(_window);
        sf::Vector2f world_pos = _window.mapPixelToCoords(pixel_pos);
        bool hovered = _lobby_menu->handleHover(static_cast<int>(world_pos.x), static_cast<int>(world_pos.y), _ecs_manager.getRegistry());
        setCursor(hovered);
    }

}