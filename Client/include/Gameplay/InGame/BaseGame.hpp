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
#include "BackgroundParallax.hpp"

class BaseGame
{
    protected:
        unsigned int _window_width;
        unsigned int _window_height;

        sf::Font _retro;
        sf::Font _arial;

        float _scroll_offset;
        float _scroll_speed;

        BackgroundParallax _background;

    public:
        BaseGame(unsigned int width, unsigned int height);
        virtual ~BaseGame() = default;

        virtual void updatePositions(unsigned int width, unsigned int height);
        virtual void update(float dt) = 0;
        virtual void render(sf::RenderWindow& window) = 0;

        void loadFont();
};
