/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ShopUI.cpp - version hover/click
*/

#include "../../../include/Elements/ShopUI.hpp"
#include <iostream>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

ShopUI::ShopUI()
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

    // 1. Add "Unequip" button (Empty slot)
    auto unequipBtn = std::make_shared<ShopButton>(
        "assets/button/shop/basic.png",
        "assets/button/shop/hovered.png",
        "UnequipButton",
        sf::Vector2f(0,0),
        sf::Vector2f(0,0),
        0 // ID 0 for unequip
    );
    _shop_buttons.push_back(unequipBtn);

    // 2. Scan assets/hats/ for .png files
    std::vector<std::string> hatFiles;
    std::string hatsPath = "assets/hats/";
    if (fs::exists(hatsPath) && fs::is_directory(hatsPath)) {
        for (const auto& entry : fs::directory_iterator(hatsPath)) {
            if (entry.path().extension() == ".png") {
                hatFiles.push_back(entry.path().string());
            }
        }
    }
    // Sort to ensure consistent order
    std::sort(hatFiles.begin(), hatFiles.end());

    // 3. Create buttons for hats
    int id = 1;
    for (const auto& file : hatFiles) {
        auto btn = std::make_shared<ShopButton>(
            "assets/button/shop/basic.png",
            "assets/button/shop/hovered.png",
            "HatButton" + std::to_string(id),
            sf::Vector2f(0,0),
            sf::Vector2f(0,0),
            id
        );
        btn->setItemTexture(file);
        _shop_buttons.push_back(btn);
        id++;

        if (_shop_buttons.size() >= 12) break;
    }

    // Fill remaining slots if less than 12
    while (_shop_buttons.size() < 12) {
         auto btn = std::make_shared<ShopButton>(
            "assets/button/shop/basic.png",
            "assets/button/shop/hovered.png",
            "EmptyButton",
            sf::Vector2f(0,0),
            sf::Vector2f(0,0),
            -1
        );
        _shop_buttons.push_back(btn);
    }
}

void ShopUI::render(sf::RenderWindow& window)
{
    if (_is_shop_open) {
        window.draw(_background_sprite);
        window.draw(_title_text);
        for (auto& btn : _shop_buttons) {
            btn->render(window);
        }
    }
}

void ShopUI::update(sf::RenderWindow& window)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);

    bool anyHovered = false;

    for (auto& btn : _shop_buttons) {
        bool hovered = btn->isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y));
        btn->applyHover(hovered);
        if (hovered) anyHovered = true;
    }

    if (anyHovered) {
        if (!_cursor_hand_active) {
            sf::Cursor cursor;
            if (cursor.loadFromSystem(sf::Cursor::Hand)) {
                window.setMouseCursor(cursor);
                _cursor_hand_active = true;
            }
        }
    } else {
        if (_cursor_hand_active) {
            sf::Cursor cursor;
            if (cursor.loadFromSystem(sf::Cursor::Arrow)) {
                window.setMouseCursor(cursor);
                _cursor_hand_active = false;
            }
        }
    }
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

    float startX = 0.12f;
    float startY = 0.20f;
    float gapX = 0.20f;
    float gapY = 0.18f;

    int col = 0;
    int row = 0;

    for (auto& btn : _shop_buttons) {
        btn->setSize(sf::Vector2f(125.0f, 125.0f));

        btn->setPosition(pctPos(startX + col * gapX, startY + row * gapY));

        col++;
        if (col >= 4) {
            col = 0;
            row++;
        }
    }
}

void ShopUI::openShop()
{
    _is_shop_open = true;
}

void ShopUI::closeShop()
{
    _is_shop_open = false;
}

void ShopUI::handleClick(int x, int y)
{
    if (!_is_shop_open) return;

    for (auto& btn : _shop_buttons) {
        if (btn->isClicked(x, y)) {
            // Unequip all
            for (auto& b : _shop_buttons) {
                b->setIsEquipped(false);
            }
            // Equip this one
            btn->setIsEquipped(true);

            if (btn->getItemID() == 0) {
                _equipped_hat_path = "";
            } else {
                _equipped_hat_path = btn->getItemPath();
            }
            _hat_changed = true;
            return;
        }
    }
}
