/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** SettingsMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "BaseMenu.hpp"

class SettingsMenu : public BaseMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Text _title_text;
        sf::RectangleShape _back_button;
        sf::Text _back_button_text;

    public:
        SettingsMenu(unsigned int width, unsigned int height);
        ~SettingsMenu() override;
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void render(sf::RenderWindow& window) override;
        bool handleClick(int x, int y);
};
