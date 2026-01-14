/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** InitController.cpp - Méthodes d'initialisation du GameController
*/

#include "../../include/Controller/GameController.hpp"
#include "../../include/ECS/Components.hpp"
#include <iostream>
#include <set>

void GameController::setupBasicCallbacks()
{
    _client.setPlayerCountCallback([this](int count) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, count]() {
            _player_count = count;
            if (_game) {
                _game->setPlayerCount(count);
            }
        });
    });

    _client.setPlayerNamesCallback([this](const std::map<int, std::string>& names) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, names]() {
            _player_names = names;
        });
    });

    _client.setChatMessageCallback([this](const std::string& message) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, message]() {
            if (_lobby_menu) {
                _lobby_menu->addChatMessage(message);
            }
        });
    });

    _client.setReadyStatesCallback([this](const std::map<int, bool>& ready_states) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, ready_states]() {
            auto& registry = _ecs_manager.getRegistry();
            for (const auto& [client_id, is_ready] : ready_states) {
                auto entity = _ecs_manager.getEntityByClientId(client_id);
                if (entity != entt::null && registry.valid(entity)) {
                    auto* ready_comp = registry.try_get<Components::IsReady>(entity);
                    if (ready_comp)
                        ready_comp->ready = is_ready;
                    else
                        registry.emplace<Components::IsReady>(entity, is_ready);
                }
            }
        });
    });

    _client.setConnectionRefusedCallback([this]() {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this]() {
            _client.stop();
        });
    });
}

