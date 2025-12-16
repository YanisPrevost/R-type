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
#include <vector>
#include <memory>
#include "Button.hpp"

class ShopUI {
    private:
        std::vector<std::shared_ptr<ShopButton>> _shop_buttons;
        sf::Texture _background_texture;
        sf::Sprite _background_sprite;
        sf::Text _title_text;
        sf::Font _font;
        bool _is_shop_open{false};
        bool _is_hovering_shop{false};
        bool _cursor_hand_active{false};
        std::string _equipped_hat_path;
        bool _hat_changed{false};

    public:
        ShopUI();
        ~ShopUI() = default;

        void render(sf::RenderWindow& window);
        void update(sf::RenderWindow& window);
        void handleClick(int x, int y);
        void setPosition(const sf::Vector2f& position);
        void openShop();
        void closeShop();
        bool isShopOpen() const { return _is_shop_open; }
        void setHovering(bool hovering) { _is_hovering_shop = hovering; }
        bool isHovering() const { return _is_hovering_shop; }
        std::string getEquippedHatPath() const { return _equipped_hat_path; }
        bool hasHatChanged() { bool tmp = _hat_changed; _hat_changed = false; return tmp; }
};
