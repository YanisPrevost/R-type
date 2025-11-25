/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** LobbyMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/LobbyMenu.hpp"
#include "../../../../include/ECS/Components.hpp"
#include "../../../../include/Utils/CollisionUtils.hpp"
#include <iostream>

LobbyMenu::LobbyMenu(unsigned int width, unsigned int height) : BaseMenu(width, height), _player_count(1)
{
    loadResources();
    updatePositions(width, height);
    updateInfo();
}

LobbyMenu::~LobbyMenu()
{
}

void LobbyMenu::loadResources()
{
    if (!_bg_texture.loadFromFile("assets/background/lobby_bg.png")) {
        std::cerr << "Erreur: Impossible de charger lobby_bg.png" << std::endl;
    }
    _bg_sprite.setTexture(_bg_texture);

    if (!_shop_hover_texture.loadFromFile("assets/spaceship/shop/ship_skin_hover.png")) {
        std::cerr << "Erreur: Impossible de charger ship_skin_hover.png" << std::endl;
    }

    _info_text.setFont(_font);
    _info_text.setFillColor(sf::Color::White);
}

void LobbyMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;
    sf::Vector2u bg_size = _bg_texture.getSize();
    _bg_sprite.setScale(
        static_cast<float>(width) / bg_size.x,
        static_cast<float>(height) / bg_size.y
    );
    _info_text.setCharacterSize(static_cast<unsigned int>(height * 0.053f));
    _info_text.setPosition(width * 0.3125f, height * 0.417f);
}

void LobbyMenu::checkCollisions(entt::registry& registry) {
    auto collision = CollisionUtils::check_collision<Components::PlayerShip, Components::ShopEntity>(
        registry,
        80.0f
    );
    if (collision.has_value()) {
        auto [player_entity, shop_entity] = collision.value();
        updateShopTexture(registry, shop_entity, true);
    } else {
        auto shop_view = registry.view<Components::ShopEntity>();
        for (auto shop_entity : shop_view) {
            updateShopTexture(registry, shop_entity, false);
        }
    }
}

void LobbyMenu::render(sf::RenderWindow& window, entt::registry& registry, const std::map<int, std::string>& player_names)
{
    window.draw(_bg_sprite);

    auto view = registry.view<Components::PlayerShip, Components::Position, Components::Sprite>();

    for (auto entity : view) {
        auto& pos = view.get<Components::Position>(entity);
        auto& sprite_comp = view.get<Components::Sprite>(entity);
        sprite_comp.sprite.setPosition(pos.x, pos.y);
        window.draw(sprite_comp.sprite);
        if (registry.all_of<Components::NetworkId>(entity)) {
            auto& net_id = registry.get<Components::NetworkId>(entity);
            auto it = player_names.find(net_id.client_id);
            if (it != player_names.end()) {
                sf::Text name_text;
                name_text.setFont(_font);
                name_text.setString(it->second);
                name_text.setCharacterSize(20);
                name_text.setFillColor(sf::Color::White);
                name_text.setOutlineColor(sf::Color::Black);
                name_text.setOutlineThickness(1);
                sf::FloatRect text_bounds = name_text.getLocalBounds();
                name_text.setOrigin(text_bounds.left + text_bounds.width / 2.0f, 0);
                name_text.setPosition(pos.x + 33, pos.y - 25);
                window.draw(name_text);
            }
        }
    }
    checkCollisions(registry);
    window.draw(_info_text);
}

void LobbyMenu::setPlayerCount(int count)
{
    _player_count = count;
    updateInfo();
}

void LobbyMenu::updateInfo()
{
    std::string info = "Players connected: " + std::to_string(_player_count);
    _info_text.setString(info);
}

void LobbyMenu::updateShopTexture(entt::registry& registry, entt::entity shop_entity, bool is_colliding)
{
    if (!registry.all_of<Components::Sprite>(shop_entity)) {
        return;
    }

    auto& sprite_comp = registry.get<Components::Sprite>(shop_entity);

    if (is_colliding) {
        if (_original_shop_textures.find(shop_entity) == _original_shop_textures.end()) {
            _original_shop_textures[shop_entity] = sprite_comp.texture;
        }
        sprite_comp.texture = &_shop_hover_texture;
        sprite_comp.sprite.setTexture(_shop_hover_texture);
    } else {
        auto it = _original_shop_textures.find(shop_entity);
        if (it != _original_shop_textures.end() && it->second != nullptr) {
            sprite_comp.texture = it->second;
            sprite_comp.sprite.setTexture(*it->second);
        }
    }
}
