/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Systems.cpp - ECS Systems implementation
*/

#include "../../include/ECS/Systems.hpp"
#include "../../include/ECS/Components.hpp"
#include <cmath>
#include <iostream>

namespace Systems {

    void AnimationSystem::update(entt::registry& registry)
    {
        auto view = registry.view<Components::Sprite, Components::Animation>();

        for (auto entity : view) {
            auto& sprite = view.get<Components::Sprite>(entity);
            auto& anim = view.get<Components::Animation>(entity);

            if (sprite.total_frames <= 1 || anim.clock.getElapsedTime().asSeconds() < anim.animation_speed) {
                continue;
            }
            switch (anim.type) {
                case Components::Animation::Type::Loop:
                    // Sheet : 0→1→2→3→4→0→...
                    sprite.current_frame = (sprite.current_frame + 1) % sprite.total_frames;
                    break;
                case Components::Animation::Type::PingPong:
                    // Sheet : 0→1→2→3→4→3→2→1→0→...
                    sprite.current_frame += anim.animation_direction;
                    if (sprite.current_frame >= sprite.total_frames - 1) {
                        sprite.current_frame = sprite.total_frames - 1;
                        anim.animation_direction = -1;
                    } else if (sprite.current_frame <= 0) {
                        sprite.current_frame = 0;
                        anim.animation_direction = 1;
                    }
                    break;
                case Components::Animation::Type::OneShot:
                    if (sprite.current_frame < sprite.total_frames - 1) {
                        sprite.current_frame++;
                    } else {
                        anim.finished = true;
                        if (anim.destroyOnEnd) {
                            registry.destroy(entity);
                            continue;
                        }
                    }
                    break;
            }
            if (!sprite.custom_frames.empty()) {
                if (sprite.current_frame < static_cast<int>(sprite.custom_frames.size())) {
                    sprite.sprite.setTextureRect(sprite.custom_frames[sprite.current_frame]);
                }
            } else {
                sprite.sprite.setTextureRect(sf::IntRect(
                    sprite.current_frame * sprite.frame_width,
                    sprite.color_offset_y,
                    sprite.frame_width,
                    sprite.frame_height
                ));
            }
            anim.clock.restart();
        }
    }

    void RenderSystem::updateHatPositions(entt::registry& registry)
    {
        auto hat_view = registry.view<Components::HatEntity, Components::Position>();
        for (auto hat_entity : hat_view) {
            auto& hat_comp = hat_view.get<Components::HatEntity>(hat_entity);
            auto& hat_pos = hat_view.get<Components::Position>(hat_entity);
            auto player_view = registry.view<Components::NetworkId, Components::Position>();
            for (auto player_entity : player_view) {
                auto& net_id = player_view.get<Components::NetworkId>(player_entity);
                if (net_id.id == hat_comp.owner_client_id) {
                    auto& player_pos = player_view.get<Components::Position>(player_entity);
                    hat_pos.x = player_pos.x + hat_comp.offset.x;
                    hat_pos.y = player_pos.y + hat_comp.offset.y;
                    break;
                }
            }
        }
    }

    void RenderSystem::renderSprites(entt::registry& registry, sf::RenderWindow& window, int filter_mask, bool hide_shop_entities)
    {
        auto view = registry.view<Components::Position, Components::Sprite>();
        for (auto entity : view) {
            if (registry.any_of<Components::HatEntity>(entity)) continue;
            if (registry.any_of<Components::Dead>(entity)) continue;
            if (hide_shop_entities && registry.any_of<Components::ShopEntity>(entity)) continue;
            if (filter_mask != 0 && registry.any_of<Components::RenderLayer>(entity)) {
                auto& layer = registry.get<Components::RenderLayer>(entity);
                if ((layer.visibility_mask & filter_mask) == 0) {
                    continue;
                }
            }
            auto& pos = view.get<Components::Position>(entity);
            auto& sprite_comp = view.get<Components::Sprite>(entity);
            sprite_comp.sprite.setPosition(pos.x, pos.y);
            window.draw(sprite_comp.sprite);
        }
    }

