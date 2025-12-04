/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** TextInputField.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class TextInputField {
    private:
        sf::Texture _backgroundTexture;
        sf::Sprite _backgroundSprite;
        sf::Text _text;
        std::string _value;
        std::string _placeholder;
        bool _active = false;
        size_t _maxChars;

    public:
        TextInputField(
            const std::string& backgroundImagePath,
            const sf::Font& font,
            unsigned int characterSize,
            size_t maxChars = 32
        );

        void setPosition(sf::Vector2f pos);
        void setSize(sf::Vector2f size);
        void setPlaceholder(const std::string& placeholder);
        void setSpriteScale(sf::Vector2f scale);
        void setThickness(float thickness);

        sf::Vector2f getPosition() const { return _backgroundSprite.getPosition(); }

        void setActive(bool active);
        bool isActive() const { return _active; }
        void handleInput(sf::Uint32 unicode);

        bool isClicked(int x, int y);
        bool isHovered(int x, int y);

        void applyHover(bool hover);
        void render(sf::RenderWindow& window);
        const std::string& getValue() const { return _value.empty() ? _placeholder : _value; }
        void clear();
};
