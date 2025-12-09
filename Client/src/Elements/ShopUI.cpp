/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ShopUI.cpp - version hover/click
*/

#include "../../../include/Elements/ShopUI.hpp"
#include <iostream>

ShopUI::ShopUI() :
    _buy_button("assets/button/4_3.png", "assets/button/4_3_hover.png", "Buy"),
    _item1_button("assets/shopUI/item1.png", "assets/shopUI/item1.png", "Item 1"),
    _item2_button("assets/shopUI/item1.png", "assets/shopUI/item1.png", "Item 2"),
    _item3_button("assets/shopUI/item1.png", "assets/shopUI/item1.png", "Item 3"),
    _item4_button("assets/shopUI/item1.png", "assets/shopUI/item1.png", "Item 4")
{
    if (!_background_texture.loadFromFile("assets/background/shop_bg.png"))
        std::cerr << "Erreur: Impossible de charger shop_background.png" << std::endl;
    _background_sprite.setTexture(_background_texture);

    if (!_font.loadFromFile("assets/font/arial.ttf"))
        std::cerr << "Erreur: Impossible de charger arial.ttf" << std::endl;

    _title_text.setFont(_font);
    _title_text.setString("Shop");
    _title_text.setCharacterSize(24);
    _title_text.setFillColor(sf::Color::White);
    _title_text.setOutlineColor(sf::Color::Black);
    _title_text.setOutlineThickness(2);
}

void ShopUI::render(sf::RenderWindow& window)
{
    if (_is_shop_open) {
        window.draw(_background_sprite);
        window.draw(_title_text);
        _item1_button.render(window);
        _item2_button.render(window);
        _item3_button.render(window);
        _item4_button.render(window);
        _buy_button.render(window);
    }
}

void ShopUI::update(sf::RenderWindow& window)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);

    _item1_button.applyHover(_item1_button.isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y)));
    _item2_button.applyHover(_item2_button.isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y)));
    _item3_button.applyHover(_item3_button.isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y)));
    _item4_button.applyHover(_item4_button.isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y)));
    _buy_button.applyHover(_buy_button.isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y)));
}

void ShopUI::setPosition(const sf::Vector2f& position)
{
    _background_sprite.setPosition(position);
    _title_text.setPosition(position.x + 20.0f, position.y + 20.0f);
    _item1_button.setPosition(sf::Vector2f(position.x + 50.0f, position.y + 80.0f));
    _item2_button.setPosition(sf::Vector2f(position.x + 200.0f, position.y + 80.0f));
    _item3_button.setPosition(sf::Vector2f(position.x + 50.0f, position.y + 200.0f));
    _item4_button.setPosition(sf::Vector2f(position.x + 200.0f, position.y + 200.0f));
    _buy_button.setPosition(sf::Vector2f(position.x + 125.0f, position.y + 320.0f));
}

void ShopUI::openShop()
{
    _is_shop_open = true;
}

void ShopUI::closeShop()
{
    _is_shop_open = false;
}
