/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ShopUI.cpp - version hover/click
*/

#include "../../../include/Elements/ShopUI.hpp"
#include <iostream>

ShopUI::ShopUI() :
    _buy_button("assets/button/buy.png", "assets/button/buy_hover.png", "Buy"),
    _item1_button("assets/button/item1.png", "assets/button/item1_hover.png", "Item 1"),
    _item2_button("assets/button/item2.png", "assets/button/item2_hover.png", "Item 2"),
    _item3_button("assets/button/item3.png", "assets/button/item3_hover.png", "Item 3"),
    _item4_button("assets/button/item4.png", "assets/button/item4_hover.png", "Item 4")
{
    if (!_background_texture.loadFromFile("assets/background/shop_ui_bg.png"))
        std::cerr << "Erreur: Impossible de charger shop_ui_bg.png" << std::endl;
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

