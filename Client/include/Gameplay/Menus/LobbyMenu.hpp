/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** LobbyMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <string>
#include <map>
#include <entt.hpp>
#include "BaseMenu.hpp"
#include "../../Utils/CollisionUtils.hpp"

class LobbyMenu : public BaseMenu {
    private:
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Text _info_text;
        int _player_count;
        sf::Texture _shop_hover_texture;
        std::map<entt::entity, const sf::Texture*> _original_shop_textures;
        bool _is_shop_open;
        bool _is_hovering_shop;
        entt::entity _current_shop_entity;
        sf::RectangleShape _shop_ui_background;
        sf::Text _shop_ui_text;
        sf::Text _debug_text;
        int _local_client_id;

        Button _ready_button;

    public:
        LobbyMenu(unsigned int width, unsigned int height, int client_id = -1);
        ~LobbyMenu() override;
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void checkCollisions(entt::registry& registry);
        void setLocalClientId(int client_id) { _local_client_id = client_id; }
        void displayEntities(sf::RenderWindow& window, entt::registry& registry, const std::map<int, std::string>& player_names);
        void render(sf::RenderWindow& window) override { (void)window; }
        void render(sf::RenderWindow& window, entt::registry& registry, const std::map<int, std::string>& player_names, float fps, float packet_loss, float ping);
        void setPlayerCount(int count);
        void updateInfo();
        void updateShopTexture(entt::registry& registry, entt::entity shop_entity, bool is_colliding);
        void handleShopInteraction(entt::registry& registry, sf::Event::KeyEvent key);
        bool isShopOpen() const { return _is_shop_open; }
        bool isHoveringShop() const { return _is_hovering_shop; }

        int handleClick(int x, int y);
        int handleHover(int x, int y);
};
