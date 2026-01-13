/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** HandleInput.cpp
*/

#include "../include/Controller/GameController.hpp"
#include "../include/ECS/Components.hpp"
#include "../include/ECS/Systems.hpp"
#include "../Common/BinaryProtocol.hpp"
#include <iostream>

void GameController::handlePlayerInput()
{
    if (_current_state == LOBBY && (_lobby_menu->isShopOpen() || _lobby_menu->isSendingMessage())) { return; }

    handleMovementInput();
}

void GameController::handleMovementInput()
{
    if (_input_clock.getElapsedTime().asMilliseconds() < 30) { return; }

    bool input_sent = false;
    float vertical_input = 0.0f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::Z);
        _client.sendBinaryMessage(input_msg);
        input_sent = true;
        vertical_input = -1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::S);
        _client.sendBinaryMessage(input_msg);
        input_sent = true;
        vertical_input = 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::Q);
        _client.sendBinaryMessage(input_msg);
        input_sent = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::D);
        _client.sendBinaryMessage(input_msg);
        input_sent = true;
    }
    Systems::PlayerShipAnimationSystem::update(_ecs_manager.getRegistry(), vertical_input, _client.getClientId());
    if (input_sent)
        { _input_clock.restart(); }
}

void GameController::handleShootingInput(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F) {
        if (_is_charging_missile)
            return;
        _is_charging_missile = true;
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::F_PRESS);
        _client.sendBinaryMessage(input_msg);
        std::cout << "[CLIENT] F key pressed - Started charging missile" << std::endl;
        return;
    }

    if (event.type != sf::Event::KeyReleased) return;

    if (event.key.code == sf::Keyboard::F) {
        _is_charging_missile = false;
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::F_RELEASE);
        _client.sendBinaryMessage(input_msg);
        std::cout << "[CLIENT] F key released - Launching charged missile" << std::endl;
        return;
    }

    if (event.key.code == sf::Keyboard::Space) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::SPACE);
        _client.sendBinaryMessage(input_msg);
        _sound_manager.playShootSound();
    }
    if (event.key.code == sf::Keyboard::A) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::A);
        _client.sendBinaryMessage(input_msg);
        _sound_manager.playMissileSound();
    }
    if (event.key.code == sf::Keyboard::E) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::E);
        _client.sendBinaryMessage(input_msg);
    }
    if (event.key.code == sf::Keyboard::R) {
        auto input_msg = BINARY::BinaryProtocol::serializeInput(BINARY::InputKey::R);
        _client.sendBinaryMessage(input_msg);
        _sound_manager.playLaserSound();
    }
}