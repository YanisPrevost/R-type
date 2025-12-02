/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** GameEvents.cpp
*/

#include "../../include/Controller/GameController.hpp"
#include "../../include/ECS/Components.hpp"

void GameController::handleGameStart(int32_t level)
{
    std::cout << "[GAME] Starting Level " << level << std::endl;
    _current_state = GAME_PLAY;
    auto& registry = _ecs_manager.getRegistry();
    auto view = registry.view<Components::ShopEntity>();
    for (auto entity : view) {
        registry.destroy(entity);
    }

    // Switch level logic
    if (level == 1) {
        _game = std::make_unique<Level1>(_window_width, _window_height);
    } else {
        // _game = std::make_unique<Level2>(_window_width, _window_height); // Default to Level1 for now
    }
}

void GameController::handleGameEvents(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            _client.stop();
            _current_state = MAIN_MENU;
        }
    }
}