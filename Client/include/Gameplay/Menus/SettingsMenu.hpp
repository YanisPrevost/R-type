/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** SettingsMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class SettingsMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Font _font;
        sf::Text _title_text;
        sf::RectangleShape _back_button;
        sf::Text _back_button_text;

        unsigned int _window_width;
        unsigned int _window_height;

    public:
        SettingsMenu(unsigned int width, unsigned int height);
        ~SettingsMenu();
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height);
        void render(sf::RenderWindow& window);
        bool handleClick(int x, int y);  // Returns true if back button clicked
};
