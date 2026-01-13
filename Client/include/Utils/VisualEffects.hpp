/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** VisualEffects.hpp - Système d'effets visuels (explosions, etc.)
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class VisualEffect {
    protected:
        sf::Sprite _sprite;
        sf::Clock _clock;
        int _current_frame;
        int _total_frames;
        int _frame_width;
        int _frame_height;
        float _animation_speed;
        bool _finished;
        sf::Vector2f _position;
        float _scale;

    public:
        VisualEffect(const sf::Texture& texture, int total_frames, int frame_width, int frame_height, float x, float y, float animation_speed = 0.1f, float scale = 1.0f);
        virtual ~VisualEffect() = default;
        virtual void update();
        virtual void render(sf::RenderWindow& window);
        bool isFinished() const { return _finished; }
};

class NukeExplosionEffect : public VisualEffect {
    public:
        NukeExplosionEffect(const sf::Texture& texture, float window_width, float window_height);
};

class BossExplosionEffect : public VisualEffect {
    public:
        BossExplosionEffect(const sf::Texture& texture, float x, float y);
};

class VisualEffectsManager {
    private:
        std::vector<std::unique_ptr<VisualEffect>> _effects;
        sf::Texture _nuke_texture;
        sf::Texture _boss_explosion_texture;

    public:
        VisualEffectsManager();
        ~VisualEffectsManager() = default;

        void loadTextures();
        void addNukeExplosion(float window_width, float window_height);
        void addBossExplosion(float x, float y);
        void update();
        void render(sf::RenderWindow& window);
        void clear();
};
