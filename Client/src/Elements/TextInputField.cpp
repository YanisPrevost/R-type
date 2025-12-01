/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Button.cpp - version hover/click
*/

#include "../../../include/Elements/TextInputField.hpp"
#include <iostream>

TextInputField::TextInputField(
    const std::string& backgroundImagePath,
    const sf::Font& font,
    unsigned int characterSize,
    size_t maxChars
) : _maxChars(maxChars)
{
    // Load background
    _backgroundTexture.loadFromFile(backgroundImagePath);
    _backgroundSprite.setTexture(_backgroundTexture);

    // Setup text
    _text.setFont(font);
    _text.setCharacterSize(characterSize);
    _text.setFillColor(sf::Color::White);
}

void TextInputField::setPosition(sf::Vector2f pos)
{
    _backgroundSprite.setPosition(pos);

    float paddingX = _backgroundSprite.getGlobalBounds().width * 0.08f;
    float paddingY = _backgroundSprite.getGlobalBounds().height * 0.25f;

    _text.setPosition(pos.x + paddingX, pos.y + paddingY);
}

void TextInputField::setSize(sf::Vector2f size)
{
    sf::Vector2u texSize = _backgroundTexture.getSize();

    _backgroundSprite.setScale(
        size.x / texSize.x,
        size.y / texSize.y
    );

    float textSize = size.y * 0.4f;
    _text.setCharacterSize(static_cast<unsigned int>(textSize));

    float paddingX = size.x * 0.05f;
    float paddingY = size.y * 0.15f;

    _text.setPosition(
        _backgroundSprite.getPosition().x + paddingX,
        _backgroundSprite.getPosition().y + paddingY
    );
}

void TextInputField::setPlaceholder(const std::string& placeholder)
{
    _placeholder = placeholder;
    if (_value.empty()) {
        _text.setString(_placeholder);
        _text.setFillColor(sf::Color(150, 150, 150));
    }
}

void TextInputField::setThickness(float thickness)
{
    _text.setOutlineThickness(thickness);
}

void TextInputField::setSpriteScale(sf::Vector2f scale)
{
    _backgroundSprite.setScale(scale);
}

void TextInputField::setActive(bool active)
{
    _active = active;

    _backgroundSprite.setColor(
        _active ? sf::Color(255,255,255) : sf::Color(200, 200, 200)
    );

    if (_value.empty()) {
        _text.setFillColor(_active ? sf::Color::White : sf::Color(150, 150, 150));
    } else {
        _text.setFillColor(sf::Color::White);
    }
}

bool TextInputField::isClicked(int x, int y)
{
    return _backgroundSprite.getGlobalBounds().contains(x, y);
}

bool TextInputField::isHovered(int x, int y)
{
    return _backgroundSprite.getGlobalBounds().contains(x, y);
}

void TextInputField::applyHover(bool hover)
{
    if (hover) {
        _backgroundSprite.setColor(sf::Color(220, 220, 220));
    } else {
        _backgroundSprite.setColor(_active ? sf::Color(255,255,255) : sf::Color(200,200,200));
    }
}

void TextInputField::handleInput(sf::Uint32 unicode)
{
    if (!_active)
        return;

    // Backspace
    if (unicode == 8) {
        if (!_value.empty())
            _value.pop_back();
    } else if (unicode >= 32 && unicode < 128 && _value.size() < _maxChars) {
        _value += static_cast<char>(unicode);
    }

    if (_value.empty()) {
        _text.setString(_placeholder);
        _text.setFillColor(sf::Color(150, 150, 150));
    } else {
        _text.setString(_value);
        _text.setFillColor(sf::Color::White);
    }
}

void TextInputField::render(sf::RenderWindow& window)
{
    window.draw(_backgroundSprite);
    window.draw(_text);
}

void TextInputField::clear()
{
    _value.clear();
    _text.setString(_placeholder);
    _text.setFillColor(sf::Color(150, 150, 150));
}
