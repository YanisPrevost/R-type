/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BackgroundParallax.cpp
*/

#include "../../../include/Gameplay/InGame/BackgroundParallax.hpp"
#include <iostream>

//
// -------------------- ParallaxLayer --------------------
//

ParallaxLayer::ParallaxLayer()
{
}

bool ParallaxLayer::load(const std::string& path, float windowWidth, float windowHeight)
{
    _windowWidth = windowWidth;
    _windowHeight = windowHeight;

    if (!_texture.loadFromFile(path)) {
        std::cerr << "Error: cannot load background layer: " << path << std::endl;
        return false;
    }

    _texture.setRepeated(false);

    _sprite1.setTexture(_texture);
    _sprite2.setTexture(_texture);

    // Positionnement initial
    _sprite1.setPosition(0.f, 0.f);
    _sprite2.setPosition(static_cast<float>(_texture.getSize().x), 0.f);

    // adjustScale();
    return true;
}

void ParallaxLayer::adjustScale()
{
    const float texW = static_cast<float>(_texture.getSize().x);
    const float texH = static_cast<float>(_texture.getSize().y);

    if (texW == 0 || texH == 0)
        return;

    float scaleX = _windowWidth / texW;
    float scaleY = _windowHeight / texH;

    _sprite1.setScale(scaleX, scaleY);
    _sprite2.setScale(scaleX, scaleY);
}

void ParallaxLayer::setSpeed(float speed)
{
    _speed = speed;
}

void ParallaxLayer::update(float dt)
{
    float move = _speed * dt;

    _sprite1.move(-move, 0.f);
    _sprite2.move(-move, 0.f);

    // repositionnement pour un scrolling infini fluide
    if (_sprite1.getPosition().x + _texture.getSize().x * _sprite1.getScale().x <= 0)
        _sprite1.setPosition(_sprite2.getPosition().x + _texture.getSize().x * _sprite2.getScale().x, 0);

    if (_sprite2.getPosition().x + _texture.getSize().x * _sprite2.getScale().x <= 0)
        _sprite2.setPosition(_sprite1.getPosition().x + _texture.getSize().x * _sprite1.getScale().x, 0);
}

void ParallaxLayer::render(sf::RenderWindow& window)
{
    window.draw(_sprite1);
    window.draw(_sprite2);
}

//
// -------------------- BackgroundParallax --------------------
//

bool BackgroundParallax::load(const std::vector<std::string>& paths, float windowWidth, float windowHeight)
{
    for (const auto& p : paths) {
        auto layer = std::make_unique<ParallaxLayer>();
        if (!layer->load(p, windowWidth, windowHeight))
            return false;
        _layers.push_back(std::move(layer));
    }
    return true;
}

void BackgroundParallax::setLayerSpeed(std::size_t index, float speed)
{
    if (index >= _layers.size())
        return;

    _layers[index]->setSpeed(speed);
}

void BackgroundParallax::update()
{
    float dt = _clock.restart().asSeconds();

    for (auto& layer : _layers) {
        layer->update(dt);
    }
}

void BackgroundParallax::render(sf::RenderWindow& window)
{
    for (auto& layer : _layers) {
        layer->render(window);
    }
}
