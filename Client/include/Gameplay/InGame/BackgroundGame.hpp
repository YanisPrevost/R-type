/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BackgroundGame.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class BackgroundGame
{
private:
    sf::Texture _texture;
    sf::Sprite _sprite1;
    sf::Sprite _sprite2;

    float _scrollSpeed = 200.f;
    float _windowWidth = 0;
    float _windowHeight = 0;

    sf::Clock _clock;

public:
    BackgroundGame() = default;
    ~BackgroundGame() = default;

    bool load(const std::string& path, float windowWidth, float windowHeight);
    void setScrollSpeed(float speed);

    void update();
    void render(sf::RenderWindow& window);

    sf::Sprite getcSprite1() const { return _sprite1; }
    sf::Sprite getcSprite2() const { return _sprite2; }
    sf::Texture getcTexture() const { return _texture; }
    float getcScrollSpeed() const { return _scrollSpeed; }
};
