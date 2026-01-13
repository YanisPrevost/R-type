/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** SoundManager.hpp - Manager pour gérer les sons du jeu
*/

#pragma once

#include <SFML/Audio.hpp>
#include <string>

class SoundManager {
    private:
        sf::SoundBuffer _menu_select_buffer;
        sf::SoundBuffer _menu_hover_buffer;
        sf::Sound _menu_select_sound;
        sf::Sound _menu_hover_sound;
        sf::SoundBuffer _shoot_buffer;
        sf::Sound _shoot_sound;
        sf::SoundBuffer _explosion_buffer;
        sf::Sound _explosion_sound;
        sf::SoundBuffer _missile_buffer;
        sf::Sound _missile_sound;
        sf::SoundBuffer _laser_buffer;
        sf::Sound _laser_sound;
        float _volume;
    
    public:
        SoundManager(float volume = 10.0f);
        ~SoundManager() = default;
        void playMenuSelectSound();
        void playMenuHoverSound();
        void playShootSound();
        void playExplosionSound();
        void playMissileSound();
        void playLaserSound();
        void setVolume(float volume);
        float getVolume() const { return _volume; }
        void setVolumeForAllSounds();
};