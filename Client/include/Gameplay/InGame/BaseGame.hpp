/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BaseGame.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "../../External/entt.hpp"
#include <map>
#include <string>
#include <iostream>

class BaseGame
{
    protected:
        unsigned int _window_width;
        unsigned int _window_height;

        sf::Font _retro;
        sf::Font _arial;
        sf::Sprite _bg_sprite;
        sf::Texture _bg_texture;

        void loadFont();
        void loadBackground();

    public:
        BaseGame(unsigned int width, unsigned int height);
        virtual ~BaseGame() = default;

        virtual void updatePositions(unsigned int width, unsigned int height);
        virtual void update(float dt) = 0;
        virtual void render(sf::RenderWindow& window) = 0;
};
