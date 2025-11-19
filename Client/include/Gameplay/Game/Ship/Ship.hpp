/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Ship.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Ship {
    private:
        int _client_id;
        float _x;
        float _y;
        const sf::Texture* _texture;
        sf::Sprite _sprite;
        sf::IntRect _texture_rect;
        float _scale;

        // Animation
        sf::Clock _animation_clock;
        int _current_frame;
        int _total_frames;
        float _animation_speed;
        int _color_offset_y;

        void updateSpritePosition();
        void updateAnimation();
        int getColorOffsetFromId(int client_id) const;

    public:
        Ship();
        Ship(int client_id, float x, float y);
        Ship(const Ship& other);
        Ship& operator=(const Ship& other);
        ~Ship();

        // Getters
        int getClientId() const;
        float getX() const;
        float getY() const;
        const sf::Sprite& getSprite() const;

        // Setters
        void setPosition(float x, float y);
        void setClientId(int client_id);
        void setScale(float scale);
        void setTextureRect(const sf::IntRect& rect);
        void setColor(int client_id);

        void setTexture(const sf::Texture& texture);
        void setupSprite(const sf::Texture& texture, float scale = 2.0f);

        void update();

        void render(sf::RenderWindow& window);
};
