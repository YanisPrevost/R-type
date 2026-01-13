/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** EntityFactory.hpp - Factory pour créer des entités
*/

#pragma once

#include <entt.hpp>
#include <SFML/Graphics.hpp>
#include <map>
#include <iostream>

namespace EntityFactory {

    entt::entity createPlayerShip(entt::registry& registry, int client_id, float x, float y, const sf::Texture& texture);
    entt::entity createShop(entt::registry& registry, float x, float y, const sf::Texture& texture);
    entt::entity createMissile(entt::registry& registry, float x, float y, int type, float vx, const sf::Texture& texture);
    entt::entity createChargedMissile(entt::registry& registry, float x, float y, float vx, uint8_t charge_level, const sf::Texture& texture);
    entt::entity createExplosion(entt::registry& registry, float x, float y, int type, const sf::Texture& texture);
    entt::entity createEnemy(entt::registry& registry, int32_t network_id, float x, float y, uint8_t type, const std::map<uint8_t, const sf::Texture*>& enemy_textures);
    entt::entity createPowerUp(entt::registry& registry, int32_t network_id, float x, float y, uint8_t type, const std::map<uint8_t, const sf::Texture*>& powerup_textures);

} // namespace EntityFactory
