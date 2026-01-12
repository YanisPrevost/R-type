/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** GameEvents.cpp
*/

#include "../../include/Controller/GameController.hpp"
#include "../../include/Gameplay/InGame/GameView.hpp"
#include "../../include/ECS/Components.hpp"

void GameController::handleGameStart()
{
    std::cout << "[GAME] Starting Infinite Mode" << std::endl;
    _music_manager.switchToGameMusic();
    _current_state = GAME_PLAY;
    _game = std::make_unique<GameView>(1920, 1080);
    _game->setPlayerCount(_player_count);
}

void GameController::handleGameEvents(const sf::Event& event, sf::RenderWindow& window)
{
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        if (_game && _game->isDeathScreenVisible()) {

            sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);
            sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);
            _game->handleDeathScreenClick(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y),
                [this]() {
                    _client.stop();
                    _is_ready = false;
                    _lobby_menu->setReadyState(false);
                    _music_manager.switchToMenuMusic();
                    _current_state = MAIN_MENU;
                    if (_game) {
                        _game->hideDeathScreen();
                    }
                },
                [this]() {
                    if (_game) {
                        _game->hideDeathScreen();
                    }
                }
            );
            return;
        }
    }

    handleShootingInput(event);

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            _client.stop();
            _is_ready = false;
            _lobby_menu->setReadyState(false);
            _current_state = MAIN_MENU;
            _music_manager.switchToMenuMusic();
        }
    }
}