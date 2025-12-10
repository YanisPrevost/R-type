/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BaseGame.cpp
*/

#include "../../../include/Gameplay/InGame/BaseGame.hpp"

BaseGame::BaseGame(unsigned int width, unsigned int height) : _window_width(width), _window_height(height), _is_dead(false)
{
    loadFont();
    _background.load({
        "assets/sprite_sheet/layer1.png",
        "assets/sprite_sheet/layer2.png",
    }, static_cast<float>(width), static_cast<float>(height));
    _background.setLayerSpeed(0, 100);
    _background.setLayerSpeed(1, 200);
    initializeDeathScreen();
}

void BaseGame::loadFont()
{
    if (!_retro.loadFromFile("assets/font/retro_gaming.ttf")) {
        std::cerr << "[ERROR] Impossible de charger assets/font/retro_gaming.ttf" << std::endl;
    }
    if (!_arial.loadFromFile("assets/font/arial.ttf")) {
        std::cerr << "[ERROR] Impossible de charger assets/font/arial.ttf" << std::endl;
    }
}

void BaseGame::initializeDeathScreen()
{
    _death_text.setFont(_retro);
    _death_text.setString("YOU ARE DEAD");
    _death_text.setCharacterSize(80);
    _death_text.setFillColor(sf::Color::Red);
    _death_text.setOutlineColor(sf::Color::Black);
    _death_text.setOutlineThickness(3);

    sf::FloatRect textBounds = _death_text.getLocalBounds();
    _death_text.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
    _death_text.setPosition(_window_width / 2.0f, _window_height / 2.0f - 100);

    _leave_button = std::make_unique<DynamicButton>(
        "assets/button/blank_button.png",
        "assets/button/blank_button_hover.png",
        "leave_button",
        sf::Vector2f(_window_width / 2.0f - 150, _window_height / 2.0f + 50),
        sf::Vector2f(120, 50),
        _retro,
        "Leave",
        24,
        sf::Color::White
    );
    _watch_button = std::make_unique<DynamicButton>(
        "assets/button/blank_button.png",
        "assets/button/blank_button_hover.png",
        "watch_button",
        sf::Vector2f(_window_width / 2.0f + 30, _window_height / 2.0f + 50),
        sf::Vector2f(120, 50),
        _retro,
        "Watch",
        24,
        sf::Color::White
    );
}

void BaseGame::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;
}

void BaseGame::showDeathScreen()
{
    _is_dead = true;
}

void BaseGame::hideDeathScreen()
{
    _is_dead = false;
}

void BaseGame::renderDeathScreen(sf::RenderWindow& window)
{
    if (!_is_dead)
        return;
    sf::View originalView = window.getView();
    sf::View uiView(sf::FloatRect(0, 0, 1920, 1080));

    auto pos_mouse = sf::Mouse::getPosition(window);
    auto mouse_world_pos = window.mapPixelToCoords(pos_mouse);

    window.setView(uiView);
    sf::RectangleShape overlay(sf::Vector2f(1920, 1080));
    overlay.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(overlay);
    window.draw(_death_text);
    if (_leave_button) {
        _leave_button->applyHover(_leave_button->isHovered(static_cast<int>(mouse_world_pos.x), static_cast<int>(mouse_world_pos.y)));
        _leave_button->render(window);
    }
    if (_watch_button) {
        _watch_button->applyHover(_watch_button->isHovered(static_cast<int>(mouse_world_pos.x), static_cast<int>(mouse_world_pos.y)));
        _watch_button->render(window);
    }
    window.setView(originalView);
}

void BaseGame::handleDeathScreenClick(int x, int y, std::function<void()> onLeave, std::function<void()> onWatch)
{
    if (!_is_dead) return;

    if (_leave_button && _leave_button->isClicked(x, y)) {
        if (onLeave)
            onLeave();
    }
    if (_watch_button && _watch_button->isClicked(x, y)) {
        if (onWatch)
            onWatch();
    }
}