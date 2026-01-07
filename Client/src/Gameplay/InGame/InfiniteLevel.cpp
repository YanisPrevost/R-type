/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameView.cpp
*/

#include "../../../include/Gameplay/InGame/GameView.hpp"
#include "../../../include/ECS/Components.hpp"
#include <iostream>

GameView::GameView(unsigned int width, unsigned int height) : BaseGame(width, height)
{
    updatePositions(width, height);
}

void GameView::updatePositions(unsigned int width, unsigned int height)
{
    BaseGame::updatePositions(width, height);
}

void GameView::update(float dt)
{
    (void)dt;
    _background.update();

}

void GameView::render(sf::RenderWindow& window)
{
    update(0);
    _background.render(window);
    renderGameInfo(window);
    renderDifficultyStars(window);
}