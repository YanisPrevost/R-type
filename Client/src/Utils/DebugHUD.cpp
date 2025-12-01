/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** DebugHUD.cpp - HUD pour afficher les stats de debug (FPS, Ping, Packet Loss)
*/

#include "../../include/Utils/DebugHUD.hpp"
#include <iostream>

DebugHUD::DebugHUD() : _is_visible(true)
{
    if (!_font.loadFromFile("assets/font/retro_gaming.ttf")) {
        std::cerr << "Erreur: Impossible de charger retro_gaming.ttf pour DebugHUD" << std::endl;
    }

    _debug_text.setFont(_font);
    _debug_text.setCharacterSize(20);
    _debug_text.setFillColor(sf::Color::White);
    _debug_text.setOutlineColor(sf::Color::Black);
    _debug_text.setOutlineThickness(1);
    _debug_text.setPosition(10.0f, 10.0f);
}

void DebugHUD::setPosition(float x, float y)
{
    _debug_text.setPosition(x, y);
}

void DebugHUD::setCharacterSize(unsigned int size)
{
    _debug_text.setCharacterSize(size);
}

void DebugHUD::update(float fps, float packet_loss, float ping)
{
    std::string debug_str = "FPS: " + std::to_string(static_cast<int>(fps)) +
        "\nPacket Loss: " + std::to_string(static_cast<int>(packet_loss)) + "%" +
        "\nPing: " + std::to_string(static_cast<int>(ping)) + "ms";
    _debug_text.setString(debug_str);
}

void DebugHUD::render(sf::RenderWindow& window)
{
    if (_is_visible) {
        window.draw(_debug_text);
    }
}
