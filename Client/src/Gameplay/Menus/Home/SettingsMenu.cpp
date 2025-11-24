/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** SettingsMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/SettingsMenu.hpp"
#include <iostream>

SettingsMenu::SettingsMenu(unsigned int width, unsigned int height) : BaseMenu(width, height),
    _back_button("assets/button/arriere.png", "assets/button/quit_hover.png", "Back"),
    _volume_up_button("assets/button/plus.png", "assets/button/plus_hover.png", "Volume Up"),
    _volume_down_button("assets/button/minus.png", "assets/button/minus_hover.png", "Volume Down")
{
    loadResources();
    updatePositions(width, height);
}

SettingsMenu::~SettingsMenu()
{
}

void SettingsMenu::loadResources()
{
    if (!_bg_texture.loadFromFile("assets/background/setting_bg.png")) {
        std::cerr << "Erreur: Impossible de charger setting_bg.png" << std::endl;
    }
    _bg_sprite.setTexture(_bg_texture);

    _title_text.setFont(_font);
    _title_text.setString("SETTINGS");
    _title_text.setFillColor(sf::Color::White);

    _volume_text.setFont(_font);
    _volume_text.setString("Volume");
    _volume_text.setFillColor(sf::Color::White);
}

void SettingsMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;

    sf::Vector2u bg_size = _bg_texture.getSize();
    _bg_sprite.setScale(
        static_cast<float>(width) / bg_size.x,
        static_cast<float>(height) / bg_size.y
    );

    _title_text.setCharacterSize(static_cast<unsigned int>(height * 0.08f));
    _title_text.setPosition(width * 0.35f, height * 0.1f);

    _back_button.setSize(sf::Vector2f(width * 0.25f, height * 0.083f));
    _back_button.setPosition(sf::Vector2f(width * 0.375f, height * 0.75f));

    float volumeY = height * 0.45f;

    sf::Vector2f volBtnSize(height * 0.07f, height * 0.07f);
    _volume_up_button.setSize(volBtnSize);
    _volume_down_button.setSize(volBtnSize);
    _volume_text.setCharacterSize(height * 0.06f);

    float textWidth = _volume_text.getLocalBounds().width;
    float spacing = 20.f;
    float totalWidth = volBtnSize.x + spacing + textWidth + spacing + volBtnSize.x;
    float startX = (width - totalWidth) / 2.f;

    _volume_down_button.setPosition(sf::Vector2f(startX, volumeY));

    _volume_text.setPosition(
        startX + volBtnSize.x + spacing,
        volumeY + (volBtnSize.y * 0.5f) - (_volume_text.getLocalBounds().height * 0.6f)
    );

    _volume_up_button.setPosition(
        sf::Vector2f(startX + volBtnSize.x + spacing + textWidth + spacing, volumeY)
    );
}


void SettingsMenu::render(sf::RenderWindow& window)
{
    window.draw(_bg_sprite);
    window.draw(_title_text);
    _back_button.render(window);
    _volume_up_button.render(window);
    _volume_down_button.render(window);
    window.draw(_volume_text);
}

int SettingsMenu::handleClick(int x, int y)
{
    if (_back_button.isClicked(x, y)) return 1;
    if (_volume_up_button.isClicked(x, y)) return 2;
    if (_volume_down_button.isClicked(x, y)) return 3;
    return 0;
}

int SettingsMenu::handleHover(int x, int y)
{
    bool backHover = _back_button.isHovered(x, y);
    bool volumeUpHover = _volume_up_button.isHovered(x, y);
    bool volumeDownHover = _volume_down_button.isHovered(x, y);

    _back_button.applyHover(backHover);
    _volume_up_button.applyHover(volumeUpHover);
    _volume_down_button.applyHover(volumeDownHover);

    if (backHover) return 1;
    if (volumeUpHover) return 2;
    if (volumeDownHover) return 3;
    return 0;
}