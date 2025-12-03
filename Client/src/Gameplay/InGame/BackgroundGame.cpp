/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BackgroundGame.cpp
*/

#include "../../../include/Gameplay/InGame/BackgroundGame.hpp"

bool BackgroundGame::load(const std::string& path, float windowWidth, float windowHeight)
{
    _windowWidth = windowWidth;
    _windowHeight = windowHeight;

    if (!_texture.loadFromFile(path)) {
        std::cerr << "[BackgroundGame] Error: failed to load texture: " << path << std::endl;
        return false;
    }

    _texture.setRepeated(false);

    _sprite1.setTexture(_texture);
    _sprite2.setTexture(_texture);

    _sprite1.setPosition(0.f, 0.f);
    _sprite2.setPosition((float)_texture.getSize().x, 0.f);

    _clock.restart();

    return true;
}

void BackgroundGame::setScrollSpeed(float speed)
{
    _scrollSpeed = speed;
}

void BackgroundGame::update()
{
    float dt = _clock.restart().asSeconds();

    float move = -_scrollSpeed * dt;

    _sprite1.move(move, 0.f);
    _sprite2.move(move, 0.f);

    float width = (float)_texture.getSize().x;

    if (_sprite1.getPosition().x + width < 0.f) {
        _sprite1.setPosition(_sprite2.getPosition().x + width, 0.f);
    }

    if (_sprite2.getPosition().x + width < 0.f) {
        _sprite2.setPosition(_sprite1.getPosition().x + width, 0.f);
    }
}

void BackgroundGame::render(sf::RenderWindow& window)
{
    window.draw(_sprite1);
    window.draw(_sprite2);
}
