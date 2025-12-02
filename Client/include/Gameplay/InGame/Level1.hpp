/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Level1.hpp
*/

#pragma once

#include "BaseGame.hpp"

class Level1 : public BaseGame
{
    private:
      //  sf::Music _level_music;

    public:
        Level1(unsigned int width, unsigned int height);
        ~Level1() override = default;

        void updatePositions(unsigned int width, unsigned int height) override;
        void update(float dt) override;
        void render(sf::RenderWindow& window) override;
};
