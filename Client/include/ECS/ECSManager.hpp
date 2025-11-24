/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ECSManager.hpp - Gestionnaire ECS centralisé
*/

#pragma once

#include <entt.hpp>
#include <SFML/Graphics.hpp>
#include <map>

class ECSManager {
    private:
        entt::registry _registry;
        std::map<int, entt::entity> _network_entities;
    public:
        ECSManager() = default;
        ~ECSManager() = default;
        entt::registry& getRegistry();
        // Création d'entités
        entt::entity createPlayerShip(int client_id, float x, float y, const sf::Texture& texture);
        entt::entity createShop(float x, float y, const sf::Texture& texture);
        // Gestion des entités réseau
        entt::entity getEntityByClientId(int client_id);
        void updatePlayerPosition(int client_id, float x, float y);
        void removePlayerShip(int client_id);

        // Mise à jour des systèmes
        void update(float dt, float window_width = 0, float window_height = 0);
        void render(sf::RenderWindow& window);
        void clear();
        // Compte le nombre de vaisseaux joueurs
        size_t getPlayerShipCount() const;
};
