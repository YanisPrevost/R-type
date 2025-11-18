/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** SettingsMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/SettingsMenu.hpp"
#include <iostream>

SettingsMenu::SettingsMenu(unsigned int width, unsigned int height)
    : _window_width(width), _window_height(height)
{
    loadResources();
    updatePositions(width, height);
}

SettingsMenu::~SettingsMenu()
{
}

void SettingsMenu::loadResources()
{
    if (!_bg_texture.loadFromFile("assets/background/setting_bg.png")) {
        std::cerr << "Erreur: Impossible de charger setting_bg.png" << std::endl;
    }
    _bg_sprite.setTexture(_bg_texture);

    if (!_font.loadFromFile("assets/font/arial.ttf")) {
        std::cerr << "Erreur: Impossible de charger arial.ttf" << std::endl;
    }

    _title_text.setFont(_font);
    _title_text.setString("SETTINGS");
    _title_text.setFillColor(sf::Color::White);

    _back_button.setFillColor(sf::Color(100, 100, 100));
    _back_button_text.setFont(_font);
    _back_button_text.setString("Back");
    _back_button_text.setFillColor(sf::Color::White);
}

void SettingsMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;
    // Background scaling
    sf::Vector2u bg_size = _bg_texture.getSize();
    _bg_sprite.setScale(
        static_cast<float>(width) / bg_size.x,
        static_cast<float>(height) / bg_size.y
    );
    // Title
    _title_text.setCharacterSize(static_cast<unsigned int>(height * 0.08f));
    _title_text.setPosition(width * 0.35f, height * 0.1f);
    // Back button
    _back_button.setSize(sf::Vector2f(width * 0.25f, height * 0.083f));
    _back_button.setPosition(width * 0.375f, height * 0.75f);
    _back_button_text.setCharacterSize(static_cast<unsigned int>(height * 0.047f));
    _back_button_text.setPosition(width * 0.447f, height * 0.76f);
}

void SettingsMenu::render(sf::RenderWindow& window)
{
    window.draw(_bg_sprite);
    window.draw(_title_text);
    window.draw(_back_button);
    window.draw(_back_button_text);
}

bool SettingsMenu::handleClick(int x, int y)
{
    return _back_button.getGlobalBounds().contains(x, y);
}
