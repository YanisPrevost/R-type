/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** DebugHUD.hpp - HUD pour afficher les stats de debug (FPS, Ping, Packet Loss)
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class DebugHUD {
    private:
        sf::Font _font;
        sf::Text _debug_text;
        bool _is_visible;

    public:
        DebugHUD();
        ~DebugHUD() = default;

        void setPosition(float x, float y);
        void setCharacterSize(unsigned int size);
        void setVisible(bool visible) { _is_visible = visible; }
        bool isVisible() const { return _is_visible; }
        void update(float fps, float packet_loss, float ping);
        void render(sf::RenderWindow& window);
};
