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

        virtual ~Button() = default;

        virtual void render(sf::RenderWindow& window);
        bool isClicked(int x, int y);
        bool isHovered(int x, int y);

        virtual void applyHover(bool hover);

        void setPosition(const sf::Vector2f& position);
        void setTexture(const sf::Texture& texture);
        void setSize(const sf::Vector2f& size);
        void setVisible(bool visible) { _is_visible = visible; }
        void changehooverTexture(const sf::Texture& hoverTexture);

        std::string getName() const { return _name; }
        sf::Sprite& getSprite() { return _sprite; }
};

class DynamicButton : public Button {
    private:
        sf::Text _text;
        sf::Font _font;
        sf::Color _textColor;

        float _defaultScale = 1.f;
        float _hoverScale = 1.05f;

        void centerText();

    public:
        DynamicButton(const std::string& textureFile = "assets/button/blank_button.png",
            const std::string& hoverTextureFile = "assets/button/blank_button_hover.png",
            const std::string& buttonName = "DynamicButton",
            const sf::Vector2f& position = sf::Vector2f(0,0),
            const sf::Vector2f& size = sf::Vector2f(0,0),
            const sf::Font& font = sf::Font(),
            const std::string& displayedText = "",
            unsigned int charSize = 24,
            const sf::Color& textColor = sf::Color::White,
            const std::string& clickSoundFile = "assets/sound/button_click.ogg",
            const std::string& hoverSoundFile = "assets/sound/button_hover.ogg");

        void setText(const std::string& newText);
        void setTextColor(const sf::Color& color);
        void setCharacterSize(unsigned int size);
        void setFont(const sf::Font& font);

        void render(sf::RenderWindow& window) override;
        void applyHover(bool hover) override;
};

class ShopButton : public Button {
    private:
        int _item_id;
        bool isSelected{false};
        bool isEquipped{false};
        sf::Sprite _item_sprite;
        sf::Texture _item_texture;
    public:
        ShopButton(const std::string& textureFile = "assets/button/shop_item.png",
            const std::string& hoverTextureFile = "assets/button/shop_item_hover.png",
            const std::string& buttonName = "ShopButton",
            const sf::Vector2f& position = sf::Vector2f(0,0),
            const sf::Vector2f& size = sf::Vector2f(0,0),
            int item_id = -1,
            const std::string& clickSoundFile = "assets/sound/button_click.ogg",
            const std::string& hoverSoundFile = "assets/sound/button_hover.ogg");

        int getItemID() const { return _item_id; }
        bool getIsSelected() const { return isSelected; }
        void setIsSelected(bool selected) { isSelected = selected; }
        bool getIsEquipped() const { return isEquipped; }
        void setIsEquipped(bool equipped) { isEquipped = equipped; }
        void render(sf::RenderWindow& window) override;
        void setSpriteItemPosition();
        void setItemTexture(const std::string& path);
};
