/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** CollisionUtils.hpp - Generic collision detection system
*/

#pragma once

#include <entt.hpp>
#include <optional>
#include <utility>
#include <vector>
#include <cmath>
#include "../ECS/Components.hpp"

namespace CollisionUtils {

    template<typename Tag1, typename Tag2>
    std::optional<std::pair<entt::entity, entt::entity>> check_collision( entt::registry& registry )
    {
        auto view1 = registry.view<Tag1, Components::Sprite>();
        auto view2 = registry.view<Tag2, Components::Sprite>();

        for (auto entity1 : view1) {
            auto& sprite1 = view1.template get<Components::Sprite>(entity1);
            for (auto entity2 : view2) {
                auto& sprite2 = view2.template get<Components::Sprite>(entity2);
                if (sprite1.sprite.getGlobalBounds().intersects(sprite2.sprite.getGlobalBounds())) {
                    return std::make_pair(entity1, entity2);
                }
            }
        }
        return std::nullopt;
    }

    template<typename Tag1, typename Tag2>
    std::vector<std::pair<entt::entity, entt::entity>> get_all_collisions( entt::registry& registry ) {

        std::vector<std::pair<entt::entity, entt::entity>> collisions;
        auto view1 = registry.view<Tag1, Components::Sprite>();
        auto view2 = registry.view<Tag2, Components::Sprite>();

        for (auto entity1 : view1) {
            auto& sprite1 = view1.template get<Components::Sprite>(entity1);
            for (auto entity2 : view2) {
                auto& sprite2 = view2.template get<Components::Sprite>(entity2);
                if (sprite1.sprite.getGlobalBounds().intersects(sprite2.sprite.getGlobalBounds())) {
                    collisions.emplace_back(entity1, entity2);
                }
            }
        }
        return collisions;
    }

    template<typename Tag1, typename Tag2>
    bool has_collision( entt::registry& registry )
    {
        return check_collision<Tag1, Tag2>(registry).has_value();
    }

} // namespace CollisionUtils