void GameController::setupGameplayCallbacks()
{
    _client.setShipsUpdateCallback([this](const std::map<int, ShipData>& ships) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, ships]() {
            std::set<int> current_ids;
            for (const auto& pair : ships) {
                current_ids.insert(pair.second.client_id);
            }
            auto& registry = _ecs_manager.getRegistry();
            auto view = registry.view<Components::NetworkId, Components::Player>();
            std::vector<entt::entity> to_remove;
            for (auto entity : view) {
                auto& net_id = view.get<Components::NetworkId>(entity);
                if (current_ids.find(net_id.id) == current_ids.end()) {
                    to_remove.push_back(entity);
                }
            }
            for (auto entity : to_remove) {
                auto& net_id = registry.get<Components::NetworkId>(entity);
                _ecs_manager.removePlayerShip(net_id.id);
            }
            auto shop_view = registry.view<Components::ShopEntity>();
            bool shop_exists = !shop_view.empty();
            if (!shop_exists && !ships.empty()) {
                _ecs_manager.createShop(_window_width, _window_height * 0.1f, _shop_texture);
            }
            for (const auto& pair : ships) {
                int client_id = pair.second.client_id;
                float x = pair.second.x;
                float y = pair.second.y;
                auto entity = _ecs_manager.getEntityByClientId(client_id);
                if (entity != entt::null && registry.valid(entity)) {
                    _ecs_manager.updatePlayerPosition(client_id, x, y);
                } else {
                    _ecs_manager.createPlayerShip(client_id, x, y, _ship_texture);
                }
            }
        });
    });

    _client.setGameStartCallback([this]() {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this]() {
            handleGameStart();
        });
    });

    _client.setOnMissileSpawn([this](int32_t id, float x, float y, int type, float vx, uint8_t charge_level) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, id, x, y, type, vx, charge_level]() {
            if (type == 1) { _ecs_manager.createMissile(id, x, y, type, vx, _missile1_texture); _sound_manager.playShootSound(); }
            else if (type == 2) { _ecs_manager.createMissile(id, x, y, type, vx, _missile2_texture); _sound_manager.playMissileSound(); _cooldown_display.notifyShoot(type); }
            else if (type == 3) { _ecs_manager.createMissile(id, x, y, type, vx, _missile3_texture); _cooldown_display.notifyShoot(type); }
            else if (type == 4) _ecs_manager.createMissile(id, x, y, type, vx, _boss_missile_texture);
            else if (type == 5) { _ecs_manager.createMissile(id, x, y, type, vx, _laser_texture); _sound_manager.playLaserSound(); _cooldown_display.notifyShoot(type); }
            else if (type == 6) _ecs_manager.createMissile(id, x, y, type, vx, _boss2_missile_texture);
            else if (type == 7) { _ecs_manager.createChargedMissile(id, x, y, vx, charge_level, _charged_missile_texture); _cooldown_display.notifyShoot(type); }
        });
    });

    _client.setOnMissileDispawn([this](int32_t id) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, id]() {
            _ecs_manager.removeMissile(id);
        });
    });

    _client.setOnEnemySpawn([this](int32_t id, float x, float y, uint8_t type) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, id, x, y, type]() {
            _ecs_manager.createEnemy(id, x, y, type, _enemy_textures);
        });
    });

    _client.setOnEnemyUpdate([this](const std::vector<BINARY::EnemyPosition>& enemies) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, enemies]() {
            for (const auto& enemy : enemies) {
                _ecs_manager.updateEnemyPosition(enemy.id, enemy.x, enemy.y);
            }
        });
    });

    _client.setOnEnemyDestroy([this](int32_t id) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, id]() {
            std::cout << "[CLIENT] Enemy destroy callback for ID: " << id << std::endl;
            auto& registry = _ecs_manager.getRegistry();
            auto enemy_entity = _ecs_manager.getEnemyEntity(id);

            if (enemy_entity == entt::null) {
                std::cout << "[CLIENT] Enemy entity is null for ID: " << id << std::endl;
            } else if (!registry.valid(enemy_entity)) {
                std::cout << "[CLIENT] Enemy entity is not valid for ID: " << id << std::endl;
            } else {
                std::cout << "[CLIENT] Enemy entity is valid for ID: " << id << std::endl;
                
                if (!registry.any_of<Components::EnemyTypeComponent>(enemy_entity)) {
                    std::cout << "[CLIENT] Enemy entity has NO EnemyTypeComponent!" << std::endl;
                } else {
                    auto& enemy_type = registry.get<Components::EnemyTypeComponent>(enemy_entity);
                    int type_value = static_cast<int>(enemy_type.type);
                    std::cout << "[CLIENT] Enemy type value: " << type_value << std::endl;
                    
                    if (enemy_type.type == Components::EnemyType::Boss || enemy_type.type == Components::EnemyType::Boss2) {
                        std::cout << "[CLIENT] Boss destroyed, triggering explosion effect." << std::endl;
                        if (registry.any_of<Components::Position>(enemy_entity)) {
                            auto& pos = registry.get<Components::Position>(enemy_entity);
                            _visual_effects_manager.addBossExplosion(pos.x, pos.y);
                            std::cout << "[CLIENT] Boss explosion effect added at (" << pos.x << ", " << pos.y << ")" << std::endl;
                        } else {
                            std::cout << "[CLIENT] Boss has no Position component!" << std::endl;
                        }
                    }
                }
            }
            _ecs_manager.removeEnemy(id);
        });
    });

    _client.setOnBossAnimationStart([this](int32_t boss_id) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, boss_id]() {
            auto& registry = _ecs_manager.getRegistry();
            auto boss_entity = _ecs_manager.getEnemyEntity(boss_id);
            if (boss_entity != entt::null && registry.valid(boss_entity)) {
                if (registry.any_of<Components::BossAnimation>(boss_entity)) {
                    auto& boss_anim = registry.get<Components::BossAnimation>(boss_entity);
                    boss_anim.animation_started = true;
                    std::cout << "[CLIENT] Boss " << boss_id << " animation activated!" << std::endl;
                }
            }
        });
    });

    _client.setOnPowerUpSpawn([this](int32_t id, float x, float y, uint8_t type) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, id, x, y, type]() {
            _ecs_manager.createPowerUp(id, x, y, type, _powerup_textures);
        });
    });

    _client.setOnPowerUpDespawn([this](int32_t id) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, id]() {
            _ecs_manager.removePowerUp(id);
        });
    });

    _client.setOnPowerUpCollect([this](int32_t powerup_id, int32_t player_id) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, powerup_id, player_id]() {
            auto& registry = _ecs_manager.getRegistry();
            auto player_entity = _ecs_manager.getEntityByClientId(player_id);

            auto powerup_view = registry.view<Components::PowerUp, Components::PowerUpTypeComponent>();
            Components::PowerUpType powerup_type = Components::PowerUpType::Heart;
            for (auto pu_entity : powerup_view) {
                if (auto net_id = registry.try_get<Components::NetworkId>(pu_entity)) {
                    if (net_id->id == powerup_id) {
                        auto& type_comp = registry.get<Components::PowerUpTypeComponent>(pu_entity);
                        powerup_type = type_comp.type;
                        break;
                    }
                }
            }

            if (powerup_type == Components::PowerUpType::Heart) {
                if (registry.all_of<Components::Health>(player_entity)) {
                    auto& health = registry.get<Components::Health>(player_entity);
                    health.current = std::min(health.current + 100, health.max);
                }
                if (!registry.any_of<Components::FlashEffect>(player_entity)) {
                    registry.emplace<Components::FlashEffect>(player_entity, 0.3f, sf::Color::Green);
                }
                auto& flash = registry.get<Components::FlashEffect>(player_entity);
                flash.flash_color = sf::Color::Green;
                flash.clock.restart();
                flash.active = true;
                if (registry.any_of<Components::Sprite>(player_entity)) {
                    auto& sprite = registry.get<Components::Sprite>(player_entity);
                    flash.original_color = sprite.sprite.getColor();
                    sprite.sprite.setColor(flash.flash_color);
                }
            } else if (powerup_type == Components::PowerUpType::Shield) {
                if (registry.any_of<Components::PowerUpVisualEffect>(player_entity)) {
                    registry.remove<Components::PowerUpVisualEffect>(player_entity);
                }
                auto& effect = registry.emplace<Components::PowerUpVisualEffect>(player_entity, Components::PowerUpVisualEffect::EffectType::ShieldActive, 5.0f);
                effect.clock.restart();
            } else if (powerup_type == Components::PowerUpType::InstantKill) {
                if (registry.any_of<Components::PowerUpVisualEffect>(player_entity)) {
                    registry.remove<Components::PowerUpVisualEffect>(player_entity);
                }
                auto& effect = registry.emplace<Components::PowerUpVisualEffect>(player_entity, Components::PowerUpVisualEffect::EffectType::InstantKillActive, 5.0f);
                effect.clock.restart();
            } else if (powerup_type == Components::PowerUpType::Nuke) {
                _visual_effects_manager.addNukeExplosion(_window_width, _window_height);
            }
        });
    });
}

