/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** CooldownDisplay.hpp - Display weapon cooldowns
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <map>

class CooldownDisplay {
    public:
        CooldownDisplay();
        ~CooldownDisplay() = default;

        void loadFont(const std::string& font_path);
        void update(float deltaTime);
        void render(sf::RenderWindow& window);
        void notifyShoot(int weapon_type);
        void toggleVisibility();

    private:
        sf::Font _font;
        sf::Text _text;
        sf::Clock _clock;
        bool _visible;
        std::map<int, float> _last_shoot_times;
        std::map<int, float> _cooldowns;

        void initializeCooldowns();
        float getRemainingCooldown(int weapon_type, float current_time);
};
