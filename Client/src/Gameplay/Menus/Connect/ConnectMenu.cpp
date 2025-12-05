/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ConnectMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/ConnectMenu.hpp"
#include "NetworkSocket.hpp"
#include <iostream>

ConnectMenu::ConnectMenu(unsigned int width, unsigned int height)
    : BaseMenu(width, height),
      _connect_button("assets/button/connect.png", "assets/button/connect_hover.png", "Continue",
                      sf::Vector2f(0,0), sf::Vector2f(0,0)),
      _back_button("assets/button/back.png", "assets/button/back_hover.png", "Back",
                      sf::Vector2f(0,0), sf::Vector2f(0,0))
{
    loadResources();

    _pseudoField = std::make_unique<TextInputField>(
        "assets/button/blank_button.png", _retro, static_cast<unsigned int>(height * 0.033f), 16
    );
    _ipField = std::make_unique<TextInputField>(
        "assets/button/blank_button.png", _retro, static_cast<unsigned int>(height * 0.033f), 32
    );
    _portField = std::make_unique<TextInputField>(
        "assets/button/blank_button.png", _retro, static_cast<unsigned int>(height * 0.033f), 5
    );

    updatePositions(width, height);
}

void ConnectMenu::loadResources()
{
    _title_text.setFont(_retro);
    _title_text.setString("JOIN A GAME");
    _title_text.setFillColor(sf::Color::White);

    _pseudo_label.setFont(_retro);
    _pseudo_label.setString("Pseudo:");
    _pseudo_label.setFillColor(sf::Color::White);

    _ip_label.setFont(_retro);
    _ip_label.setString("IP du serveur:");
    _ip_label.setFillColor(sf::Color::White);

    _port_label.setFont(_retro);
    _port_label.setString("Port:");
    _port_label.setFillColor(sf::Color::White);

    _background_texture.loadFromFile("assets/background/connect_bg.png");
    _background_sprite.setTexture(_background_texture);
}

void ConnectMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;

    _title_text.setCharacterSize(static_cast<unsigned int>(height * 0.06f));
    sf::FloatRect titleBounds = _title_text.getLocalBounds();
    _title_text.setOrigin(titleBounds.left + titleBounds.width / 2.0f, 0);
    _title_text.setPosition(width * 0.5f, height * 0.1f);
    _title_text.setOutlineThickness(2.0f);

    _pseudo_label.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    sf::FloatRect pseudoLabelBounds = _pseudo_label.getLocalBounds();
    _pseudo_label.setOrigin(pseudoLabelBounds.left + pseudoLabelBounds.width / 2.0f, 0);
    _pseudo_label.setPosition(width * 0.5f, height * 0.20f);
    _pseudo_label.setOutlineThickness(2.0f);

    _ip_label.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    sf::FloatRect ipLabelBounds = _ip_label.getLocalBounds();
    _ip_label.setOrigin(ipLabelBounds.left + ipLabelBounds.width / 2.0f, 0);
    _ip_label.setPosition(width * 0.5f, height * 0.34f);
    _ip_label.setOutlineThickness(2.0f);

    _port_label.setCharacterSize(static_cast<unsigned int>(height * 0.033f));
    sf::FloatRect portLabelBounds = _port_label.getLocalBounds();
    _port_label.setOrigin(portLabelBounds.left + portLabelBounds.width / 2.0f, 0);
    _port_label.setPosition(width * 0.5f, height * 0.48f);
    _port_label.setOutlineThickness(2.0f);

    _pseudoField->setSize({width * 0.375f, height * 0.067f});
    _pseudoField->setPosition({width * 0.5f - (width * 0.375f) / 2.0f, height * 0.24f});

    _ipField->setSize({width * 0.375f, height * 0.067f});
    _ipField->setPosition({width * 0.5f - (width * 0.375f) / 2.0f, height * 0.38f});
    _ipField->setPlaceholder(NetworkSocket::getLocalIP());

    _portField->setSize({width * 0.1875f, height * 0.067f});
    _portField->setPosition({width * 0.5f - (width * 0.1875f) / 2.0f, height * 0.52f});
    _portField->setPlaceholder("4242");

    _connect_button.setSize({width * 0.2f, height * 0.1f});
    _connect_button.setPosition({width * 0.7f - (width * 0.2f) / 2.0f, height * 0.75f});

    _back_button.setSize({width * 0.2f, height * 0.1f});
    _back_button.setPosition({width * 0.3f - (width * 0.2f) / 2.0f, height * 0.75f});

    _background_sprite.setScale(
        static_cast<float>(_window_width) / _background_texture.getSize().x,
        static_cast<float>(_window_height) / _background_texture.getSize().y
    );
}

void ConnectMenu::render(sf::RenderWindow& window)
{
    window.draw(_background_sprite);
    window.draw(_title_text);
    window.draw(_pseudo_label);
    window.draw(_ip_label);
    window.draw(_port_label);

    _pseudoField->render(window);
    _ipField->render(window);
    _portField->render(window);

    _connect_button.render(window);
    _back_button.render(window);
}

int ConnectMenu::handleClick(int x, int y)
{
    if (_pseudoField->isClicked(x, y)) {
        _pseudoField->setActive(!_pseudoField->isActive());
        _ipField->setActive(false);
        _portField->setActive(false);
    } else if (_ipField->isClicked(x, y)) {
        _pseudoField->setActive(false);
        _ipField->setActive(!_ipField->isActive());
        _portField->setActive(false);
    } else if (_portField->isClicked(x, y)) {
        _pseudoField->setActive(false);
        _ipField->setActive(false);
        _portField->setActive(!_portField->isActive());
    } else {
        _pseudoField->setActive(false);
        _ipField->setActive(false);
        _portField->setActive(false);
    }

    if (_back_button.isClicked(x, y)) return 1;
    if (_connect_button.isClicked(x, y)) return 2;

    return 0;
}

int ConnectMenu::handleHover(int x, int y)
{
    bool connectHover = _connect_button.isHovered(x, y);
    bool backHover = _back_button.isHovered(x, y);
    bool ipFieldHover = _ipField->isHovered(x, y);
    bool portFieldHover = _portField->isHovered(x, y);
    bool pseudoFieldHover = _pseudoField->isHovered(x, y);

    _connect_button.applyHover(connectHover);
    _back_button.applyHover(backHover);
    _ipField->applyHover(ipFieldHover);
    _portField->applyHover(portFieldHover);
    _pseudoField->applyHover(pseudoFieldHover);

    if (backHover) return 1;
    if (connectHover) return 2;
    if (ipFieldHover) return 3;
    if (portFieldHover) return 4;
    if (pseudoFieldHover) return 5;

    return 0;
}

void ConnectMenu::handleTextInput(sf::Uint32 unicode)
{
    _pseudoField->handleInput(unicode);
    _ipField->handleInput(unicode);
    _portField->handleInput(unicode);
}
