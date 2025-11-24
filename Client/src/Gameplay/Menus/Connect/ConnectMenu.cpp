/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ConnectMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/ConnectMenu.hpp"
#include <iostream>

ConnectMenu::ConnectMenu(unsigned int width, unsigned int height) : BaseMenu(width, height),
      _pseudo_input(""), _ip_input("10.79.216.25"), _port_input("4242"),
      _pseudo_input_active(false), _ip_input_active(false), _port_input_active(false)
{
    loadResources();
    updatePositions(width, height);
}

ConnectMenu::~ConnectMenu()
{
}

void ConnectMenu::loadResources()
{
    _title_text.setFont(_font);
    _title_text.setString("CONNECT TO SERVER");
    _title_text.setFillColor(sf::Color::White);

    _pseudo_label.setFont(_font);
    _pseudo_label.setString("Pseudo:");
    _pseudo_label.setFillColor(sf::Color::White);

    _pseudo_input_box.setFillColor(sf::Color(50, 50, 50));
    _pseudo_input_box.setOutlineColor(sf::Color::White);
    _pseudo_input_box.setOutlineThickness(2);

    _pseudo_input_text.setFont(_font);
    _pseudo_input_text.setString(_pseudo_input);
    _pseudo_input_text.setFillColor(sf::Color::White);

    _ip_label.setFont(_font);
    _ip_label.setString("IP du serveur:");
    _ip_label.setFillColor(sf::Color::White);

    _ip_input_box.setFillColor(sf::Color(50, 50, 50));
    _ip_input_box.setOutlineColor(sf::Color::White);
    _ip_input_box.setOutlineThickness(2);

    _ip_input_text.setFont(_font);
    _ip_input_text.setString(_ip_input);
    _ip_input_text.setFillColor(sf::Color::White);

    _port_label.setFont(_font);
    _port_label.setString("Port:");
    _port_label.setFillColor(sf::Color::White);

    _port_input_box.setFillColor(sf::Color(50, 50, 50));
    _port_input_box.setOutlineColor(sf::Color::White);
    _port_input_box.setOutlineThickness(2);

    _port_input_text.setFont(_font);
    _port_input_text.setString(_port_input);
    _port_input_text.setFillColor(sf::Color::White);

    _connect_button.setFillColor(sf::Color(0, 100, 200));
    _connect_button_text.setFont(_font);
    _connect_button_text.setString("Connecter");
    _connect_button_text.setFillColor(sf::Color::White);
}

void ConnectMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;

    _title_text.setCharacterSize(static_cast<unsigned int>(height * 0.06f));
    _title_text.setPosition(width * 0.25f, height * 0.1f);

    _pseudo_label.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    _pseudo_label.setPosition(width * 0.25f, height * 0.2f);
    _pseudo_input_box.setSize(sf::Vector2f(width * 0.375f, height * 0.067f));
    _pseudo_input_box.setPosition(width * 0.25f, height * 0.24f);
    _pseudo_input_text.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    _pseudo_input_text.setPosition(width * 0.2625f, height * 0.25f);

    _ip_label.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    _ip_label.setPosition(width * 0.25f, height * 0.34f);
    _ip_input_box.setSize(sf::Vector2f(width * 0.375f, height * 0.067f));
    _ip_input_box.setPosition(width * 0.25f, height * 0.38f);
    _ip_input_text.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    _ip_input_text.setPosition(width * 0.2625f, height * 0.39f);

    _port_label.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    _port_label.setPosition(width * 0.25f, height * 0.48f);
    _port_input_box.setSize(sf::Vector2f(width * 0.1875f, height * 0.067f));
    _port_input_box.setPosition(width * 0.25f, height * 0.52f);
    _port_input_text.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    _port_input_text.setPosition(width * 0.2625f, height * 0.53f);

    _connect_button.setSize(sf::Vector2f(width * 0.25f, height * 0.083f));
    _connect_button.setPosition(width * 0.375f, height * 0.68f);
    _connect_button_text.setCharacterSize(static_cast<unsigned int>(height * 0.04f));
    _connect_button_text.setPosition(width * 0.415f, height * 0.695f);
}

void ConnectMenu::updateInputBoxes()
{
    if (_pseudo_input_active) {
        _pseudo_input_box.setOutlineColor(sf::Color::Green);
        _ip_input_box.setOutlineColor(sf::Color::White);
        _port_input_box.setOutlineColor(sf::Color::White);
    } else if (_ip_input_active) {
        _ip_input_box.setOutlineColor(sf::Color::Green);
        _pseudo_input_box.setOutlineColor(sf::Color::White);
        _port_input_box.setOutlineColor(sf::Color::White);
    } else if (_port_input_active) {
        _port_input_box.setOutlineColor(sf::Color::Green);
        _pseudo_input_box.setOutlineColor(sf::Color::White);
        _ip_input_box.setOutlineColor(sf::Color::White);
    } else {
        _pseudo_input_box.setOutlineColor(sf::Color::White);
        _ip_input_box.setOutlineColor(sf::Color::White);
        _port_input_box.setOutlineColor(sf::Color::White);
    }
}

void ConnectMenu::render(sf::RenderWindow& window)
{
    window.draw(_title_text);
    window.draw(_pseudo_label);
    window.draw(_pseudo_input_box);
    window.draw(_pseudo_input_text);
    window.draw(_ip_label);
    window.draw(_ip_input_box);
    window.draw(_ip_input_text);
    window.draw(_port_label);
    window.draw(_port_input_box);
    window.draw(_port_input_text);
    window.draw(_connect_button);
    window.draw(_connect_button_text);
}

void ConnectMenu::handleClick(int x, int y)
{
    if (_pseudo_input_box.getGlobalBounds().contains(x, y)) {
        _pseudo_input_active = true;
        _ip_input_active = false;
        _port_input_active = false;
    } else if (_ip_input_box.getGlobalBounds().contains(x, y)) {
        _ip_input_active = true;
        _pseudo_input_active = false;
        _port_input_active = false;
    } else if (_port_input_box.getGlobalBounds().contains(x, y)) {
        _port_input_active = true;
        _pseudo_input_active = false;
        _ip_input_active = false;
    } else {
        _pseudo_input_active = false;
        _ip_input_active = false;
        _port_input_active = false;
    }
    updateInputBoxes();
}

void ConnectMenu::handleTextInput(sf::Uint32 unicode)
{
    if (_pseudo_input_active) {
        if (unicode == BACKSPACE_KEY) {
            if (!_pseudo_input.empty()) {
                _pseudo_input.pop_back();
            }
        } else if (unicode < 128 && unicode >= 32 && _pseudo_input.length() < 16) {
            _pseudo_input += static_cast<char>(unicode);
        }
        _pseudo_input_text.setString(_pseudo_input);
    } else if (_ip_input_active) {
        if (unicode == BACKSPACE_KEY) {
            if (!_ip_input.empty()) {
                _ip_input.pop_back();
            }
        } else if (unicode < 128 && unicode >= 32) {
            _ip_input += static_cast<char>(unicode);
        }
        _ip_input_text.setString(_ip_input);
    } else if (_port_input_active) {
        if (unicode == BACKSPACE_KEY) {
            if (!_port_input.empty()) {
                _port_input.pop_back();
            }
        } else if (unicode >= '0' && unicode <= '9') {
            _port_input += static_cast<char>(unicode);
        }
        _port_input_text.setString(_port_input);
    }
}

bool ConnectMenu::isConnectButtonClicked(int x, int y)
{
    return _connect_button.getGlobalBounds().contains(x, y);
}
