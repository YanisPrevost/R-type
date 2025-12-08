/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** HomeMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "BaseMenu.hpp"
#include <string>
#include <vector>

struct AnimatedSpaceship {
    sf::Sprite sprite;
    float speed;
    int spriteIndex;
    sf::Clock animationClock;
    float animationSpeed;
};

class HomeMenu : public BaseMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;

        sf::Text _title_text;

        Button _play_button;
        Button _settings_button;
        Button _quit_button;
        Button _volume_up_button;
        Button _volume_down_button;

        sf::Texture _spaceships_texture;
        std::vector<AnimatedSpaceship> _spaceships;
        sf::Clock _spawn_clock;

        void initSpaceships();
        void updateSpaceships(float deltaTime);
        void spawnSpaceship();

    public:
        HomeMenu(unsigned int width, unsigned int height);
        ~HomeMenu() override;

        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void render(sf::RenderWindow& window) override;
        void update(float deltaTime);
        int handleClick(int x, int y);
        bool handleHover(int x, int y);
};