void GameController::setupCombatCallbacks()
{
    _client.setOnEnemyHit([this](int32_t enemy_id, int32_t, uint8_t missile_type, int32_t remaining_hp, float x, float y) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, enemy_id, missile_type, remaining_hp, x, y]() {
            auto& registry = _ecs_manager.getRegistry();
            auto enemy_entity = _ecs_manager.getEnemyEntity(enemy_id);
            if (enemy_entity != entt::null && registry.valid(enemy_entity)) {
                if (!registry.any_of<Components::FlashEffect>(enemy_entity)) {
                    registry.emplace<Components::FlashEffect>(enemy_entity, 0.1f, sf::Color::Red);
                }
                auto& flash = registry.get<Components::FlashEffect>(enemy_entity);
                if (registry.any_of<Components::Sprite>(enemy_entity)) {
                    auto& sprite = registry.get<Components::Sprite>(enemy_entity);
                    if (!flash.active) {
                        flash.original_color = sprite.sprite.getColor();
                    }
                    sprite.sprite.setColor(flash.flash_color);
                    flash.active = true;
                    flash.clock.restart();
                }
                if (remaining_hp == 0) {
                    bool is_coral = false;
                    bool is_boss = false;
                    if (registry.any_of<Components::EnemyTypeComponent>(enemy_entity)) {
                        auto& enemy_type = registry.get<Components::EnemyTypeComponent>(enemy_entity);
                        is_coral = (enemy_type.type == Components::EnemyType::ToxicCoral);
                        is_boss = (enemy_type.type == Components::EnemyType::Boss || enemy_type.type == Components::EnemyType::Boss2);
                        if (is_boss) {
                            if (registry.any_of<Components::Position>(enemy_entity)) {
                                auto& pos = registry.get<Components::Position>(enemy_entity);
                                _visual_effects_manager.addBossExplosion(pos.x, pos.y);
                            }
                        }
                    }
                    if (!is_coral && !is_boss) {
                        if (missile_type == 1)  _ecs_manager.createExplosion(x, y, 1, _explode1_texture);
                        else if (missile_type == 2)  _ecs_manager.createExplosion(x, y, 2, _explode2_texture);
                        else if (missile_type == 3) _ecs_manager.createExplosion(x, y, 3, _explode3_texture);
                        else if (missile_type == 4) _ecs_manager.createExplosion(x, y, 3, _explode1_texture);
                        else if (missile_type == 5) _ecs_manager.createExplosion(x, y, 1, _explode1_texture);
                        else if (missile_type == 7) _ecs_manager.createExplosion(x, y, 3, _explode3_texture);
                        if (missile_type > 0 && missile_type < 6) {
                            _sound_manager.playExplosionSound();
                        }
                    }
                    _ecs_manager.removeEnemy(enemy_id);
                }
            }
        });
    });

    _client.setOnPlayerCollision([this](int32_t player_id, int32_t, int32_t remaining_hp, float, float) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, player_id, remaining_hp]() {
            auto& registry = _ecs_manager.getRegistry();
            auto player_entity = _ecs_manager.getEntityByClientId(player_id);
            if (player_entity != entt::null && registry.valid(player_entity)) {
                if (registry.any_of<Components::Health>(player_entity)) {
                    auto& health = registry.get<Components::Health>(player_entity);
                    health.current = remaining_hp;
                } else
                    registry.emplace<Components::Health>(player_entity, remaining_hp);
                if (!registry.any_of<Components::FlashEffect>(player_entity))
                    registry.emplace<Components::FlashEffect>(player_entity, 0.1f, sf::Color::Red);
                auto& flash = registry.get<Components::FlashEffect>(player_entity);
                flash.flash_color = sf::Color::Red;
                if (registry.any_of<Components::Sprite>(player_entity)) {
                    auto& sprite = registry.get<Components::Sprite>(player_entity);
                    if (!flash.active) {
                        flash.original_color = sprite.sprite.getColor();
                    }
                    sprite.sprite.setColor(flash.flash_color);
                    flash.active = true;
                    flash.clock.restart();
                }
            }
        });
    });

    _client.setOnPlayerDeath([this](int32_t player_id, uint8_t missile_type, float x, float y) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, player_id, missile_type, x, y]() {
            auto& registry = _ecs_manager.getRegistry();
            auto player_entity = _ecs_manager.getEntityByClientId(player_id);
            if (player_entity != entt::null && registry.valid(player_entity)) {
                if (!registry.any_of<Components::Dead>(player_entity)) {
                    registry.emplace<Components::Dead>(player_entity);
                }
                if (registry.any_of<Components::Sprite>(player_entity)) {
                    auto& sprite = registry.get<Components::Sprite>(player_entity);
                    sprite.sprite.setColor(sf::Color::Transparent);
                }
                _ecs_manager.removeHat(player_id);
                if (missile_type == 1 ||  missile_type == 0) _ecs_manager.createExplosion(x, y, 1, _explode1_texture);
                else if (missile_type == 2) _ecs_manager.createExplosion(x, y, 2, _explode2_texture);
                else if (missile_type == 3) _ecs_manager.createExplosion(x, y, 3, _explode3_texture);
                else if (missile_type == 7) _ecs_manager.createExplosion(x, y, 3, _explode3_texture);
                if (player_id == _client.getClientId() && _game) {
                    _game->showDeathScreen();
                }
                if (missile_type > 0 && missile_type < 4) {
                    _sound_manager.playExplosionSound();
                }
            }
        });
    });
}

