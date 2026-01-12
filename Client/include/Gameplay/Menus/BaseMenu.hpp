/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** BaseMenu.hpp - Classe abstraite de base pour tous les menus
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "../Elements/Button.hpp"
#include "../Utils/MusicManager.hpp"

class BaseMenu {
    protected:
        unsigned int _window_width;
        unsigned int _window_height;
        sf::Font _arial;
        sf::Font _retro;

        void loadFont();

    public:
        BaseMenu(unsigned int width, unsigned int height);
        virtual ~BaseMenu() = default;

        virtual void render(sf::RenderWindow& window) = 0;
        virtual void updatePositions(unsigned int width, unsigned int height) = 0;

        unsigned int getWidth() const { return _window_width; }
        unsigned int getHeight() const { return _window_height; }
};
