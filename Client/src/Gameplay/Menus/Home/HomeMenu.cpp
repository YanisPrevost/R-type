/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** HomeMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/HomeMenu.hpp"
#include <iostream>

HomeMenu::HomeMenu(unsigned int width, unsigned int height)
    : _window_width(width), _window_height(height)
{
    loadResources();
    updatePositions(width, height);
}

HomeMenu::~HomeMenu()
{
}

void HomeMenu::loadResources()
{
    if (!_bg_texture.loadFromFile("assets/background/bg-back.png")) {
        std::cerr << "Erreur: Impossible de charger bg-back.png" << std::endl;
    }
    _bg_sprite.setTexture(_bg_texture);

    if (!_font.loadFromFile("assets/font/arial.ttf")) {
        std::cerr << "Erreur: Impossible de charger arial.ttf" << std::endl;
    }

    _title_text.setFont(_font);
    _title_text.setString("R-TYPE");
    _title_text.setFillColor(sf::Color::White);

    _play_button.setFillColor(sf::Color(0, 120, 200));
    _play_button_text.setFont(_font);
    _play_button_text.setString("Play");
    _play_button_text.setFillColor(sf::Color::White);

    _settings_button.setFillColor(sf::Color(0, 120, 200));
    _settings_button_text.setFont(_font);
    _settings_button_text.setString("Settings");
    _settings_button_text.setFillColor(sf::Color::White);
    _quit_button.setFillColor(sf::Color(200, 0, 0));
    _quit_button_text.setFont(_font);
    _quit_button_text.setString("Quit");
    _quit_button_text.setFillColor(sf::Color::White);
}

void HomeMenu::updatePositions(unsigned int width, unsigned int height)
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
    _title_text.setCharacterSize(static_cast<unsigned int>(height * 0.12f));
    _title_text.setPosition(width * 0.35f, height * 0.1f);
    // Play button
    _play_button.setSize(sf::Vector2f(width * 0.375f, height * 0.1f));
    _play_button.setPosition(width * 0.3125f, height * 0.35f);
    _play_button_text.setCharacterSize(static_cast<unsigned int>(height * 0.053f));
    _play_button_text.setPosition(width * 0.45f, height * 0.365f);
    // Settings button
    _settings_button.setSize(sf::Vector2f(width * 0.375f, height * 0.1f));
    _settings_button.setPosition(width * 0.3125f, height * 0.475f);
    _settings_button_text.setCharacterSize(static_cast<unsigned int>(height * 0.053f));
    _settings_button_text.setPosition(width * 0.4125f, height * 0.49f);
    // Quit button
    _quit_button.setSize(sf::Vector2f(width * 0.375f, height * 0.1f));
    _quit_button.setPosition(width * 0.3125f, height * 0.6f);
    _quit_button_text.setCharacterSize(static_cast<unsigned int>(height * 0.053f));
    _quit_button_text.setPosition(width * 0.45f, height * 0.615f);
}

void HomeMenu::render(sf::RenderWindow& window)
{
    window.draw(_bg_sprite);
    window.draw(_title_text);
    window.draw(_play_button);
    window.draw(_play_button_text);
    window.draw(_settings_button);
    window.draw(_settings_button_text);
    window.draw(_quit_button);
    window.draw(_quit_button_text);
}

int HomeMenu::handleClick(int x, int y)
{
    if (_play_button.getGlobalBounds().contains(x, y)) {
        return 1;  // Play
    } else if (_settings_button.getGlobalBounds().contains(x, y)) {
        return 2;  // Settings
    } else if (_quit_button.getGlobalBounds().contains(x, y)) {
        return 3;  // Quit
    }
    return 0;  // None
}
