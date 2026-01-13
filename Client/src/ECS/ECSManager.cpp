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

entt::entity ECSManager::createChargedMissile(int32_t id, float x, float y, float vx, uint8_t charge_level, const sf::Texture& texture)
{
    auto entity = EntityFactory::createChargedMissile(_registry, x, y, vx, charge_level, texture);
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

void ECSManager::createHat(int player_id, uint8_t hat_id, const std::map<uint8_t, sf::Texture>& hat_textures)
{
    removeHat(player_id);
    if (hat_id == 0 || hat_id > 11)
        return;
    auto it = hat_textures.find(hat_id);
    if (it == hat_textures.end())
        return;
    auto hat_entity = _registry.create();

    _registry.emplace<Components::HatEntity>(hat_entity, player_id);
    _registry.emplace<Components::Position>(hat_entity, 0.0f, 0.0f);
    auto& sprite_comp = _registry.emplace<Components::Sprite>(hat_entity);
    sprite_comp.texture = &it->second;
    sprite_comp.sprite.setTexture(it->second);
    sprite_comp.sprite.setTextureRect(sf::IntRect(0, 0, it->second.getSize().x, it->second.getSize().y));
    sprite_comp.sprite.setScale(0.5f, 0.5f);
    sf::FloatRect bounds = sprite_comp.sprite.getLocalBounds();
    sprite_comp.sprite.setOrigin(bounds.width / 2.0f, bounds.height);
    _registry.emplace<Components::RenderLayer>(hat_entity, Components::RenderLayer::ALWAYS);

    _hats[player_id] = hat_entity;
}

void ECSManager::removeHat(int player_id)
{
    auto it = _hats.find(player_id);
    if (it != _hats.end()) {
        entt::entity hat_entity = it->second;
        if (_registry.valid(hat_entity)) {
            _registry.destroy(hat_entity);
        }
        _hats.erase(it);
    }
}

void ECSManager::clearHats()
{
    for (auto& [player_id, hat_entity] : _hats) {
        if (_registry.valid(hat_entity)) {
            _registry.destroy(hat_entity);
        }
    }
    _hats.clear();
}

entt::entity ECSManager::createPowerUp(int32_t id, float x, float y, uint8_t type, const std::map<uint8_t, const sf::Texture*>& powerup_textures)
{
    auto entity = EntityFactory::createPowerUp(_registry, id, x, y, type, powerup_textures);
    if (entity != entt::null) {
        _powerups[id] = entity;
    }
    return entity;
}

void ECSManager::removePowerUp(int32_t id)
{
    auto it = _powerups.find(id);
    if (it != _powerups.end()) {
        entt::entity entity = it->second;
        _powerups.erase(it);
        if (_registry.valid(entity)) {
            _registry.destroy(entity);
        }
    }
}

void ECSManager::createChargingMissileVisual(int player_id, uint8_t charge_level, const sf::Texture& texture)
{
    removeChargingMissileVisual(player_id);

    auto entity = _registry.create();

    _registry.emplace<Components::Position>(entity, 0.0f, 0.0f);
    _registry.emplace<Components::ChargingMissileVisual>(entity, player_id, charge_level);
    _registry.emplace<Components::RenderLayer>(entity, Components::RenderLayer::GAME_ONLY);

    auto& sprite = _registry.emplace<Components::Sprite>(entity);
    sprite.texture = &texture;
    sprite.sprite.setTexture(texture);
    sprite.total_frames = 8;
    sprite.frame_width = 15;
    sprite.frame_height = 9;
    sprite.scale = 6.0f;
    int line = (charge_level >= 1 && charge_level <= 4) ? (charge_level - 1) : 0;
    sprite.color_offset_y = line * 9;
    sprite.current_frame = 0;
    sprite.sprite.setTextureRect(sf::IntRect(0, sprite.color_offset_y, 15, 9));
    sprite.sprite.setOrigin(sprite.frame_width / 2.0f, sprite.frame_height / 2.0f);
    sprite.sprite.setScale(sprite.scale, sprite.scale);

    _charging_missiles[player_id] = entity;
}

void ECSManager::updateChargingMissileLevel(int player_id, uint8_t charge_level)
{
    auto it = _charging_missiles.find(player_id);
    if (it == _charging_missiles.end()) return;
    auto entity = it->second;
    if (!_registry.valid(entity)) return;
    auto* visual = _registry.try_get<Components::ChargingMissileVisual>(entity);
    auto* sprite = _registry.try_get<Components::Sprite>(entity);

    if (visual && sprite) {
        visual->charge_level = charge_level;
        int line = (charge_level >= 1 && charge_level <= 4) ? (charge_level - 1) : 0;
        sprite->color_offset_y = line * 9;
        sprite->sprite.setTextureRect(sf::IntRect(0, sprite->color_offset_y, 15, 9));
    }
}

void ECSManager::removeChargingMissileVisual(int player_id)
{
    auto it = _charging_missiles.find(player_id);
    if (it != _charging_missiles.end()) {
        entt::entity entity = it->second;
        _charging_missiles.erase(it);
        if (_registry.valid(entity)) {
            _registry.destroy(entity);
        }
    }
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
        float previous_y = pos.y;
        pos.x = x;
        pos.y = y;

        float dy = pos.y - previous_y;
        if (!_registry.any_of<Components::VerticalMovementState>(entity)) {
            _registry.emplace<Components::VerticalMovementState>(entity);
        }
        auto& vms = _registry.get<Components::VerticalMovementState>(entity);

        if (dy < -1.0f) {
            vms.current_direction = Components::VerticalMovementState::Direction::Up;
            vms.target_frame = 4;
        } else if (dy > 1.0f) {
            vms.current_direction = Components::VerticalMovementState::Direction::Down;
            vms.target_frame = 0;
        } else {
            vms.current_direction = Components::VerticalMovementState::Direction::None;
            vms.target_frame = 2;
        }
    }
}

void ECSManager::removePlayerShip(int client_id)
{
    auto entity = getEntityByClientId(client_id);

    if (entity != entt::null && _registry.valid(entity)) {
        _registry.destroy(entity);
        _network_entities.erase(client_id);
    }
    removeHat(client_id);
}

void ECSManager::update(float dt, float window_width, float window_height)
{
    auto charging_view = _registry.view<Components::ChargingMissileVisual, Components::Position>();
    for (auto entity : charging_view) {
        auto& visual = charging_view.get<Components::ChargingMissileVisual>(entity);
        auto& pos = charging_view.get<Components::Position>(entity);
        auto player_entity = getEntityByClientId(visual.owner_player_id);
        if (player_entity != entt::null && _registry.valid(player_entity)) {
            auto* player_pos = _registry.try_get<Components::Position>(player_entity);
            if (player_pos) {
                pos.x = player_pos->x + visual.offset.x;
                pos.y = player_pos->y + visual.offset.y;
            }
        }
    }
    Systems::AnimationSystem::update(_registry);
    Systems::CoralAnimationSystem::update(_registry);
    Systems::BossAnimationSystem::update(_registry);
    Systems::VerticalMovementSystem::update(_registry);
    Systems::MovementSystem::update(_registry, dt);
    Systems::FlashSystem::update(_registry);
    Systems::LaserLifetimeSystem::update(_registry, dt);

    if (window_width > 0 && window_height > 0) {
        Systems::ShopMovementSystem::update(_registry, dt, window_width, window_height);
    }
}

void ECSManager::render(sf::RenderWindow& window, const std::map<int, std::string>& player_names, int filter_mask, bool hide_shop_entities)
{
    Systems::RenderSystem::update(_registry, window, player_names, filter_mask, hide_shop_entities);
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
