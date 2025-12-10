/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ShopUI.cpp - version hover/click
*/

#include "../../../include/Elements/ShopUI.hpp"
#include <iostream>

ShopUI::ShopUI() :
    _item1_button("assets/button/shop/basic.png",
        "assets/button/shop/selected.png",
        "ShopButton1",
        sf::Vector2f(0,0),
        sf::Vector2f(0,0),
        1),
    _item2_button("assets/button/shop/basic.png",
        "assets/button/shop/selected.png",
        "ShopButton2",
        sf::Vector2f(0,0),
        sf::Vector2f(0,0),
        1),
    _item3_button("assets/button/shop/basic.png",
        "assets/button/shop/selected.png",
        "ShopButton3",
        sf::Vector2f(0,0),
        sf::Vector2f(0,0),
        1),
    _item4_button("assets/button/shop/basic.png",
        "assets/button/shop/selected.png",
        "ShopButton4",
        sf::Vector2f(0,0),
        sf::Vector2f(0,0),
        1),
    _equip_button(),
    _buy_button()
{
    if (!_background_texture.loadFromFile("assets/background/shop_bg.png"))
        std::cerr << "Erreur: Impossible de charger shop_background.png" << std::endl;
    _background_sprite.setTexture(_background_texture);

    if (!_font.loadFromFile("assets/font/retro_gaming.ttf"))
        std::cerr << "Erreur: Impossible de charger retro_gaming.ttf" << std::endl;

    _title_text.setFont(_font);
    _title_text.setString("Shop");
    _title_text.setCharacterSize(24);
    _title_text.setFillColor(sf::Color::White);
    _title_text.setOutlineColor(sf::Color::Black);
    _title_text.setOutlineThickness(2);

    _equip_button.setFont(_font);
    _buy_button.setFont(_font);

    _equip_button.setText("Equip");
    _buy_button.setText("Buy");

    _equip_button.setSize(sf::Vector2f(150.0f, 40.0f));
    _buy_button.setSize(sf::Vector2f(150.0f, 40.0f));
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
        _equip_button.render(window);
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
    _equip_button.applyHover(_equip_button.isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y)));
}

void ShopUI::setPosition(const sf::Vector2f& position)
{
    _background_sprite.setPosition(position);
    sf::FloatRect bgBounds = _background_sprite.getGlobalBounds();
    float bw = bgBounds.width;
    float bh = bgBounds.height;

    auto pctPos = [&](float px, float py) -> sf::Vector2f {
        return sf::Vector2f(position.x + bw * px, position.y + bh * py);
    };

    _title_text.setPosition(pctPos(0.05f, 0.06f));
    _item1_button.setPosition(pctPos(0.12f, 0.20f));
    _item2_button.setPosition(pctPos(0.50f, 0.20f));
    _item3_button.setPosition(pctPos(0.12f, 0.55f));
    _item4_button.setPosition(pctPos(0.50f, 0.55f));
    _buy_button.setPosition(pctPos(0.35f, 0.88f));
    _equip_button.setPosition(pctPos(0.5f, 0.88f));
}

void ShopUI::openShop()
{
    _is_shop_open = true;
}

void ShopUI::closeShop()
{
    _is_shop_open = false;
}
