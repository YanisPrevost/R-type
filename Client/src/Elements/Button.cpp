/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Button.cpp - version hover/click
*/

#include "../../../include/Elements/Button.hpp"
#include <iostream>

Button::Button(const std::string& textureFile,
    const std::string& hoverTextureFile,
    const std::string& buttonName,
    const sf::Vector2f& position,
    const sf::Vector2f& size,
    const std::string& clickSoundFile,
    const std::string& hoverSoundFile)
    : _position(position), _size(size), _name(buttonName)
{
    if (!_texture.loadFromFile(textureFile)) {
        std::cerr << "Erreur: impossible de charger " << textureFile << std::endl;
        exit(84);
    }
    _sprite.setTexture(_texture);
    _sprite.setPosition(_position);
    if (!hoverTextureFile.empty()) {
        if (!_hover_texture.loadFromFile(hoverTextureFile)) {
            std::cerr << "Erreur: impossible de charger hover " << hoverTextureFile << std::endl;
        }
    }
    if (_size.x > 0 && _size.y > 0) {
        _sprite.setScale(_size.x / _texture.getSize().x, _size.y / _texture.getSize().y);
    }
#ifdef AUDIO_ENABLED
    if (!clickSoundFile.empty()) {
        if (!_click_buffer.loadFromFile(clickSoundFile)) {
            std::cerr << "Erreur: impossible de charger click sound " << clickSoundFile << std::endl;
        }
        _click_sound.setBuffer(_click_buffer);
    }
    if (!hoverSoundFile.empty()) {
        if (!_hover_buffer.loadFromFile(hoverSoundFile)) {
            std::cerr << "Erreur: impossible de charger hover sound " << hoverSoundFile << std::endl;
        }
        _hover_sound.setBuffer(_hover_buffer);
    }
#endif
}

void Button::render(sf::RenderWindow& window)
{
    if (_is_visible) {
        window.draw(_sprite);
    }
}

bool Button::isClicked(int x, int y)
{
    if (_is_visible && isHovered(x, y)) {
#ifdef AUDIO_ENABLED
        _click_sound.play();
#endif
    }
    if (!_is_visible) {
        return false;
    }
    return _sprite.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y));
}

bool Button::isHovered(int x, int y)
{
    return _is_visible && _sprite.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y));
}

void Button::applyHover(bool hover)
{
    if (hover) {
        if (!_is_hovered && _hover_texture.getSize().x > 0) {
#ifdef AUDIO_ENABLED
            _hover_sound.play();
#endif
        }
        _is_hovered = true;
        _sprite.setTexture(_hover_texture);
    } else {
        _is_hovered = false;
        _sprite.setTexture(_texture);
    }
}

void Button::setPosition(const sf::Vector2f& position)
{
    _position = position;
    _sprite.setPosition(_position);
}

void Button::setSize(const sf::Vector2f& size)
{
    _size = size;
    if (_size.x > 0 && _size.y > 0) {
        if (_texture.getSize().x > 0 && _texture.getSize().y > 0) {
            _sprite.setScale(_size.x / _texture.getSize().x, _size.y / _texture.getSize().y);
        }
    }
}

void Button::setTexture(const sf::Texture& texture)
{
    _texture = texture;
    _sprite.setTexture(_texture);
}

void Button::changehooverTexture(const sf::Texture& hoverTexture)
{
    _hover_texture = hoverTexture;
}

DynamicButton::DynamicButton(const std::string& textureFile,
    const std::string& hoverTextureFile,
    const std::string& buttonName,
    const sf::Vector2f& position,
    const sf::Vector2f& size,
    const sf::Font& font,
    const std::string& displayedText,
    unsigned int charSize,
    const sf::Color& textColor,
    const std::string& clickSoundFile,
    const std::string& hoverSoundFile)
    : Button(textureFile, hoverTextureFile, buttonName, position, size, clickSoundFile, hoverSoundFile),
      _font(font),
      _textColor(textColor)
{
    _text.setFont(_font);
    _text.setString(displayedText);
    _text.setFillColor(_textColor);
    _text.setCharacterSize(charSize);

    centerText();
}

