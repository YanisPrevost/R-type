/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Button.hpp - version hover/click
*/

#pragma once

#include <SFML/Graphics.hpp>
#if !defined(_WIN32) || !defined(__MINGW64__)
    #include <SFML/Audio.hpp>
    #define AUDIO_ENABLED
#endif
#include <string>

class Button {
    private:
        sf::Texture _texture;
        sf::Texture _hover_texture;
        sf::Sprite _sprite;
        sf::Vector2f _position;
        sf::Vector2f _size;
        std::string _name;
#ifdef AUDIO_ENABLED
        sf::Sound _click_sound;
        sf::Sound _hover_sound;
        sf::SoundBuffer _click_buffer;
        sf::SoundBuffer _hover_buffer;
#endif
        bool _is_hovered{false};
        bool _is_visible{true};

    public:
        Button(const std::string& textureFile = "assets/button/play.png",
            const std::string& hoverTextureFile = "",
            const std::string& buttonName = "Button",
            const sf::Vector2f& position = sf::Vector2f(0,0),
            const sf::Vector2f& size = sf::Vector2f(0,0),
            const std::string& clickSoundFile = "assets/sound/button_click.ogg",
            const std::string& hoverSoundFile = "assets/sound/button_hover.ogg");

        ~Button() = default;

        void render(sf::RenderWindow& window);
        bool isClicked(int x, int y);
        bool isHovered(int x, int y);

        void applyHover(bool hover);

        void setPosition(const sf::Vector2f& position);
        void setTexture(const sf::Texture& texture);
        void setSize(const sf::Vector2f& size);
        void setVisible(bool visible) { _is_visible = visible; }
        void changehooverTexture(const sf::Texture& hoverTexture);

        std::string getName() const { return _name; }
};
