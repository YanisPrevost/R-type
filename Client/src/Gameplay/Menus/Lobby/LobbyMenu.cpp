/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** LobbyMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/LobbyMenu.hpp"
#include "../../../../include/ECS/Components.hpp"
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

void LobbyMenu::render(sf::RenderWindow& window, entt::registry& registry)
{
    window.draw(_bg_sprite);

    // Affiche uniquement les vaisseaux joueurs car TAG : Components::PlayerShip
    auto view = registry.view<Components::PlayerShip, Components::Position, Components::Sprite>();

    for (auto entity : view) {
        auto& pos = view.get<Components::Position>(entity);
        auto& sprite_comp = view.get<Components::Sprite>(entity);
        sprite_comp.sprite.setPosition(pos.x, pos.y);
        window.draw(sprite_comp.sprite);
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
