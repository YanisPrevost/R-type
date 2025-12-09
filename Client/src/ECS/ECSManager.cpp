/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ECSManager.cpp - Gestionnaire ECS implementation
*/

#include "../../include/ECS/ECSManager.hpp"
#include "../../include/ECS/Components.hpp"
#include "../../include/ECS/Systems.hpp"
#include "../../include/ECS/EntityFactory.hpp"

entt::registry& ECSManager::getRegistry()
{
    return _registry;
}

entt::entity ECSManager::createPlayerShip(int client_id, float x, float y, const sf::Texture& texture)
{
    auto entity = EntityFactory::createPlayerShip(_registry, client_id, x, y, texture);

    _network_entities[client_id] = entity;
    return entity;
}

entt::entity ECSManager::createShop(float x, float y, const sf::Texture& texture)
{
    return EntityFactory::createShop(_registry, x, y, texture);
}

entt::entity ECSManager::createMissile(int32_t id, float x, float y, int type, float vx, const sf::Texture& texture)
{
    auto entity = EntityFactory::createMissile(_registry, x, y, type, vx, texture);
    _missiles[id] = entity;
    return entity;
}

void ECSManager::removeMissile(int32_t id)
{
    auto it = _missiles.find(id);
    if (it != _missiles.end()) {
        entt::entity entity = it->second;
        _missiles.erase(it);
        if (_registry.valid(entity)) {
            if (_registry.all_of<Components::Sprite>(entity)) {
                auto& sprite = _registry.get<Components::Sprite>(entity);
                sprite.texture = nullptr;
            }
            _registry.destroy(entity);
        }
    }
}

entt::entity ECSManager::createExplosion(float x, float y, int type, const sf::Texture& texture)
{
    return EntityFactory::createExplosion(_registry, x, y, type, texture);
}

entt::entity ECSManager::createEnemy(int32_t id, float x, float y, uint8_t type, const std::map<uint8_t, const sf::Texture*>& enemy_textures)
{
    auto entity = EntityFactory::createEnemy(_registry, id, x, y, type, enemy_textures);
    if (entity != entt::null) {
        _enemies[id] = entity;
    }
    return entity;
}

void ECSManager::updateEnemyPosition(int32_t id, float x, float y)
{
    auto it = _enemies.find(id);
    if (it != _enemies.end()) {
        entt::entity entity = it->second;
        if (_registry.valid(entity)) {
            auto& pos = _registry.get<Components::Position>(entity);
            pos.x = x;
            pos.y = y;
        }
    }
}

void ECSManager::removeEnemy(int32_t id)
{
    auto it = _enemies.find(id);
    if (it != _enemies.end()) {
        entt::entity entity = it->second;
        _enemies.erase(it);
        if (_registry.valid(entity)) {
            _registry.destroy(entity);
        }
    }
}

entt::entity ECSManager::getEnemyEntity(int32_t id)
{
    auto it = _enemies.find(id);
    if (it != _enemies.end()) {
        return it->second;
    }
    return entt::null;
}

entt::entity ECSManager::getEntityByClientId(int client_id)
{
    auto it = _network_entities.find(client_id);

    if (it != _network_entities.end()) {
        return it->second;
    }
    return entt::null;
}

void ECSManager::updatePlayerPosition(int client_id, float x, float y)
{
    auto entity = getEntityByClientId(client_id);

    if (entity != entt::null && _registry.valid(entity)) {
        auto& pos = _registry.get<Components::Position>(entity);
        pos.x = x;
        pos.y = y;
    }
}

void ECSManager::removePlayerShip(int client_id)
{
    auto entity = getEntityByClientId(client_id);

    if (entity != entt::null && _registry.valid(entity)) {
        _registry.destroy(entity);
        _network_entities.erase(client_id);
    }
}

void ECSManager::update(float dt, float window_width, float window_height)
{
    Systems::AnimationSystem::update(_registry);
    Systems::MovementSystem::update(_registry, dt);
    Systems::FlashSystem::update(_registry);

    if (window_width > 0 && window_height > 0) {
        Systems::ShopMovementSystem::update(_registry, dt, window_width, window_height);
    }
}

void ECSManager::render(sf::RenderWindow& window, const std::map<int, std::string>& player_names, int filter_mask)
{
    Systems::RenderSystem::update(_registry, window, player_names, filter_mask);
}

void ECSManager::clear()
{
    _registry.clear();
    _network_entities.clear();
}

size_t ECSManager::getPlayerShipCount() const
{
    return _registry.view<Components::Player>().size();
}
