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

    public:
        LobbyMenu(unsigned int width, unsigned int height);
        ~LobbyMenu() override;
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void checkCollisions(entt::registry& registry);
        void render(sf::RenderWindow& window) override { (void)window; }
        void render(sf::RenderWindow& window, entt::registry& registry, const std::map<int, std::string>& player_names);  // Surcharge
        void setPlayerCount(int count);
        void updateInfo();
        void updateShopTexture(entt::registry& registry, entt::entity shop_entity, bool is_colliding);
};
