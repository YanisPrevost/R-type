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
        uint32_t _elapsed_time;
        int32_t _enemies_killed;
        int32_t _boss_stage;
        sf::Text _info_text;
        // Difficulty stars
        sf::Texture _star_texture;
        int _player_count;
        std::vector<sf::Sprite> _star_sprites;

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
        void updateGameInfo(uint32_t elapsed_time, int32_t enemies_killed);
        void incrementBossStage() { _boss_stage++; }
        void renderGameInfo(sf::RenderWindow& window);
        // Difficulty stars
        void setPlayerCount(int player_count);
        void initStars();
        void renderDifficultyStars(sf::RenderWindow& window);
};
