/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** SettingsMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#if !defined(_WIN32) || !defined(__MINGW64__)
    #include <SFML/Audio.hpp>
    #define AUDIO_ENABLED
#endif
#include "BaseMenu.hpp"

class SettingsMenu : public BaseMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Text _volume_text;

        #ifdef AUDIO_ENABLED
                MusicManager &_music_manager;
        #endif

        Button _back_button;
        Button _volume_up_button;
        Button _volume_down_button;
        Button _ratio_button;
        Button _volume_button;
        Button _16by9_button;
        Button _4by3_button;
        Button _setting_button;

    public:
        SettingsMenu(unsigned int width, unsigned int height,
#ifdef AUDIO_ENABLED
            MusicManager &_music_manager
#else
            void* menu_music
#endif
        );
        ~SettingsMenu() override;
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void render(sf::RenderWindow& window) override;
        int handleClick(int x, int y);
        bool handleHover(int x, int y);
        void setVolumeText(float volume);
};