void DynamicButton::setText(const std::string& newText) {
    _text.setString(newText);
    centerText();
}

void DynamicButton::setTextColor(const sf::Color& color) {
    _textColor = color;
    _text.setFillColor(_textColor);
}

void DynamicButton::setCharacterSize(unsigned int size) {
    _text.setCharacterSize(size);
    centerText();
}

void DynamicButton::setFont(const sf::Font& font) {
    _font = font;
    _text.setFont(_font);
    centerText();
}

void DynamicButton::render(sf::RenderWindow& window) {
    Button::render(window);
    window.draw(_text);
}

void DynamicButton::centerText() {
    const sf::Sprite& sprite = getSprite();
    sf::FloatRect spriteBounds = sprite.getGlobalBounds();
    sf::FloatRect textBounds = _text.getLocalBounds();

    _text.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
    _text.setPosition(spriteBounds.left + spriteBounds.width / 2.f, spriteBounds.top + spriteBounds.height / 2.f);
}

void DynamicButton::applyHover(bool hover) {
    Button::applyHover(hover);

    if (hover) {
        _text.setScale(_hoverScale, _hoverScale);
    } else {
        _text.setScale(_defaultScale, _defaultScale);
    }

    centerText();
}

ShopButton::ShopButton(const std::string& textureFile,
    const std::string& hoverTextureFile,
    const std::string& buttonName,
    const sf::Vector2f& position,
    const sf::Vector2f& size,
    int item_id,
    const std::string& clickSoundFile,
    const std::string& hoverSoundFile)
    : Button(textureFile, hoverTextureFile, buttonName, position, size, clickSoundFile, hoverSoundFile),
      _item_id(item_id)
{
    if (!_equiped_texture.loadFromFile("assets/button/shop/equiped.png")) {
        std::cerr << "Erreur: impossible de charger assets/button/shop/equiped.png" << std::endl;
    }
}

void ShopButton::setSpriteItemPosition()
{
    if (_item_texture.getSize().x == 0 || _item_texture.getSize().y == 0) return;

    sf::FloatRect buttonBounds = getSprite().getGlobalBounds();
    sf::FloatRect itemBounds = _item_sprite.getLocalBounds();

    if (itemBounds.width == 0 || itemBounds.height == 0) return;

    float scaleX = (buttonBounds.width * 0.6f) / itemBounds.width;
    float scaleY = (buttonBounds.height * 0.6f) / itemBounds.height;
    float scale = std::min(scaleX, scaleY);
    _item_sprite.setScale(scale, scale);

    // Center the item sprite inside the button
    float itemWidth = itemBounds.width * scale;
    float itemHeight = itemBounds.height * scale;
    float centerX = buttonBounds.left + (buttonBounds.width - itemWidth) / 2.0f;
    float centerY = buttonBounds.top + (buttonBounds.height - itemHeight) / 2.0f;

    _item_sprite.setPosition(centerX, centerY);
}

void ShopButton::render(sf::RenderWindow& window)
{
    auto pos_mouse = sf::Mouse::getPosition(window);
    auto mouse_world_pos = window.mapPixelToCoords(pos_mouse);
    bool hovered = isHovered(static_cast<int>(mouse_world_pos.x), static_cast<int>(mouse_world_pos.y));

    if (isEquipped) {
        getSprite().setTexture(_equiped_texture);
    } else {
        applyHover(hovered);
    }

    setSpriteItemPosition();
    Button::render(window);
    if (_item_texture.getSize().x > 0) {
        window.draw(_item_sprite);
    }
}

void ShopButton::setItemTexture(const std::string& path)
{
    _item_path = path;
    if (!_item_texture.loadFromFile(path)) {
        std::cerr << "Failed to load item texture: " << path << std::endl;
        return;
    }
    _item_sprite.setTexture(_item_texture);
}
