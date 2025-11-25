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
    std::optional<std::pair<entt::entity, entt::entity>> check_collision( entt::registry& registry, float proximity_distance )
    {
        auto view1 = registry.view<Tag1, Components::Position>();
        auto view2 = registry.view<Tag2, Components::Position>();

        for (auto entity1 : view1) {
            auto& pos1 = view1.template get<Components::Position>(entity1);
            for (auto entity2 : view2) {
                auto& pos2 = view2.template get<Components::Position>(entity2);
                float dx = pos1.x - pos2.x;
                float dy = pos1.y - pos2.y;
                float distance = std::sqrt(dx * dx + dy * dy);
                if (distance <= proximity_distance) {
                    return std::make_pair(entity1, entity2);
                }
            }
        }
        return std::nullopt;
    }

    template<typename Tag1, typename Tag2>
    std::vector<std::pair<entt::entity, entt::entity>> get_all_collisions( entt::registry& registry, float proximity_distance )
    {
        std::vector<std::pair<entt::entity, entt::entity>> collisions;
        auto view1 = registry.view<Tag1, Components::Position>();
        auto view2 = registry.view<Tag2, Components::Position>();

        for (auto entity1 : view1) {
            auto& pos1 = view1.template get<Components::Position>(entity1);
            for (auto entity2 : view2) {
                auto& pos2 = view2.template get<Components::Position>(entity2);
                float dx = pos1.x - pos2.x;
                float dy = pos1.y - pos2.y;
                float distance = std::sqrt(dx * dx + dy * dy);
                if (distance <= proximity_distance) {
                    collisions.emplace_back(entity1, entity2);
                }
            }
        }
        return collisions;
    }

    template<typename Tag1, typename Tag2>
    bool has_collision( entt::registry& registry, float proximity_distance )
    {
        return check_collision<Tag1, Tag2>(registry, proximity_distance).has_value();
    }

} // namespace CollisionUtils

