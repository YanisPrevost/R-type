/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** LobbyMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <string>
#include <map>
#include <entt.hpp>
#include "BaseMenu.hpp"

class LobbyMenu : public BaseMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Text _info_text;
        int _player_count;

    public:
        LobbyMenu(unsigned int width, unsigned int height);
        ~LobbyMenu() override;
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void render(sf::RenderWindow& window) override { (void)window; }
        void render(sf::RenderWindow& window, entt::registry& registry, const std::map<int, std::string>& player_names);  // Surcharge
        void setPlayerCount(int count);
        void updateInfo();
};
