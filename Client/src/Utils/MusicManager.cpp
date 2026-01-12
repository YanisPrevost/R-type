/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** MusicManager.cpp - Manager pour gérer la musique du jeu
*/

#include "../../include/Utils/MusicManager.hpp"
#include <iostream>

MusicManager::MusicManager()
{
    if (!_menu_music.openFromFile("assets/sound/lobby.ogg")) {
        std::cerr << "[ERROR] Impossible de charger assets/sound/lobby.ogg" << std::endl;
    } else {
        _menu_music.setLoop(true);
        _menu_music.setVolume(10.f);
    }

    if (!_game_music.openFromFile("assets/sound/InGameFight.ogg")) {
        std::cerr << "[ERROR] Impossible de charger assets/sound/InGameFight.ogg" << std::endl;
    } else {
        _game_music.setLoop(true);
        _game_music.setVolume(10.f);
    }
}

void MusicManager::playMenuMusic()
{
    _menu_music.play();
}

void MusicManager::stopMenuMusic()
{
    _menu_music.stop();
}

void MusicManager::playGameMusic()
{
    _game_music.play();
}

void MusicManager::stopGameMusic()
{
    _game_music.stop();
}

void MusicManager::setMenuVolume(float volume)
{
    _menu_music.setVolume(volume);
}

void MusicManager::setGameVolume(float volume)
{
    _game_music.setVolume(volume);
}

void MusicManager::switchToMenuMusic()
{
    if (_game_music.getStatus() == sf::Music::Playing) {
        _game_music.stop();
    }
    if (_menu_music.getStatus() != sf::Music::Playing) {
        _menu_music.play();
    }
}

void MusicManager::switchToGameMusic()
{
    if (_menu_music.getStatus() == sf::Music::Playing) {
        _menu_music.stop();
    }
    if (_game_music.getStatus() != sf::Music::Playing) {
        _game_music.play();
    }
}