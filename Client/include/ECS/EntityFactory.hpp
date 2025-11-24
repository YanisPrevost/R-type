/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** EntityFactory.hpp - Factory pour créer des entités
*/

#pragma once

#include <entt.hpp>
#include <SFML/Graphics.hpp>

namespace EntityFactory {

    // Crée un vaisseau joueur
    entt::entity createPlayerShip(entt::registry& registry, int client_id, float x, float y, const sf::Texture& texture);

    // Crée le shop dans le lobby
    entt::entity createShop(entt::registry& registry, float x, float y, const sf::Texture& texture);

    // entt::entity createEnemyShip(entt::registry& registry, float x, float y, const sf::Texture& texture);

} // namespace EntityFactory
