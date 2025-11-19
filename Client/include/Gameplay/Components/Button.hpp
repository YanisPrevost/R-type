/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Button.hpp - version hover/click
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button {
private:
    sf::Texture _texture;          // texture normale
    sf::Texture _hover_texture;    // texture hover
    sf::Sprite _sprite;
    sf::Vector2f _position;
    sf::Vector2f _size;
    std::string _name;

public:
    Button(const std::string& textureFile = "assets/button/play.png",
           const std::string& hoverTextureFile = "",
           const std::string& buttonName = "Button",
           const sf::Vector2f& position = sf::Vector2f(0,0),
           const sf::Vector2f& size = sf::Vector2f(0,0));

    ~Button() = default;

    void render(sf::RenderWindow& window);
    bool isClicked(int x, int y);
    bool isHovered(int x, int y);

    void applyHover(bool hover);

    void setPosition(const sf::Vector2f& position);
    void setSize(const sf::Vector2f& size);

    std::string getName() const { return _name; }
};
