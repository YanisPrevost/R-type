/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** HomeMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/HomeMenu.hpp"
#include <iostream>

HomeMenu::HomeMenu(unsigned int width, unsigned int height) : BaseMenu(width, height),
      _play_button("assets/button/play.png", "assets/button/play_hover.png", "Play"),
      _settings_button("assets/button/settings.png", "assets/button/settings_hover.png", "Settings"),
      _quit_button("assets/button/quit.png", "assets/button/quit_hover.png", "Quit"),
      _volume_up_button("assets/button/plus.png", "assets/button/plus_hover.png", "Volume Up"),
      _volume_down_button("assets/button/minus.png", "assets/button/minus_hover.png", "Volume Down")
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    loadResources();
    updatePositions(width, height);
    initSpaceships();
}

HomeMenu::~HomeMenu() {}

void HomeMenu::loadResources()
{
    // Background
    if (!_bg_texture.loadFromFile("assets/background/bg-back.png")) {
        std::cerr << "Erreur: Impossible de charger bg-back.png" << std::endl;
    }
    _bg_sprite.setTexture(_bg_texture);

    if (!_spaceships_texture.loadFromFile("assets/spaceship/Default/default.png")) {
        std::cerr << "Erreur: Impossible de charger spaceships.png" << std::endl;
    }

    _title_text.setFont(_arial);
    _title_text.setString("R-TYPE");
    _title_text.setFillColor(sf::Color::White);
    _volume_down_button.setVisible(false);
    _volume_up_button.setVisible(false);
}

void HomeMenu::initSpaceships()
{
    // Créer quelques vaisseaux initiaux
    for (int i = 0; i < 3; i++) {
        spawnSpaceship();
    }
}

void HomeMenu::spawnSpaceship()
{
    AnimatedSpaceship ship;

    int shipRow = std::rand() % 5;

    int spriteWidth = 33;
    int spriteHeight = 17;

    ship.sprite.setTexture(_spaceships_texture);
    ship.sprite.setTextureRect(sf::IntRect(0, shipRow * spriteHeight, spriteWidth, spriteHeight));
    ship.sprite.setPosition(-spriteWidth, static_cast<float>(std::rand() % _window_height));

    float scale = 2.0f + static_cast<float>(std::rand() % 3);
    ship.sprite.setScale(scale, scale);

    // Vitesse aléatoire
    ship.speed = 50.0f + static_cast<float>(std::rand() % 100);
    ship.spriteIndex = shipRow;
    ship.animationSpeed = 0.1f + static_cast<float>(std::rand() % 10) / 100.0f;

    _spaceships.push_back(ship);
}


void HomeMenu::updateSpaceships(float deltaTime)
{
    if (_spawn_clock.getElapsedTime().asSeconds() > 2.0f) {
        spawnSpaceship();
        _spawn_clock.restart();
    }

    for (auto it = _spaceships.begin(); it != _spaceships.end();) {
        // Déplacer le vaisseau
        it->sprite.move(it->speed * deltaTime, 0);

        if (it->animationClock.getElapsedTime().asSeconds() > it->animationSpeed) {
            int currentFrame = it->sprite.getTextureRect().left / 33;
            currentFrame = (currentFrame + 1) % 5; // 5 frames par vaisseau

            int spriteWidth = 33;
            int spriteHeight = 17;
            it->sprite.setTextureRect(sf::IntRect(
                currentFrame * spriteWidth,
                it->spriteIndex * spriteHeight,
                spriteWidth,
                spriteHeight
            ));
            it->animationClock.restart();
        }

        // Supprimer le vaisseau s'il est sorti de l'écran
        if (it->sprite.getPosition().x > _window_width + 100) {
            it = _spaceships.erase(it);
        } else {
            ++it;
        }
    }
}

void HomeMenu::update(float deltaTime)
{
    updateSpaceships(deltaTime);
}

void HomeMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;

    sf::Vector2u bg_size = _bg_texture.getSize();
    _bg_sprite.setScale(
        static_cast<float>(width) / bg_size.x,
        static_cast<float>(height) / bg_size.y
    );

    _title_text.setCharacterSize(static_cast<unsigned int>(height * 0.12f));
    _title_text.setPosition(sf::Vector2f(width * 0.35f, height * 0.1f));

    sf::Vector2f btn_size(width * 0.3f, height * 0.1f);
    _play_button.setSize(btn_size);
    _play_button.setPosition(sf::Vector2f(width * 0.35f, height * 0.4f));
    _settings_button.setSize(btn_size);
    _settings_button.setPosition(sf::Vector2f(width * 0.35f, height * 0.55f));
    _quit_button.setSize(btn_size);
    _quit_button.setPosition(sf::Vector2f(width * 0.35f, height * 0.75f));
    _volume_up_button.setSize(sf::Vector2f(height * 0.05f, height * 0.05f));
    _volume_up_button.setPosition(sf::Vector2f(width * 0.95f, height * 0.9f));
    _volume_down_button.setSize(sf::Vector2f(height * 0.05f, height * 0.05f));
    _volume_down_button.setPosition(sf::Vector2f(width * 0.90f, height * 0.9f));

}

void HomeMenu::render(sf::RenderWindow& window)
{
    window.draw(_bg_sprite);
    for (const auto& ship : _spaceships) {
        window.draw(ship.sprite);
    }
    window.draw(_title_text);
    _play_button.render(window);
    _settings_button.render(window);
    _quit_button.render(window);
    _volume_up_button.render(window);
    _volume_down_button.render(window);
}

int HomeMenu::handleClick(int x, int y)
{
    if (_play_button.isClicked(x, y)) return 1;
    if (_settings_button.isClicked(x, y)) return 2;
    if (_quit_button.isClicked(x, y)) return 3;
    if (_volume_up_button.isClicked(x, y)) return 4;
    if (_volume_down_button.isClicked(x, y)) return 5;
    return 0;
}

int HomeMenu::handleHover(int x, int y)
{
    bool playHover = _play_button.isHovered(x, y);
    bool settingsHover = _settings_button.isHovered(x, y);
    bool quitHover = _quit_button.isHovered(x, y);
    bool volumeUpHover = _volume_up_button.isHovered(x, y);
    bool volumeDownHover = _volume_down_button.isHovered(x, y);

    _play_button.applyHover(playHover);
    _settings_button.applyHover(settingsHover);
    _quit_button.applyHover(quitHover);
    _volume_up_button.applyHover(volumeUpHover);
    _volume_down_button.applyHover(volumeDownHover);

    if (playHover) return 1;
    if (settingsHover) return 2;
    if (quitHover) return 3;
    return 0;
}
