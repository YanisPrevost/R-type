/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BaseGame.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "../../External/entt.hpp"
#include <map>
#include <string>
#include <iostream>
#include "BackgroundParallax.hpp"
#include "../../Elements/Button.hpp"
#include <memory>

class BaseGame
{
    protected:
        unsigned int _window_width;
        unsigned int _window_height;

        sf::Font _retro;
        sf::Font _arial;

        float _scroll_offset;
        float _scroll_speed;

        BackgroundParallax _background;

        // Death screen
        bool _is_dead;
        sf::Text _death_text;
        std::unique_ptr<DynamicButton> _leave_button;
        std::unique_ptr<DynamicButton> _watch_button;

        // Game info display
        uint8_t _level_number;
        uint8_t _current_wave;
        uint8_t _total_waves;
        int32_t _enemies_remaining;
        sf::Text _info_text;

    public:
        BaseGame(unsigned int width, unsigned int height);
        virtual ~BaseGame() = default;

        virtual void updatePositions(unsigned int width, unsigned int height);
        virtual void update(float dt) = 0;
        virtual void render(sf::RenderWindow& window) = 0;

        void loadFont();
        void initializeDeathScreen();
        void showDeathScreen();
        void hideDeathScreen();
        bool isDeathScreenVisible() const { return _is_dead; }
        void renderDeathScreen(sf::RenderWindow& window);
        void handleDeathScreenClick(int x, int y, std::function<void()> onLeave, std::function<void()> onWatch);

        // Game info methods
        void updateGameInfo(uint8_t level, uint8_t wave, uint8_t total_waves, int32_t enemies);
        void renderGameInfo(sf::RenderWindow& window);
};