    void RenderSystem::renderHats(entt::registry& registry, sf::RenderWindow& window, int filter_mask)
    {
        auto hat_view = registry.view<Components::HatEntity, Components::Position>();
        for (auto hat_entity : hat_view) {
            if (filter_mask != 0 && registry.any_of<Components::RenderLayer>(hat_entity)) {
                auto& layer = registry.get<Components::RenderLayer>(hat_entity);
                if ((layer.visibility_mask & filter_mask) == 0) {
                    continue;
                }
            }
            if (registry.any_of<Components::Sprite>(hat_entity)) {
                auto& hat_pos = hat_view.get<Components::Position>(hat_entity);
                auto& hat_sprite = registry.get<Components::Sprite>(hat_entity);
                hat_sprite.sprite.setPosition(hat_pos.x, hat_pos.y);
                window.draw(hat_sprite.sprite);
            }
        }
    }

    sf::Color RenderSystem::getPlayerNameColor(entt::registry& registry, entt::entity entity, int filter_mask)
    {
        if (filter_mask == Components::RenderLayer::GAME_ONLY) {
            if (auto effect = registry.try_get<Components::PowerUpVisualEffect>(entity)) {
                if (effect->clock.getElapsedTime().asSeconds() < effect->duration) {
                    if (effect->type == Components::PowerUpVisualEffect::EffectType::ShieldActive) {
                        return sf::Color::Cyan; // Bleu pour shield
                    } else if (effect->type == Components::PowerUpVisualEffect::EffectType::InstantKillActive) {
                        return sf::Color(200, 100, 255); // Violet pour instant kill
                    }
                } else {
                    registry.remove<Components::PowerUpVisualEffect>(entity);
                }
            }
            return sf::Color::White;
        } else {
            auto* ready_comp = registry.try_get<Components::IsReady>(entity);
            return (ready_comp && ready_comp->ready) ? sf::Color::Green : sf::Color::Red;
        }
    }

    void RenderSystem::renderPlayerName(sf::RenderWindow& window, const std::string& name, const Components::Position& pos, const Components::Sprite& sprite, sf::Color color, sf::Font& font)
    {
        sf::Text name_text;
        name_text.setFont(font);
        name_text.setString(name);
        name_text.setCharacterSize(14);
        name_text.setFillColor(color);
        name_text.setOutlineColor(sf::Color::Black);
        name_text.setOutlineThickness(1);
        sf::FloatRect textRect = name_text.getLocalBounds();
        name_text.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
        // Position ajustée car le sprite est maintenant centré
        float sprite_height = sprite.frame_height * sprite.scale;
        name_text.setPosition(pos.x, pos.y - sprite_height / 2.0f - 15.0f);
        window.draw(name_text);
    }

    void RenderSystem::renderPlayerHealth(sf::RenderWindow& window, entt::registry& registry, entt::entity entity, const Components::Position& pos, const Components::Sprite& sprite, sf::Font& font)
    {
        auto* health = registry.try_get<Components::Health>(entity);
        if (!health) return;

        sf::Text hp_text;
        hp_text.setFont(font);
        hp_text.setString(std::to_string(health->current) + " HP");
        hp_text.setCharacterSize(12);
        hp_text.setFillColor(sf::Color::White);
        hp_text.setOutlineColor(sf::Color::Black);
        hp_text.setOutlineThickness(1);
        sf::FloatRect hpRect = hp_text.getLocalBounds();
        hp_text.setOrigin(hpRect.left + hpRect.width / 2.0f, hpRect.top + hpRect.height / 2.0f);
        // Position ajustée car le sprite est maintenant centré
        float sprite_height = sprite.frame_height * sprite.scale;
        hp_text.setPosition(pos.x, pos.y + sprite_height / 2.0f + 10.0f);
        window.draw(hp_text);
    }

    void RenderSystem::renderPlayerInfo(entt::registry& registry, sf::RenderWindow& window, const std::map<int, std::string>& player_names, int filter_mask, sf::Font& font)
    {
        auto view = registry.view<Components::Position, Components::Sprite>();
        for (auto entity : view) {
            if (!registry.any_of<Components::NetworkId>(entity)) continue;
            if (registry.any_of<Components::Dead>(entity)) continue;
            if (filter_mask != 0 && registry.any_of<Components::RenderLayer>(entity)) {
                auto& layer = registry.get<Components::RenderLayer>(entity);
                if ((layer.visibility_mask & filter_mask) == 0) {
                    continue;
                }
            }
            auto& pos = view.get<Components::Position>(entity);
            auto& sprite_comp = view.get<Components::Sprite>(entity);
            auto& net_id = registry.get<Components::NetworkId>(entity);
            auto it = player_names.find(net_id.id);
            if (it == player_names.end()) continue;

            sf::Color name_color = getPlayerNameColor(registry, entity, filter_mask);
            renderPlayerName(window, it->second, pos, sprite_comp, name_color, font);

            if (filter_mask == Components::RenderLayer::GAME_ONLY && registry.any_of<Components::Player>(entity)) {
                renderPlayerHealth(window, registry, entity, pos, sprite_comp, font);
            }
        }
    }

