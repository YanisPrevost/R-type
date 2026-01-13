/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** VisualEffects.cpp
*/

#include "../../include/Utils/VisualEffects.hpp"
#include <iostream>

VisualEffect::VisualEffect(const sf::Texture& texture, int total_frames, int frame_width, int frame_height, float x, float y, float animation_speed, float scale)
    : _current_frame(0)
    , _total_frames(total_frames)
    , _frame_width(frame_width)
    , _frame_height(frame_height)
    , _animation_speed(animation_speed)
    , _finished(false)
    , _position(x, y)
    , _scale(scale)
{
    _sprite.setTexture(texture);
    _sprite.setScale(_scale, _scale);
    int frame_x = _current_frame * _frame_width;
    _sprite.setTextureRect(sf::IntRect(frame_x, 0, _frame_width, _frame_height));
    _sprite.setOrigin(_frame_width / 2.0f, _frame_height / 2.0f);
    _sprite.setPosition(_position);
}

void VisualEffect::update()
{
    if (_finished) return;

    if (_clock.getElapsedTime().asSeconds() >= _animation_speed) {
        _current_frame++;

        if (_current_frame >= _total_frames) {
            _finished = true;
            return;
        }
        int frame_x = _current_frame * _frame_width;
        _sprite.setTextureRect(sf::IntRect(frame_x, 0, _frame_width, _frame_height));
        _clock.restart();
    }
}

void VisualEffect::render(sf::RenderWindow& window)
{
    if (!_finished) {
        window.draw(_sprite);
    }
}

NukeExplosionEffect::NukeExplosionEffect(const sf::Texture& texture, float window_width, float window_height)
    : VisualEffect(texture, 8, 48, 63, window_width / 2.0f + 200.0f, window_height / 2.0f, 0.15f, 8.0f)
{
}

BossExplosionEffect::BossExplosionEffect(const sf::Texture& texture, float x, float y) : VisualEffect(texture, 6, 32, 32, x, y, 0.1f, 8.0f)
{
}

VisualEffectsManager::VisualEffectsManager()
{
    loadTextures();
}

void VisualEffectsManager::loadTextures()
{
    if (!_nuke_texture.loadFromFile("assets/Decor/Nuclear_explosion.png")) {
        std::cerr << "[ERROR] Impossible de charger assets/Decor/Nuclear_explosion.png" << std::endl;
    }
    if (!_boss_explosion_texture.loadFromFile("assets/Decor/Bosses_explosion.png")) {
        std::cerr << "[ERROR] Impossible de charger assets/Decor/Bosses_explosion.png" << std::endl;
    }
}

void VisualEffectsManager::addNukeExplosion(float window_width, float window_height)
{
    _effects.push_back(std::make_unique<NukeExplosionEffect>(_nuke_texture, window_width, window_height));
}

void VisualEffectsManager::addBossExplosion(float x, float y)
{
    _effects.push_back(std::make_unique<BossExplosionEffect>(_boss_explosion_texture, x, y));
}

void VisualEffectsManager::update()
{
    for (auto& effect : _effects) {
        effect->update();
    }

    _effects.erase(
        std::remove_if(_effects.begin(), _effects.end(),
            [](const std::unique_ptr<VisualEffect>& effect) {
                return effect->isFinished();
            }),
        _effects.end()
    );
}

void VisualEffectsManager::render(sf::RenderWindow& window)
{
    for (auto& effect : _effects) {
        effect->render(window);
    }
}

void VisualEffectsManager::clear()
{
    _effects.clear();
}
