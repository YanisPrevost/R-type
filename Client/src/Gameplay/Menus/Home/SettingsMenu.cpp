/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** SettingsMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/SettingsMenu.hpp"
#include <iostream>

SettingsMenu::SettingsMenu(unsigned int width, unsigned int height,
#ifdef AUDIO_ENABLED
    sf::Music* menu_music
#else
    void* menu_music
#endif
) : BaseMenu(width, height),
#ifdef AUDIO_ENABLED
    _menu_music(menu_music),
#endif
    _back_button("assets/button/back.png", "assets/button/back_hover.png", "Back"),
    _volume_up_button("assets/button/plus.png", "assets/button/plus_hover.png", "Volume Up"),
    _volume_down_button("assets/button/minus.png", "assets/button/minus_hover.png", "Volume Down"),
    _ratio_button("assets/button/ratio.png", "assets/button/ratio_hover.png", "Ratio"),
    _volume_button("assets/button/volume.png", "assets/button/volume_hover.png", "Volume"),
    _16by9_button("assets/button/16_9.png", "assets/button/16_9_hover.png", "16:9"),
    _4by3_button("assets/button/4_3.png", "assets/button/4_3_hover.png", "4:3"),
    _setting_button("assets/button/settings.png", "assets/button/settings_hover.png", "Settings")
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

    _volume_text.setFont(_retro);
#ifdef AUDIO_ENABLED
    if (_menu_music) {
        setVolumeText(_menu_music->getVolume());
    } else {
        setVolumeText(0.0f);
    }
#else
    setVolumeText(0.0f);
#endif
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

    float volumeY = height * 0.55f;

    sf::Vector2f volBtnSize(height * 0.07f, height * 0.07f);
    sf::Vector2f volBtnActualSize = volBtnSize * 1.5f;
    _volume_up_button.setSize(volBtnActualSize);
    _volume_down_button.setSize(volBtnActualSize);
    _volume_text.setCharacterSize(height * 0.05f);

    float textWidth = _volume_text.getLocalBounds().width;
    float spacing = 20.f;
    float startX = width * 0.60f;

    _volume_down_button.setPosition(sf::Vector2f(startX, volumeY));
    _volume_text.setPosition(
        startX + volBtnActualSize.x + spacing,
        volumeY + (volBtnActualSize.y * 0.5f) - (_volume_text.getLocalBounds().height * 0.65f)
    );
    _volume_up_button.setPosition(
        sf::Vector2f(startX + volBtnActualSize.x + spacing + textWidth + spacing, volumeY)
    );

    _back_button.setSize(sf::Vector2f(width * 0.25f, height * 0.083f));
    _back_button.setPosition(sf::Vector2f(width * 0.375f, height * 0.70f));
    _ratio_button.setSize(sf::Vector2f(width * 0.25f, height * 0.083f));
    _ratio_button.setPosition(sf::Vector2f(width * 0.15f, height * 0.4f));
    _volume_button.setSize(sf::Vector2f(width * 0.25f, height * 0.083f));
    _volume_button.setPosition(sf::Vector2f(width * 0.60f, height * 0.4f));
    _16by9_button.setSize(volBtnSize * 1.5f);
    _16by9_button.setPosition(sf::Vector2f(width * 0.19f, height * 0.55f));
    _4by3_button.setSize(volBtnSize * 1.5f);
    _4by3_button.setPosition(sf::Vector2f(width * 0.29f, height * 0.55f));
    _setting_button.setSize(sf::Vector2f(width * 0.25f, height * 0.083f));
    _setting_button.setPosition(sf::Vector2f(width * 0.37f, height * 0.2f));
}

void SettingsMenu::render(sf::RenderWindow& window)
{
    window.draw(_bg_sprite);
    _back_button.render(window);
    _volume_up_button.render(window);
    _volume_down_button.render(window);
    _ratio_button.render(window);
    _volume_button.render(window);
    _16by9_button.render(window);
    _4by3_button.render(window);
    _setting_button.render(window);
    window.draw(_volume_text);
}

int SettingsMenu::handleClick(int x, int y)
{
    if (_back_button.isClicked(x, y)) return 1;
    if (_volume_up_button.isClicked(x, y)) return 2;
    if (_volume_down_button.isClicked(x, y)) return 3;
    if (_volume_button.isClicked(x, y)) return 4;
    if (_ratio_button.isClicked(x, y)) return 5;
    if (_16by9_button.isClicked(x, y)) return 6;
    if (_4by3_button.isClicked(x, y)) return 7;
    if (_setting_button.isClicked(x, y)) return 8;
    return 0;
}

int SettingsMenu::handleHover(int x, int y)
{
    bool backHover = _back_button.isHovered(x, y);
    bool volumeUpHover = _volume_up_button.isHovered(x, y);
    bool volumeDownHover = _volume_down_button.isHovered(x, y);
    bool volumeHover = _volume_button.isHovered(x, y);
    bool ratioHover = _ratio_button.isHovered(x, y);
    bool sixteenByNineHover = _16by9_button.isHovered(x, y);
    bool fourByThreeHover = _4by3_button.isHovered(x, y);
    bool settingHover = _setting_button.isHovered(x, y);

    _back_button.applyHover(backHover);
    _volume_up_button.applyHover(volumeUpHover);
    _volume_down_button.applyHover(volumeDownHover);
    _volume_button.applyHover(volumeHover);
    _ratio_button.applyHover(ratioHover);
    _16by9_button.applyHover(sixteenByNineHover);
    _4by3_button.applyHover(fourByThreeHover);
    _setting_button.applyHover(settingHover);

    if (backHover) return 1;
    if (volumeUpHover) return 2;
    if (volumeDownHover) return 3;
    if (volumeHover) return 4;
    if (ratioHover) return 5;
    if (sixteenByNineHover) return 6;
    if (fourByThreeHover) return 7;
    if (settingHover) return 8;
    return 0;
}

void SettingsMenu::setVolumeText(float volume)
{
    _volume_text.setString(volume == 0 ? "Muted" : std::to_string(static_cast<int>(volume)) + "%");
}