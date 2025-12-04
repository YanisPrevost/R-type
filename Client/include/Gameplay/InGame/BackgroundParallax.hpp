/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BackgroundParallax.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <memory>

class ParallaxLayer {
    public:
        ParallaxLayer();
        ~ParallaxLayer() = default;

        bool load(const std::string& path, float windowWidth, float windowHeight);
        void setSpeed(float speed);

        void update(float dt);
        void render(sf::RenderWindow& window);

    private:
        sf::Texture _texture;
        sf::Sprite _sprite1;
        sf::Sprite _sprite2;

        float _speed = 0.f;
        float _windowWidth = 0;
        float _windowHeight = 0;

        void adjustScale();
};

class BackgroundParallax {
    public:
        BackgroundParallax() = default;
        ~BackgroundParallax() = default;

        bool load(const std::vector<std::string>& paths, float windowWidth, float windowHeight);
        void setLayerSpeed(std::size_t index, float speed);

        void update();
        void render(sf::RenderWindow& window);

    private:
        std::vector<std::unique_ptr<ParallaxLayer>> _layers;
        sf::Clock _clock;
};
