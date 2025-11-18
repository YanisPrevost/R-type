/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** rtype_game.cpp
*/

#include "../include/rtype_client.hpp"

RTypeGame::RTypeGame(RTypeClient& client) : _client(client), _current_state(CONNECTION_MENU), _ip_input_active(false), _port_input_active(false)
{
    _window.create(sf::VideoMode(800, 600), "R-Type");
    _window.setFramerateLimit(60);
    _font.loadFromFile("assets/font/normal.ttf");
    _title_text.setFont(_font);
    _title_text.setString("R-TYPE");
    _title_text.setCharacterSize(48);
    _title_text.setFillColor(sf::Color::White);
    _title_text.setPosition(300, 100);
    // IP Label et Input
    _ip_label.setFont(_font);
    _ip_label.setString("IP du serveur:");
    _ip_label.setCharacterSize(20);
    _ip_label.setFillColor(sf::Color::White);
    _ip_label.setPosition(200, 200);
    _ip_input_box.setSize(sf::Vector2f(300, 40));
    _ip_input_box.setPosition(200, 230);
    _ip_input_box.setFillColor(sf::Color(50, 50, 50));
    _ip_input_box.setOutlineColor(sf::Color::White);
    _ip_input_box.setOutlineThickness(2);
    _ip_input_text.setFont(_font);
    _ip_input_text.setCharacterSize(20);
    _ip_input_text.setFillColor(sf::Color::White);
    _ip_input_text.setPosition(210, 235);
    // Port Label et Input
    _port_label.setFont(_font);
    _port_label.setString("Port:");
    _port_label.setCharacterSize(20);
    _port_label.setFillColor(sf::Color::White);
    _port_label.setPosition(200, 290);
    _port_input_box.setSize(sf::Vector2f(150, 40));
    _port_input_box.setPosition(200, 320);
    _port_input_box.setFillColor(sf::Color(50, 50, 50));
    _port_input_box.setOutlineColor(sf::Color::White);
    _port_input_box.setOutlineThickness(2);
    _port_input_text.setFont(_font);
    _port_input_text.setCharacterSize(20);
    _port_input_text.setFillColor(sf::Color::White);
    _port_input_text.setPosition(210, 325);
    // Bouton de connexion
    _connect_button.setSize(sf::Vector2f(200, 50));
    _connect_button.setPosition(300, 420);
    _connect_button.setFillColor(sf::Color(0, 100, 200));
    _connect_button_text.setFont(_font);
    _connect_button_text.setString("Connecter");
    _connect_button_text.setCharacterSize(24);
    _connect_button_text.setFillColor(sf::Color::White);
    _connect_button_text.setPosition(330, 430);
    _game_info_text.setFont(_font);
    _game_info_text.setCharacterSize(20);
    _game_info_text.setFillColor(sf::Color::White);
    _game_info_text.setPosition(50, 50);
    _ip_input = "127.0.0.1";
    _port_input = "4242";
    _ip_input_text.setString(_ip_input);
    _port_input_text.setString(_port_input);
}

RTypeGame::~RTypeGame()
{
    _window.close();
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
                    _current_state = GAME_ROOM;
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
                        _current_state = GAME_ROOM;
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
                        _current_state = GAME_ROOM;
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

void RTypeGame::handleGameRoomEvents(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            _client.stop();
            _window.close();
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
        if (_current_state == CONNECTION_MENU) {
            handleConnectionMenuEvents(event);
        } else if (_current_state == GAME_ROOM) {
            handleGameRoomEvents(event);
        }
    }
}

void RTypeGame::update()
{
    if (_current_state == GAME_ROOM) {
        std::string info = "Connecté au serveur\n";
        info += "ID Client: " + std::to_string(_client.getClientId()) + "\n";
        info += "\nAppuyez sur ESC pour quitter";
        _game_info_text.setString(info);
    }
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

void RTypeGame::renderGameRoom()
{
    _window.clear(sf::Color(0, 0, 50));
    _window.draw(_game_info_text);
    _window.display();
}

void RTypeGame::render()
{
    if (_current_state == CONNECTION_MENU) {
        renderConnectionMenu();
    } else if (_current_state == GAME_ROOM) {
        renderGameRoom();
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
