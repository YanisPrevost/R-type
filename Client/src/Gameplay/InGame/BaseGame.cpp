/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BaseGame.cpp
*/

#include "../../../include/Gameplay/InGame/BaseGame.hpp"

BaseGame::BaseGame(unsigned int width, unsigned int height) : _window_width(width), _window_height(height)
{
    loadFont();
    _background.load("assets/background/game_bg.png", static_cast<float>(width), static_cast<float>(height));
    _background.setScrollSpeed(100.f);
}

void BaseGame::loadFont()
{
    if (!_retro.loadFromFile("assets/font/retro_gaming.ttf")) {
        std::cerr << "[ERROR] Impossible de charger assets/font/retro_gaming.ttf" << std::endl;
    }
    if (!_arial.loadFromFile("assets/font/arial.ttf")) {
        std::cerr << "[ERROR] Impossible de charger assets/font/arial.ttf" << std::endl;
    }
}


void BaseGame::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;
}
