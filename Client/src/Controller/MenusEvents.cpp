/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** HandleEvent.cpp
*/

#include "../../include/Controller/GameController.hpp"
#include "../../include/Network/BinaryProtocol.hpp"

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
#ifdef AUDIO_ENABLED
            _menu_music.setVolume(std::min(_menu_music.getVolume() + 2.f, 100.f));
#endif
        } else if (action == 5) {
#ifdef AUDIO_ENABLED
            _menu_music.setVolume(std::max(_menu_music.getVolume() - 2.f, 0.f));
#endif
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
                std::string pseudo = _connect_menu->getPseudoInput();
                std::cout << "Tentative de connexion à: " << _connect_menu->getIpInput() << ":" << port << std::endl;
                _client.connectToServer(_connect_menu->getIpInput(), port);
                sf::sleep(sf::milliseconds(500));
                if (_client.isConnected()) {
                    if (!pseudo.empty()) {
                        auto set_name_data = BINARY::BinaryProtocol::serializeSetName(pseudo);
                        _client.sendBinaryMessage(set_name_data);
                    }
                    _current_state = LOBBY;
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
        if (event.key.code == sf::Keyboard::Z) {

        }
        if (event.key.code == sf::Keyboard::S) {

        }
        if (event.key.code == sf::Keyboard::Q) {

        }
        if (event.key.code == sf::Keyboard::D) {

        }
    }
}