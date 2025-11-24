/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** SettingsMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "BaseMenu.hpp"

class SettingsMenu : public BaseMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Text _volume_text;

        sf::Music* _menu_music;

        Button _back_button;
        Button _volume_up_button;
        Button _volume_down_button;
        Button _ratio_button;
        Button _volume_button;
        Button _16by9_button;
        Button _4by3_button;
        Button _setting_button;

    public:
        SettingsMenu(unsigned int width, unsigned int height, sf::Music* menu_music);
        ~SettingsMenu() override;
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void render(sf::RenderWindow& window) override;
        int handleClick(int x, int y);
        int handleHover(int x, int y);
        void setVolumeText(float volume);
};
