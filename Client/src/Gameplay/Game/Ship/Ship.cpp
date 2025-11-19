/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Ship.cpp
*/

#include "../../../../include/Gameplay/Game/Ship/Ship.hpp"
#include <iostream>

Ship::Ship() : _client_id(-1), _x(0.0f), _y(0.0f), _texture(nullptr), _scale(1.0f),
    _current_frame(0), _total_frames(5), _animation_speed(0.1f), _color_offset_y(0)
{
}

Ship::Ship(int client_id, float x, float y)
    : _client_id(client_id), _x(x), _y(y), _texture(nullptr), _scale(1.0f),
      _current_frame(0), _total_frames(5), _animation_speed(0.1f), _color_offset_y(getColorOffsetFromId(client_id))
{
}

Ship::Ship(const Ship& other)
    : _client_id(other._client_id), _x(other._x), _y(other._y),
      _texture(other._texture), _texture_rect(other._texture_rect), _scale(other._scale),
      _current_frame(other._current_frame), _total_frames(other._total_frames),
      _animation_speed(other._animation_speed), _color_offset_y(other._color_offset_y)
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
        _color_offset_y = other._color_offset_y;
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

int Ship::getColorOffsetFromId(int client_id) const
{
    // Couleurs selon l'ID du joueur
    // Player 1: bleu (0), Player 2: violet (18), Player 3: vert (36),
    // Player 4: rouge (54), Player 5: bleu foncé (72)
    const int color_offsets[] = {0, 18, 35, 52, 70};
    const int num_colors = 5;

    if (client_id < 1 || client_id > 5) {
        return 0;
    }
    return color_offsets[(client_id - 1) % num_colors];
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
    _color_offset_y = getColorOffsetFromId(client_id);
}

void Ship::setColor(int client_id)
{
    _color_offset_y = getColorOffsetFromId(client_id);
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

void Ship::setupSprite(const sf::Texture& texture, float scale)
{
    setTexture(texture);
    _sprite.setTextureRect(sf::IntRect(0, _color_offset_y, 33, 18));
    setScale(scale);
    updateSpritePosition();
}

void Ship::updateAnimation()
{
    if (_animation_clock.getElapsedTime().asSeconds() >= _animation_speed) {
        _current_frame = (_current_frame + 1) % _total_frames;
        _sprite.setTextureRect(sf::IntRect(_current_frame * 33, _color_offset_y, 33, 18));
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
