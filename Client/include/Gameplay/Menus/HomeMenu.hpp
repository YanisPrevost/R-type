/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** HomeMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "../Components/Button.hpp"
#include <string>

class HomeMenu {
    private:
        unsigned int _window_width;
        unsigned int _window_height;

        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;

        sf::Font _font;
        sf::Text _title_text;

        Button _play_button;
        Button _settings_button;
        Button _quit_button;
        Button _volume_up_button;
        Button _volume_down_button;

    public:
        HomeMenu(unsigned int width, unsigned int height);
        ~HomeMenu();

        void loadResources();
        void updatePositions(unsigned int width, unsigned int height);
        void render(sf::RenderWindow& window);

        int handleClick(int x, int y);
        int handleHover(int x, int y);
};