void GameController::setupHatCallbacks()
{
    _client.setOnPlayerHats([this](const std::map<int, uint8_t>& hats) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, hats]() {
            std::cout << "[CLIENT] Received PLAYER_HATS with " << hats.size() << " entries" << std::endl;
            for (const auto& [player_id, hat_id] : hats) {
                std::cout << "[CLIENT] Processing hat for player " << player_id << ": hat_id=" << static_cast<int>(hat_id) << std::endl;
                auto player_entity = _ecs_manager.getEntityByClientId(player_id);
                if (player_entity != entt::null) {
                    auto& registry = _ecs_manager.getRegistry();
                    if (!registry.any_of<Components::HatData>(player_entity)) registry.emplace<Components::HatData>(player_entity, hat_id);
                    else registry.get<Components::HatData>(player_entity).hat_id = hat_id;
                }
                if (hat_id > 0) _ecs_manager.createHat(player_id, hat_id, _hat_textures);
                else _ecs_manager.removeHat(player_id);
            }
        });
    });

    _client.setOnGameInfo([this](uint32_t elapsed_time, int32_t enemies_killed) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, elapsed_time, enemies_killed]() {
            if (_game) {
                _game->updateGameInfo(elapsed_time, enemies_killed);
            }
        });
    });

    _client.setOnFriendlyFireToggle([this](bool enabled) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, enabled]() {
            if (_lobby_menu) {
                _lobby_menu->setFriendlyFireState(enabled);
            }
        });
    });
}

void GameController::setupNetworkCallbacks()
{
    setupBasicCallbacks();
    setupGameplayCallbacks();
    setupCombatCallbacks();
    setupHatCallbacks();
    setupChargedMissileCallbacks();
}

void GameController::setupChargedMissileCallbacks()
{
    _client.setOnChargedMissileStart([this](int32_t player_id, uint8_t charge_level) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, player_id, charge_level]() {
            _ecs_manager.createChargingMissileVisual(player_id, charge_level, _charged_missile_texture);
        });
    });

    _client.setOnChargedMissileUpdate([this](int32_t player_id, uint8_t charge_level) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, player_id, charge_level]() {
            _ecs_manager.updateChargingMissileLevel(player_id, charge_level);
        });
    });

    _client.setOnChargedMissileLaunch([this](int32_t player_id) {
        std::lock_guard<std::mutex> lock(_mutex);
        _pending_actions.push_back([this, player_id]() {
            _ecs_manager.removeChargingMissileVisual(player_id);
        });
    });
}
