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
    _bg_sprite.setTexture(_bg_texture);
    updatePositions(width, height);
}

void Level1::updatePositions(unsigned int width, unsigned int height)
{
    BaseGame::updatePositions(width, height);
    if (_bg_texture.getSize().x > 0 && _bg_texture.getSize().y > 0) {
        _bg_sprite.setScale(
            static_cast<float>(width) / _bg_texture.getSize().x,
            static_cast<float>(height) / _bg_texture.getSize().y
        );
    }
}

void Level1::update(float dt)
{
    // Parallax or other level specific logic here
    (void)dt;
}

void Level1::render(sf::RenderWindow& window)
{
    window.draw(_bg_sprite);
}