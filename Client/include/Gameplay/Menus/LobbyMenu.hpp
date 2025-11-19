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
#include "../Game/Ship/Ship.hpp"

class LobbyMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Font _font;
        sf::Text _info_text;
        unsigned int _window_width;
        unsigned int _window_height;
        int _player_count;

    public:
        LobbyMenu(unsigned int width, unsigned int height);
        ~LobbyMenu();
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height);
        void render(sf::RenderWindow& window, const std::map<int, Ship>& ships);
        void setPlayerCount(int count);
        void updateInfo();
};
