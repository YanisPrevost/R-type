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
#include <deque>
#include <entt.hpp>
#include "BaseMenu.hpp"
#include "../../Utils/CollisionUtils.hpp"
#include "../../Elements/TextInputField.hpp"
#include "../../Elements/ShopUI.hpp"

class ManageClient;  // Forward declaration

class LobbyMenu : public BaseMenu {
    private:
        std::map<entt::entity, const sf::Texture*> _original_shop_textures;
        entt::entity _current_shop_entity;

        sf::Texture _shop_hover_texture;
        sf::Texture _ready_ready_texture;
        sf::Texture _ready_normal_texture;
        sf::Texture _ready_normal_hover_texture;
        sf::Texture _ready_ready_hover_texture;
        sf::Texture _friendly_fire_on_texture;
        sf::Texture _friendly_fire_off_texture;
        sf::Texture _bg_texture;
        sf::Sprite _bg_sprite;
        sf::Text _info_text;
        sf::Text _ready_count_text;
        sf::Sprite _chat_bg;
        sf::Texture _chat_bg_texture;
        ShopUI _shop_ui;

        struct ChatMessage {
            std::string message;
        };

        std::deque<ChatMessage> _chat_messages;
        static const int MAX_MESSAGES = 13;
        TextInputField _chat_input;

        Button _ready_button;
        Button _friendly_fire_toggle;

        bool _is_shop_open;
        bool _is_hovering_shop;
        bool _is_sending_message;
        bool _just_opened{false};
        bool _friendly_fire_enabled;
        int _player_count;
        ManageClient* _client;

        bool isCurrentPlayerHost(entt::registry& registry) const;

    public:
        LobbyMenu(unsigned int width, unsigned int height);
        ~LobbyMenu() override;
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void checkCollisions(entt::registry& registry, int local_client_id);
        void render(sf::RenderWindow& window) override;
        void render(sf::RenderWindow& window, entt::registry& registry, int local_client_id);
        void setPlayerCount(int count);
        void updateInfo();
        void updateReadyCount(entt::registry& registry);
        void updateShopTexture(entt::registry& registry, entt::entity shop_entity, bool is_colliding);
        void handleShopInteraction(entt::registry& registry, sf::Event::KeyEvent key);
        bool isShopOpen() const { return _is_shop_open; }
        bool isSendingMessage() const { return _is_sending_message; }
        bool isHoveringShop() const { return _is_hovering_shop; }

        // Chat methods
        void addChatMessage(const std::string& message);
        void renderChatMessages(sf::RenderWindow& window);
        void handleChatInput(sf::Uint32 unicode);
        void handleChatClick(int x, int y);
        void sendChatMessage();
        void activateChat();
        void setClient(ManageClient* client) { _client = client; }
        void setReadyState(bool is_ready);
        void clearChat() { _chat_messages.clear(); }
        void setShopOpen(bool open) { _is_shop_open = open; _just_opened = open; }
        bool isFriendlyFireEnabled() const { return _friendly_fire_enabled; }
        void toggleFriendlyFire();
        void setFriendlyFireState(bool enabled);

        int handleClick(int x, int y, entt::registry& registry);
        bool handleHover(int x, int y, entt::registry& registry);
};
