/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Ship.cpp
*/

#include "../../../../include/Gameplay/Game/Ship/Ship.hpp"
#include <iostream>

Ship::Ship() : _client_id(-1), _x(0.0f), _y(0.0f), _texture(nullptr), _scale(1.0f),
               _current_frame(0), _total_frames(5), _animation_speed(0.1f)
{
}

Ship::Ship(int client_id, float x, float y)
    : _client_id(client_id), _x(x), _y(y), _texture(nullptr), _scale(1.0f),
      _current_frame(0), _total_frames(5), _animation_speed(0.1f)
{
}

Ship::Ship(const Ship& other)
    : _client_id(other._client_id), _x(other._x), _y(other._y),
      _texture(other._texture), _texture_rect(other._texture_rect), _scale(other._scale),
      _current_frame(other._current_frame), _total_frames(other._total_frames),
      _animation_speed(other._animation_speed)
{
    if (_texture) {
        _sprite.setTexture(*_texture);
        _sprite.setTextureRect(_texture_rect);
        _sprite.setScale(_scale, _scale);
        _sprite.setPosition(_x, _y);
    }
}

Ship& Ship::operator=(const Ship& other)
{
    if (this != &other) {
        _client_id = other._client_id;
        _x = other._x;
        _y = other._y;
        _texture = other._texture;
        _texture_rect = other._texture_rect;
        _scale = other._scale;
        _current_frame = other._current_frame;
        _total_frames = other._total_frames;
        _animation_speed = other._animation_speed;
        if (_texture) {
            _sprite.setTexture(*_texture);
            _sprite.setTextureRect(_texture_rect);
            _sprite.setScale(_scale, _scale);
            _sprite.setPosition(_x, _y);
        }
    }
    return *this;
}

Ship::~Ship()
{
}

void Ship::updateSpritePosition()
{
    _sprite.setPosition(_x, _y);
}

int Ship::getClientId() const
{
    return _client_id;
}

float Ship::getX() const
{
    return _x;
}

float Ship::getY() const
{
    return _y;
}

const sf::Sprite& Ship::getSprite() const
{
    return _sprite;
}

void Ship::setPosition(float x, float y)
{
    _x = x;
    _y = y;
    updateSpritePosition();
}

void Ship::setClientId(int client_id)
{
    _client_id = client_id;
}

void Ship::setScale(float scale)
{
    _scale = scale;
    _sprite.setScale(scale, scale);
}

void Ship::setTextureRect(const sf::IntRect& rect)
{
    _texture_rect = rect;
    _sprite.setTextureRect(rect);
}

void Ship::setTexture(const sf::Texture& texture)
{
    _texture = &texture;
    _sprite.setTexture(*_texture);
}

void Ship::setupSprite(const sf::Texture& texture, const sf::IntRect& rect, float scale)
{
    setTexture(texture);
    setTextureRect(rect);
    setScale(scale);
    updateSpritePosition();
}

void Ship::updateAnimation()
{
    if (_animation_clock.getElapsedTime().asSeconds() >= _animation_speed) {
        _current_frame = (_current_frame + 1) % _total_frames;
        _sprite.setTextureRect(sf::IntRect(_current_frame * 33, 0, 33, 18));
        _animation_clock.restart();
    }
}

void Ship::update()
{
    updateAnimation();
}

void Ship::render(sf::RenderWindow& window)
{
    window.draw(_sprite);
}
