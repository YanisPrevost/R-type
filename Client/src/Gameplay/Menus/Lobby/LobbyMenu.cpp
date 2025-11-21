/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** LobbyMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/LobbyMenu.hpp"
#include "../../../../include/ECS/Components.hpp"
#include <iostream>

LobbyMenu::LobbyMenu(unsigned int width, unsigned int height) : BaseMenu(width, height), _player_count(1)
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

    _info_text.setFont(_font);
    _info_text.setFillColor(sf::Color::White);
}

void LobbyMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;
    sf::Vector2u bg_size = _bg_texture.getSize();
    _bg_sprite.setScale(
        static_cast<float>(width) / bg_size.x,
        static_cast<float>(height) / bg_size.y
    );
    _info_text.setCharacterSize(static_cast<unsigned int>(height * 0.053f));
    _info_text.setPosition(width * 0.3125f, height * 0.417f);
}

void LobbyMenu::render(sf::RenderWindow& window, entt::registry& registry, const std::map<int, std::string>& player_names)
{
    window.draw(_bg_sprite);

    // view = les vaisseaux car TAG : Components::PlayerShip
    auto view = registry.view<Components::PlayerShip, Components::Position, Components::Sprite>();

    for (auto entity : view) {
        auto& pos = view.get<Components::Position>(entity);
        auto& sprite_comp = view.get<Components::Sprite>(entity);
        // Dessiner le sprite
        sprite_comp.sprite.setPosition(pos.x, pos.y);
        window.draw(sprite_comp.sprite);
        // Dessiner le pseudo au-dessus du ship
        if (registry.all_of<Components::NetworkId>(entity)) {
            auto& net_id = registry.get<Components::NetworkId>(entity);
            auto it = player_names.find(net_id.client_id);
            if (it != player_names.end()) {
                sf::Text name_text;
                name_text.setFont(_font);
                name_text.setString(it->second);
                name_text.setCharacterSize(20);
                name_text.setFillColor(sf::Color::White);
                name_text.setOutlineColor(sf::Color::Black);
                name_text.setOutlineThickness(1);
                sf::FloatRect text_bounds = name_text.getLocalBounds();
                name_text.setOrigin(text_bounds.left + text_bounds.width / 2.0f, 0);
                name_text.setPosition(pos.x + 33, pos.y - 25);
                window.draw(name_text);
            }
        }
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
