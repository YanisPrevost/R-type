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
        std::map<int, entt::entity> _missiles;
        std::map<int, entt::entity> _enemies;
        std::map<int, entt::entity> _hats;
        std::map<int, entt::entity> _powerups;
        std::map<int, entt::entity> _charging_missiles;
    public:
        ECSManager() = default;
        ~ECSManager() = default;
        entt::registry& getRegistry();
        entt::entity createPlayerShip(int client_id, float x, float y, const sf::Texture& texture);
        entt::entity createShop(float x, float y, const sf::Texture& texture);
        entt::entity getEntityByClientId(int client_id);
        void updatePlayerPosition(int client_id, float x, float y);
        void removePlayerShip(int client_id);

        entt::entity createMissile(int32_t id, float x, float y, int type, float vx, const sf::Texture& texture);
        entt::entity createChargedMissile(int32_t id, float x, float y, float vx, uint8_t charge_level, const sf::Texture& texture);
        void removeMissile(int32_t id);
        entt::entity createExplosion(float x, float y, int type, const sf::Texture& texture);

        entt::entity createEnemy(int32_t id, float x, float y, uint8_t type, const std::map<uint8_t, const sf::Texture*>& enemy_textures);
        void updateEnemyPosition(int32_t id, float x, float y);
        void removeEnemy(int32_t id);
        entt::entity getEnemyEntity(int32_t id);

        void createHat(int player_id, uint8_t hat_id, const std::map<uint8_t, sf::Texture>& hat_textures);
        void removeHat(int player_id);
        void clearHats();

        entt::entity createPowerUp(int32_t id, float x, float y, uint8_t type, const std::map<uint8_t, const sf::Texture*>& powerup_textures);
        void removePowerUp(int32_t id);

        void createChargingMissileVisual(int player_id, uint8_t charge_level, const sf::Texture& texture);
        void updateChargingMissileLevel(int player_id, uint8_t charge_level);
        void removeChargingMissileVisual(int player_id);

        void update(float dt, float window_width = 0, float window_height = 0);
        void render(sf::RenderWindow& window, const std::map<int, std::string>& player_names = {}, int filter_mask = 0, bool hide_shop_entities = false);
        void clear();

        size_t getPlayerShipCount() const;
};