    void RenderSystem::update(entt::registry& registry, sf::RenderWindow& window, const std::map<int, std::string>& player_names, int filter_mask, bool hide_shop_entities)
    {
        static sf::Font font;
        static bool font_loaded = false;
        if (!font_loaded) {
            if (font.loadFromFile("assets/font/arial.ttf"))
                font_loaded = true;
        }

        updateHatPositions(registry);
        renderSprites(registry, window, filter_mask, hide_shop_entities);
        renderHats(registry, window, filter_mask);
        renderPlayerInfo(registry, window, player_names, filter_mask, font);
    }

    void ShopMovementSystem::update(entt::registry& registry, float dt, float window_width, float window_height)
    {
        (void)window_height;
        auto view = registry.view<Components::Position, Components::ShopEntity, Components::Sprite>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            auto& shop = view.get<Components::ShopEntity>(entity);
            auto& sprite = view.get<Components::Sprite>(entity);

            shop.movement_time += dt;
            pos.x += shop.horizontal_speed * dt;
            float wave_amplitude = 30.0f;
            float wave_frequency = 3.0f;
            pos.y = shop.base_y + std::sin(shop.movement_time * wave_frequency) * wave_amplitude;
            float sprite_width = sprite.frame_width * sprite.scale;
            if (pos.x > window_width) {
                pos.x = -sprite_width;
            } else if (pos.x + sprite_width < 0) {
                pos.x = window_width;
            }
        }
    }

    void MovementSystem::update(entt::registry& registry, float dt)
    {
        auto view = registry.view<Components::Position, Components::Velocity>();

        for (auto entity : view) {
            auto& pos = view.get<Components::Position>(entity);
            const auto& vel = view.get<Components::Velocity>(entity);
            pos.x += vel.vx * dt;
            pos.y += vel.vy * dt;
        }
    }

    void PlayerShipAnimationSystem::update(entt::registry& registry, float vertical_input, int client_id)
    {
        auto view = registry.view<Components::Sprite, Components::VerticalMovementState, Components::Player, Components::NetworkId>();
        Components::VerticalMovementState::Direction new_direction;

        for (auto entity : view) {
            auto& net_id = view.get<Components::NetworkId>(entity);
            if (net_id.id != client_id) { continue; }
            auto& sprite = view.get<Components::Sprite>(entity);
            auto& vms = view.get<Components::VerticalMovementState>(entity);
            new_direction = Components::VerticalMovementState::Direction::None;
            if (vertical_input < -0.1f)
                new_direction = Components::VerticalMovementState::Direction::Up;
            else if (vertical_input > 0.1f)
                new_direction = Components::VerticalMovementState::Direction::Down;
            int new_target_frame = sprite.current_frame;
            if (new_direction == Components::VerticalMovementState::Direction::Up)
                new_target_frame = 4;
            else if (new_direction == Components::VerticalMovementState::Direction::Down)
                new_target_frame = 0;
            else
                new_target_frame = 2;
            vms.target_frame = new_target_frame;
            vms.current_direction = new_direction;
            if (vms.transition_clock.getElapsedTime().asSeconds() >= vms.transition_speed) {
                if (sprite.current_frame < vms.target_frame)
                    sprite.current_frame++;
                else if (sprite.current_frame > vms.target_frame)
                    sprite.current_frame--;
                sprite.sprite.setTextureRect(sf::IntRect(
                    sprite.current_frame * sprite.frame_width,
                    sprite.color_offset_y,
                    sprite.frame_width,
                    sprite.frame_height
                ));
                vms.transition_clock.restart();
            }
            vms.previous_direction = vms.current_direction;
        }
    }

    void VerticalMovementSystem::update(entt::registry& registry)
    {
        auto view = registry.view<Components::Sprite, Components::VerticalMovementState>();

        for (auto entity : view) {
            auto& sprite = view.get<Components::Sprite>(entity);
            auto& vms = view.get<Components::VerticalMovementState>(entity);

            if (vms.transition_clock.getElapsedTime().asSeconds() >= vms.transition_speed) {
                if (sprite.current_frame < vms.target_frame)
                    sprite.current_frame++;
                else if (sprite.current_frame > vms.target_frame)
                    sprite.current_frame--;
                sprite.sprite.setTextureRect(sf::IntRect(
                    sprite.current_frame * sprite.frame_width,
                    sprite.color_offset_y,
                    sprite.frame_width,
                    sprite.frame_height
                ));
                vms.transition_clock.restart();
            }
            vms.previous_direction = vms.current_direction;
        }
    }

    void FlashSystem::update(entt::registry& registry)
    {
        auto view = registry.view<Components::Sprite, Components::FlashEffect>();

        for (auto entity : view) {
            auto& sprite = view.get<Components::Sprite>(entity);
            auto& flash = view.get<Components::FlashEffect>(entity);

            if (flash.active) {
                float elapsed = flash.clock.getElapsedTime().asSeconds();
                if (elapsed >= flash.duration) {
                    sprite.sprite.setColor(flash.original_color);
                    flash.active = false;
                } else {
                    float t = elapsed / flash.duration;
                    sf::Color current_color(
                        static_cast<sf::Uint8>(flash.flash_color.r + (flash.original_color.r - flash.flash_color.r) * t),
                        static_cast<sf::Uint8>(flash.flash_color.g + (flash.original_color.g - flash.flash_color.g) * t),
                        static_cast<sf::Uint8>(flash.flash_color.b + (flash.original_color.b - flash.flash_color.b) * t),
                        255
                    );
                    sprite.sprite.setColor(current_color);
                }
            }
        }
    }

    void CoralAnimationSystem::update(entt::registry& registry)
    {
        auto view = registry.view<Components::Sprite, Components::CoralAnimation>();

        for (auto entity : view) {
            auto& sprite = view.get<Components::Sprite>(entity);
            auto& coral_anim = view.get<Components::CoralAnimation>(entity);

            if (coral_anim.clock.getElapsedTime().asSeconds() < coral_anim.animation_speed) {
                continue;
            }
            if (coral_anim.current_step < 5) {
                coral_anim.current_step++;
            } else {
                coral_anim.current_step = (coral_anim.current_step == 5) ? 6 : 5;
            }
            int frame_to_display;
            if (coral_anim.current_step < 5) {
                frame_to_display = coral_anim.current_step;
            } else {
                frame_to_display = (coral_anim.current_step == 5) ? 3 : 4;
            }
            int y_offset = (coral_anim.orientation == ::Components::CoralOrientation::Up) ? 25 : 0;

            sprite.sprite.setTextureRect(sf::IntRect(
                frame_to_display * sprite.frame_width,
                y_offset,
                sprite.frame_width,
                sprite.frame_height
            ));

            coral_anim.clock.restart();
        }
    }

    void BossAnimationSystem::update(entt::registry& registry)
    {
        auto view = registry.view<Components::Sprite, Components::BossAnimation>();

        for (auto entity : view) {
            auto& sprite = view.get<Components::Sprite>(entity);
            auto& boss_anim = view.get<Components::BossAnimation>(entity);

            if (!boss_anim.animation_started) {
                sprite.sprite.setTextureRect(sf::IntRect(0, 0, sprite.frame_width, sprite.frame_height));
                continue;
            }

            if (boss_anim.clock.getElapsedTime().asSeconds() < boss_anim.animation_speed) {
                continue;
            }
            if (!boss_anim.initial_done) {
                boss_anim.current_step++;
                if (boss_anim.current_step >= 7) {
                    boss_anim.initial_done = true;
                    boss_anim.direction = -1;
                }
            } else {
                boss_anim.current_step += boss_anim.direction;
                if (boss_anim.current_step >= 7) {
                    boss_anim.current_step = 7;
                    boss_anim.direction = -1;
                } else if (boss_anim.current_step <= 1) {
                    boss_anim.current_step = 1;
                    boss_anim.direction = 1;
                }
            }

            sprite.sprite.setTextureRect(sf::IntRect(
                boss_anim.current_step * sprite.frame_width,
                0,
                sprite.frame_width,
                sprite.frame_height
            ));

            boss_anim.clock.restart();
        }
    }

    void LaserLifetimeSystem::update(entt::registry& registry, float deltaTime)
    {
        auto view = registry.view<Components::LaserLifetime>();
        std::vector<entt::entity> lasers_to_destroy;

        for (auto entity : view) {
            auto& lifetime = view.get<Components::LaserLifetime>(entity);
            lifetime.spawn_time += deltaTime;
            if (lifetime.spawn_time >= 0.5f) {
                lasers_to_destroy.push_back(entity);
            }
        }
        for (auto entity : lasers_to_destroy) {
            registry.destroy(entity);
        }
    }

} // namespace Systems