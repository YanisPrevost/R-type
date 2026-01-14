/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** CooldownDisplay.cpp - Display weapon cooldowns
*/

#include "../../include/Utils/CooldownDisplay.hpp"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <iostream>

CooldownDisplay::CooldownDisplay() : _visible(true)
{
    initializeCooldowns();
}

void CooldownDisplay::loadFont(const std::string& font_path)
{
    if (_font.loadFromFile(font_path)) {
        _text.setFont(_font);
        _text.setCharacterSize(24);
        _text.setFillColor(sf::Color::White);
        _text.setOutlineColor(sf::Color::Black);
        _text.setOutlineThickness(2.0f);
        _text.setString("Missile: 0.0s  |  IonicShoot: 0.0s  |  Lazer: 0.0s  |  ChargedLaser: 0.0s");
    } else {
        std::cout << "[ERROR] Failed to load cooldown font: " << font_path << std::endl;
    }
}

void CooldownDisplay::initializeCooldowns()
{
    _cooldowns[2] = 1.0f;
    _cooldowns[3] = 4.0f;
    _cooldowns[5] = 6.7f;
    _cooldowns[7] = 9.0f;
    _last_shoot_times[2] = -999.0f;
    _last_shoot_times[3] = -999.0f;
    _last_shoot_times[5] = -999.0f;
    _last_shoot_times[7] = -999.0f;
}

void CooldownDisplay::notifyShoot(int weapon_type)
{
    float current_time = _clock.getElapsedTime().asSeconds();

    float current_cd = getRemainingCooldown(weapon_type, current_time);
    if (current_cd > 0.1f) {
        return;
    }
    _last_shoot_times[weapon_type] = current_time;
}

float CooldownDisplay::getRemainingCooldown(int weapon_type, float current_time)
{
    float time_since_last = current_time - _last_shoot_times[weapon_type];
    float remaining = _cooldowns[weapon_type] - time_since_last;
    return std::max(0.0f, remaining);
}

void CooldownDisplay::update(float deltaTime)
{
    (void)deltaTime;
    float current_time = _clock.getElapsedTime().asSeconds();

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1);

    float rocket_cd = getRemainingCooldown(2, current_time);
    float heavy_cd = getRemainingCooldown(3, current_time);
    float laser_cd = getRemainingCooldown(5, current_time);
    float charged_cd = getRemainingCooldown(7, current_time);

    oss << "Missile: " << rocket_cd << "s  |  IonicShoot: " << heavy_cd << "s  |  Lazer: " << laser_cd << "s  |  ChargedLaser: " << charged_cd << "s";
    std::string new_text = oss.str();
    _text.setString(new_text);
}

void CooldownDisplay::toggleVisibility()
{
    _visible = !_visible;
}

void CooldownDisplay::render(sf::RenderWindow& window)
{
    if (!_visible) {
        return;
    }
    sf::FloatRect text_bounds = _text.getLocalBounds();
    float x_pos = (1920.0f - text_bounds.width) / 2.0f - text_bounds.left;
    float y_pos = 1080.0f - 100.0f;

    sf::RectangleShape bg(sf::Vector2f(text_bounds.width + 20, text_bounds.height + 20));
    bg.setPosition(x_pos - 10.0f, y_pos - 5.0f);
    bg.setFillColor(sf::Color(0, 0, 0, 150));
    window.draw(bg);
    _text.setPosition(x_pos, y_pos);
    window.draw(_text);
}
