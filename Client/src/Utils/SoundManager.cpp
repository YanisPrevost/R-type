/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** SoundManager.cpp - Manager pour gérer les sons du jeu
*/

#include "../../include/Utils/SoundManager.hpp"
#include <iostream>

SoundManager::SoundManager(float volume) : _volume(volume)
{
    if (!_menu_select_buffer.loadFromFile("assets/sound/button_click.ogg")) {
        std::cerr << "[ERROR] Impossible de charger assets/sound/button_click.ogg" << std::endl;
    } else {
        _menu_select_sound.setBuffer(_menu_select_buffer);
        _menu_select_sound.setVolume(_volume);
    }

    if (!_menu_hover_buffer.loadFromFile("assets/sound/button_hover.ogg")) {
        std::cerr << "[ERROR] Impossible de charger assets/sound/button_hover.ogg" << std::endl;
    } else {
        _menu_hover_sound.setBuffer(_menu_hover_buffer);
        _menu_hover_sound.setVolume(_volume);
    }

    if (!_shoot_buffer.loadFromFile("assets/sound/shoot1.ogg")) {
        std::cerr << "[ERROR] Impossible de charger assets/sound/shoot1.ogg" << std::endl;
    } else {
        _shoot_sound.setBuffer(_shoot_buffer);
        _shoot_sound.setVolume(_volume);
    }

    if (!_explosion_buffer.loadFromFile("assets/sound/explosion_old.ogg")) {
        std::cerr << "[ERROR] Impossible de charger assets/sound/explosion_old.ogg" << std::endl;
    } else {
        _explosion_sound.setBuffer(_explosion_buffer);
        _explosion_sound.setVolume(_volume);
    }

    if (!_missile_buffer.loadFromFile("assets/sound/missile.ogg")) {
        std::cerr << "[ERROR] Impossible de charger assets/sound/missile.ogg" << std::endl;
    } else {
        _missile_sound.setBuffer(_missile_buffer);
        _missile_sound.setVolume(_volume);
    }

    if (!_laser_buffer.loadFromFile("assets/sound/laser.ogg")) {
        std::cerr << "[ERROR] Impossible de charger assets/sound/laser.ogg" << std::endl;
    } else {
        _laser_sound.setBuffer(_laser_buffer);
        _laser_sound.setVolume(_volume);
    }
}

void SoundManager::playMenuSelectSound()
{
    _menu_select_sound.play();
}

void SoundManager::playMenuHoverSound()
{
    _menu_hover_sound.play();
}

void SoundManager::playShootSound()
{
    _shoot_sound.play();
}

void SoundManager::playExplosionSound()
{
    _explosion_sound.play();
}

void SoundManager::playMissileSound()
{
    _missile_sound.play();
}

void SoundManager::playLaserSound()
{
    _laser_sound.play();
}

void SoundManager::setVolume(float volume)
{
    _volume = volume;
    setVolumeForAllSounds();
}

void SoundManager::setVolumeForAllSounds()
{
    _menu_select_sound.setVolume(_volume);
    _menu_hover_sound.setVolume(_volume);
    _shoot_sound.setVolume(_volume);
    _explosion_sound.setVolume(_volume);
}
