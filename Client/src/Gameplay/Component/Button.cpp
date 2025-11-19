/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Button.cpp - version hover/click
*/

#include "../../../include/Gameplay/Button.hpp"
#include <iostream>

Button::Button(const std::string& textureFile,
               const std::string& hoverTextureFile,
               const std::string& buttonName,
               const sf::Vector2f& position,
               const sf::Vector2f& size)
    : _position(position), _size(size), _name(buttonName)
{
    if (!_texture.loadFromFile(textureFile)) {
        std::cerr << "Erreur: impossible de charger " << textureFile << std::endl;
        exit(84);
    }

    _sprite.setTexture(_texture);
    _sprite.setPosition(_position);

    if (!hoverTextureFile.empty()) {
        if (!_hover_texture.loadFromFile(hoverTextureFile)) {
            std::cerr << "Erreur: impossible de charger hover " << hoverTextureFile << std::endl;
        }
    }

    if (_size.x > 0 && _size.y > 0) {
        _sprite.setScale(_size.x / _texture.getSize().x,
                         _size.y / _texture.getSize().y);
    }
}

void Button::render(sf::RenderWindow& window)
{
    window.draw(_sprite);
}

bool Button::isClicked(int x, int y)
{
    return _sprite.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y));
}

bool Button::isHovered(int x, int y)
{
    return _sprite.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y));
}

void Button::applyHover(bool hover)
{
    if (hover && _hover_texture.getSize().x > 0)
        _sprite.setTexture(_hover_texture);
    else
        _sprite.setTexture(_texture);
}

void Button::setPosition(const sf::Vector2f& position)
{
    _position = position;
    _sprite.setPosition(_position);
}

void Button::setSize(const sf::Vector2f& size)
{
    _size = size;
    if (_size.x > 0 && _size.y > 0 && _texture.getSize().x > 0 && _texture.getSize().y > 0) {
        _sprite.setScale(_size.x / _texture.getSize().x,
                         _size.y / _texture.getSize().y);
    }
}
