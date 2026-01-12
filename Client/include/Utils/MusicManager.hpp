/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** MusicManager.hpp - Manager pour gérer la musique du jeu
*/

#pragma once

#include <SFML/Audio.hpp>
#include <string>

class MusicManager {
    private:
        sf::Music _menu_music;
        sf::Music _game_music;

    public:
        MusicManager();
        ~MusicManager() = default;

        void playMenuMusic();
        void stopMenuMusic();
        void playGameMusic();
        void stopGameMusic();

        void setMenuVolume(float volume);
        void setGameVolume(float volume);

        float getMenuVolume() const { return static_cast<float>(_menu_music.getVolume()); }
        float getGameVolume() const { return static_cast<float>(_game_music.getVolume()); }

        void setloopMenu(bool loop) { _menu_music.setLoop(loop); }
        void setloopGame(bool loop) { _game_music.setLoop(loop); }

        void switchToMenuMusic();
        void switchToGameMusic();

        sf::Music::Status getMenuMusicStatus() const { return _menu_music.getStatus(); }
        sf::Music::Status getGameMusicStatus() const { return _game_music.getStatus(); }

        bool isMenuMusicPlaying() const { return _menu_music.getStatus() == sf::Music::Playing; }
        bool isGameMusicPlaying() const { return _game_music.getStatus() == sf::Music::Playing; }
};