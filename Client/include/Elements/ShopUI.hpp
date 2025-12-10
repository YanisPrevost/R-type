/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ShopUI.hpp - version hover/click
*/

#pragma once

#include <SFML/Graphics.hpp>
#if !defined(_WIN32) || !defined(__MINGW64__)
    #include <SFML/Audio.hpp>
    #define AUDIO_ENABLED
#endif
#include <string>
#include "Button.hpp"

class ShopUI {
    private:
        ShopButton _item1_button;
        ShopButton _item2_button;
        ShopButton _item3_button;
        ShopButton _item4_button;
        DynamicButton _equip_button;
        DynamicButton _buy_button;
        sf::Texture _background_texture;
        sf::Sprite _background_sprite;
        sf::Text _title_text;
        sf::Font _font;
        bool _is_shop_open{false};
        bool _is_hovering_shop{false};
    public:
        ShopUI();
        ~ShopUI() = default;

        void render(sf::RenderWindow& window);
        void update(sf::RenderWindow& window);
        void setPosition(const sf::Vector2f& position);
        void openShop();
        void closeShop();
        bool isShopOpen() const { return _is_shop_open; }
        void setHovering(bool hovering) { _is_hovering_shop = hovering; }
        bool isHovering() const { return _is_hovering_shop; }
};