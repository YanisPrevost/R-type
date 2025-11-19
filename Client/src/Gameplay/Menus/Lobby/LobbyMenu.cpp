/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** LobbyMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/LobbyMenu.hpp"
#include <iostream>

LobbyMenu::LobbyMenu(unsigned int width, unsigned int height)
    : _window_width(width), _window_height(height), _player_count(1)
{
    loadResources();
    updatePositions(width, height);
    updateInfo();
}

LobbyMenu::~LobbyMenu()
{
}

void LobbyMenu::loadResources()
{
    if (!_bg_texture.loadFromFile("assets/background/lobby_bg.png")) {
        std::cerr << "Erreur: Impossible de charger lobby_bg.png" << std::endl;
    }
    _bg_sprite.setTexture(_bg_texture);

    if (!_font.loadFromFile("assets/font/arial.ttf")) {
        std::cerr << "Erreur: Impossible de charger arial.ttf" << std::endl;
    }

    _info_text.setFont(_font);
    _info_text.setFillColor(sf::Color::White);
}

void LobbyMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;
    // Background scaling
    sf::Vector2u bg_size = _bg_texture.getSize();
    _bg_sprite.setScale(
        static_cast<float>(width) / bg_size.x,
        static_cast<float>(height) / bg_size.y
    );
    // Info text
    _info_text.setCharacterSize(static_cast<unsigned int>(height * 0.053f));
    _info_text.setPosition(width * 0.3125f, height * 0.417f);
}

void LobbyMenu::render(sf::RenderWindow& window, const std::map<int, Ship>& ships)
{
    window.draw(_bg_sprite);

    for (auto& pair : ships) {
        const_cast<Ship&>(pair.second).render(window);
    }

    window.draw(_info_text);
}

void LobbyMenu::setPlayerCount(int count)
{
    _player_count = count;
    updateInfo();
}

void LobbyMenu::updateInfo()
{
    std::string info = "Players connected: " + std::to_string(_player_count);
    _info_text.setString(info);
}
