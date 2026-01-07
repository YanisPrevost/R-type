/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameView.hpp
*/

#pragma once

#include "BaseGame.hpp"

class GameView : public BaseGame
{
    public:
        GameView(unsigned int width, unsigned int height);
        ~GameView() override = default;

        void updatePositions(unsigned int width, unsigned int height) override;
        void update(float dt) override;
        void render(sf::RenderWindow& window) override;
};
