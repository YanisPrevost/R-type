/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** HomeMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class HomeMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Font _font;
        sf::Text _title_text;
        sf::RectangleShape _play_button;
        sf::Text _play_button_text;
        sf::RectangleShape _settings_button;
        sf::Text _settings_button_text;
        sf::RectangleShape _quit_button;
        sf::Text _quit_button_text;

        unsigned int _window_width;
        unsigned int _window_height;

    public:
        HomeMenu(unsigned int width, unsigned int height);
        ~HomeMenu();

        void loadResources();
        void updatePositions(unsigned int width, unsigned int height);
        void render(sf::RenderWindow& window);
        int handleClick(int x, int y);  // Returns: 1=Play, 2=Settings, 3=Quit, 0=None
};
