/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Level1.cpp
*/

#include "../../../include/Gameplay/InGame/Level1.hpp"
#include "../../../include/ECS/Components.hpp"
#include <iostream>

Level1::Level1(unsigned int width, unsigned int height) : BaseGame(width, height)
{
    updatePositions(width, height);
}

void Level1::updatePositions(unsigned int width, unsigned int height)
{
    BaseGame::updatePositions(width, height);
}

void Level1::update(float dt)
{
    (void)dt;
    _background.update();

}

void Level1::render(sf::RenderWindow& window)
{
    update(0);
    _background.render(window);
    renderGameInfo(window);
}