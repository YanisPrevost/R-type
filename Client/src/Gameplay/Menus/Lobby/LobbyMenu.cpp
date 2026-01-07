/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** LobbyMenu.cpp
*/

#include "../../../../include/Gameplay/Menus/LobbyMenu.hpp"
#include "../../../../include/ECS/Components.hpp"
#include "../../../../include/Utils/CollisionUtils.hpp"
#include "../../../../include/Network/ManageClient.hpp"
#include <iostream>
#include <algorithm>

LobbyMenu::LobbyMenu(unsigned int width, unsigned int height) :
    BaseMenu(width, height),
    _chat_input("assets/button/chat_input.png", _arial, 18, 28),
    _ready_button("assets/button/ready.png", "assets/button/ready_hover.png", "Ready"),
    _friendly_fire_toggle("assets/button/ff_ally_off.png", "assets/button/ff_ally_off.png", "FF: OFF")

{
    _player_count = 1;
    _is_shop_open = false;
    _is_hovering_shop = false;
    _is_sending_message = false;
    _friendly_fire_enabled = false;
    _client = nullptr;
    _current_shop_entity = entt::null;
    loadResources();
    updatePositions(width, height);
    updateInfo();
}

LobbyMenu::~LobbyMenu()
{
}

void LobbyMenu::loadResources()
{
    if (!_bg_texture.loadFromFile("assets/background/lobby_bg.png"))
        std::cerr << "Erreur: Impossible de charger lobby_bg.png" << std::endl;
    if (!_shop_hover_texture.loadFromFile("assets/spaceship/shop/ship_skin_hover.png"))
        std::cerr << "Erreur: Impossible de charger ship_skin_hover.png" << std::endl;

    if (!_ready_normal_texture.loadFromFile("assets/button/ready.png"))
        std::cerr << "Erreur: Impossible de charger ready.png" << std::endl;
    if (!_ready_ready_texture.loadFromFile("assets/button/ready_ready.png"))
        std::cerr << "Erreur: Impossible de charger ready_ready.png" << std::endl;
    if (!_ready_ready_hover_texture.loadFromFile("assets/button/ready_ready_hover.png"))
        std::cerr << "Erreur: Impossible de charger ready_ready_hover.png" << std::endl;
    if (!_ready_normal_hover_texture.loadFromFile("assets/button/ready_hover.png"))
        std::cerr << "Erreur: Impossible de charger ready_hover.png" << std::endl;

    if (!_friendly_fire_on_texture.loadFromFile("assets/button/ff_ally_on.png"))
        std::cerr << "Erreur: Utilisation de texture par défaut pour FF ON" << std::endl;
    if (!_friendly_fire_off_texture.loadFromFile("assets/button/ff_ally_off.png"))
        std::cerr << "Erreur: Utilisation de texture par défaut pour FF OFF" << std::endl;

    if (!_chat_bg_texture.loadFromFile("assets/background/chat_overlay.png"))
        std::cerr << "Erreur: Impossible de charger chat_overlay.png" << std::endl;
    _bg_sprite.setTexture(_bg_texture);
    _info_text.setFont(_arial);
    _info_text.setFillColor(sf::Color::White);

    _ready_count_text.setFont(_retro);
    _ready_count_text.setCharacterSize(24);
    _ready_count_text.setFillColor(sf::Color::White);
    _ready_count_text.setOutlineColor(sf::Color::Black);
    _ready_count_text.setOutlineThickness(2);
    _shop_ui.setPosition(sf::Vector2f(_window_width / 2.0f - _window_width / 3.0f, _window_height / 2.0f - _window_height / 2.5f));
    _chat_bg.setTexture(_chat_bg_texture);
    _chat_bg.setScale(1.5f, 1.5f);
    sf::FloatRect chatBounds = _chat_bg.getLocalBounds();
    _chat_bg.setOrigin(chatBounds.left + chatBounds.width, chatBounds.top + chatBounds.height);
    _chat_input.setSpriteScale(sf::Vector2f(0.35f, 0.2f));
    _chat_input.setPlaceholder("Type message...");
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
    _ready_button.setSize(sf::Vector2f(width * 0.2f, height * 0.1f));
    _ready_button.setPosition(sf::Vector2f(width * 0.4f, height * 0.8f));
    _chat_bg.setPosition(static_cast<float>(width), static_cast<float>(height));
    _chat_input.setPosition(sf::Vector2f{_chat_bg.getPosition().x - 390, _chat_bg.getPosition().y - 70});
    float chatTop = _chat_bg.getPosition().y - _chat_bg.getGlobalBounds().height;
    _friendly_fire_toggle.setSize(sf::Vector2f(width * 0.19f, height * 0.08f));
    _friendly_fire_toggle.setPosition(sf::Vector2f(width * 0.8f, chatTop - height * 0.12f));
}

void LobbyMenu::checkCollisions(entt::registry& registry, int local_client_id)
{
    auto player_view = registry.view<Components::Player, Components::Sprite, Components::NetworkId>();
    auto shop_view = registry.view<Components::ShopEntity, Components::Sprite>();
    bool local_player_colliding = false;
    entt::entity colliding_shop_entity = entt::null;

    if (_is_sending_message) {
        _is_hovering_shop = false;
        _current_shop_entity = entt::null;
        for (auto shop_entity : shop_view) {
            updateShopTexture(registry, shop_entity, false);
        }
        return;
    }

    for (auto player_entity : player_view) {
        auto& player_net_id = player_view.get<Components::NetworkId>(player_entity);
        if (player_net_id.id != local_client_id) { continue; }
        auto& player_sprite = player_view.get<Components::Sprite>(player_entity);
        for (auto shop_entity : shop_view) {
            auto& shop_sprite = shop_view.get<Components::Sprite>(shop_entity);
            if (player_sprite.sprite.getGlobalBounds().intersects(shop_sprite.sprite.getGlobalBounds())) {
                local_player_colliding = true;
                colliding_shop_entity = shop_entity;
                break;
            }
        }
        if (local_player_colliding) { break; }
    }

    if (local_player_colliding && colliding_shop_entity != entt::null) {
        _is_hovering_shop = true;
        _current_shop_entity = colliding_shop_entity;
        updateShopTexture(registry, colliding_shop_entity, true);
    } else {
        _is_hovering_shop = false;
        for (auto shop_entity : shop_view) {
            updateShopTexture(registry, shop_entity, false);
        }
    }
}

void LobbyMenu::render(sf::RenderWindow& window, entt::registry& registry, int local_client_id)
{
    checkCollisions(registry, local_client_id);
    updateReadyCount(registry);

    if (_shop_ui.hasHatChanged()) {
        std::string hatPath = _shop_ui.getEquippedHatPath();
        auto view = registry.view<Components::Player, Components::NetworkId, Components::HatData>();
        for (auto entity : view) {
            auto& netId = view.get<Components::NetworkId>(entity);
            if (netId.id == local_client_id) {
                auto& hat_data = view.get<Components::HatData>(entity);
                if (hatPath.empty()) {
                    hat_data.hat_id = 0;
                    if (_client) {
                        std::map<int, uint8_t> my_hat;
                        my_hat[local_client_id] = 0;
                        _client->sendPlayerHats(my_hat);
                    }
                } else {
                    size_t last_slash = hatPath.find_last_of("/\\");
                    size_t dot = hatPath.find_last_of(".");
                    if (last_slash != std::string::npos && dot != std::string::npos) {
                        std::string filename = hatPath.substr(last_slash + 1, dot - last_slash - 1);
                        try {
                            if (filename.substr(0, 3) == "hat") {
                                filename = filename.substr(3);
                            }
                            uint8_t hat_id = static_cast<uint8_t>(std::stoi(filename));
                            hat_data.hat_id = hat_id;
                            if (_client) {
                                std::map<int, uint8_t> my_hat;
                                my_hat[local_client_id] = hat_id;
                                _client->sendPlayerHats(my_hat);
                            }
                        } catch (...) {
                            hat_data.hat_id = 0;
                        }
                    }
                }
            }
        }
    }

    window.draw(_bg_sprite);
    window.draw(_info_text);
    window.draw(_ready_count_text);
    if (_is_shop_open) {
        _shop_ui.update(window);
        _shop_ui.render(window);
    }
    _ready_button.render(window);
    if (isCurrentPlayerHost(registry)) {
        _friendly_fire_toggle.render(window);
    }
    window.draw(_chat_bg);
    renderChatMessages(window);
    _chat_input.render(window);
}

bool LobbyMenu::isCurrentPlayerHost(entt::registry& registry) const
{
    if (!_client) return false;

    int current_client_id = _client->getClientId();
    int lowest_id = current_client_id;

    auto view = registry.view<Components::Player, Components::NetworkId>();
    for (auto entity : view) {
        const auto& net_id = view.get<Components::NetworkId>(entity);
        if (net_id.id < lowest_id) {
            lowest_id = net_id.id;
        }
    }

    return current_client_id == lowest_id;
}

void LobbyMenu::render(sf::RenderWindow& window)
{
    window.draw(_bg_sprite);
    window.draw(_info_text);
    window.draw(_ready_count_text);
    if (_is_shop_open) {
        _shop_ui.update(window);
        _shop_ui.render(window);
    }
    _ready_button.render(window);
    _friendly_fire_toggle.render(window);
    window.draw(_chat_bg);
    renderChatMessages(window);
    _chat_input.render(window);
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

void LobbyMenu::updateReadyCount(entt::registry& registry)
{
    int ready_count = 0;
    int total_count = 0;

    auto view = registry.view<Components::Player, Components::NetworkId>();
    for (auto entity : view) {
        total_count++;
        auto* ready_comp = registry.try_get<Components::IsReady>(entity);
        if (ready_comp && ready_comp->ready) {
            ready_count++;
        }
    }

    std::string ready_info = "Players Ready: " + std::to_string(ready_count) + " / " + std::to_string(total_count);
    _ready_count_text.setString(ready_info);
    sf::FloatRect bounds = _ready_count_text.getLocalBounds();
    _ready_count_text.setPosition(_window_width - bounds.width - 10, 10);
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

void LobbyMenu::handleShopInteraction(entt::registry& registry, sf::Event::KeyEvent key)
{
    // Touche E pour ouvrir/fermer le shop
    if (key.code == sf::Keyboard::E) {
        if (_current_shop_entity == entt::null || !registry.valid(_current_shop_entity)) {
            return;
        }
        auto& component = registry.get<Components::ShopEntity>(_current_shop_entity);
        if (_is_hovering_shop && !_is_shop_open) {
            _is_shop_open = true;
            _ready_button.setVisible(false);
            _shop_ui.openShop();
            component.horizontal_speed = 0.0f;

        } else if (_is_shop_open) {
            _is_shop_open = false;
            _ready_button.setVisible(true);
            _shop_ui.closeShop();
            component.horizontal_speed = -50.0f;
        }
    }
}

int LobbyMenu::handleClick(int x, int y, entt::registry& registry)
{
    if (_is_shop_open) {
        _shop_ui.handleClick(x, y);
        return 0;
    }
    if (_ready_button.isClicked(x, y)) return 1;
    if (isCurrentPlayerHost(registry) && _friendly_fire_toggle.isClicked(x, y)) {
        toggleFriendlyFire();
        return 0;
    }
    return 0;
}

bool LobbyMenu::handleHover(int x, int y, entt::registry& registry)
{
    bool readyHover = _ready_button.isHovered(x, y);
    bool ffHover = false;
    if (isCurrentPlayerHost(registry)) {
        ffHover = _friendly_fire_toggle.isHovered(x, y);
    }
    bool chatHover = _chat_input.isHovered(x, y);

    _ready_button.applyHover(readyHover);
    if (isCurrentPlayerHost(registry)) {
        _friendly_fire_toggle.applyHover(ffHover);
    }
    _chat_input.applyHover(chatHover);

    return readyHover || ffHover || chatHover;
}

void LobbyMenu::addChatMessage(const std::string& message)
{
    ChatMessage msg;
    msg.message = message;
    _chat_messages.push_back(msg);

    if (_chat_messages.size() > MAX_MESSAGES) {
        _chat_messages.pop_front();
    }
}

void LobbyMenu::renderChatMessages(sf::RenderWindow& window)
{
    float start_x = _chat_input.getPosition().x;
    float start_y = _chat_input.getPosition().y - 45.0f;
    float line_height = 28.0f;

    int message_index = 0;
    for (const auto& chat_msg : _chat_messages) {
        sf::Text message_text;
        message_text.setFont(_arial);
        message_text.setString(chat_msg.message);
        message_text.setCharacterSize(18);
        message_text.setFillColor(sf::Color::White);
        message_text.setOutlineColor(sf::Color::Black);
        message_text.setOutlineThickness(1);

        float y_position = start_y - ((_chat_messages.size() - 1 - message_index) * line_height);
        message_text.setPosition(start_x, y_position);
        window.draw(message_text);
        message_index++;
    }
}

void LobbyMenu::handleChatInput(sf::Uint32 unicode)
{
    if (_just_opened) {
        _just_opened = false;
        return;
    }
    if (_chat_input.isActive()) {
        if (unicode == 13 || unicode == 10) {  // Enter key (CR or LF)
            sendChatMessage();
        } else {
            _chat_input.handleInput(unicode);
        }
    }
}

void LobbyMenu::handleChatClick(int x, int y)
{
    if (_chat_input.isClicked(x, y)) {
        _chat_input.setActive(true);
        _is_sending_message = true;
    } else {
        _chat_input.setActive(false);
        _is_sending_message = false;
    }
}

void LobbyMenu::sendChatMessage()
{
    std::string message = _chat_input.getValue();

    if (message.empty() || message == "Type message...") {
        _chat_input.setActive(false);
        _is_sending_message = false;
        return;
    }

    if (_client) {
        _client->sendChatMessage(message);
    } else {
        std::cerr << "[ERROR] Client non initialisé pour l'envoi de messages" << std::endl;
    }

    _chat_input.clear();
    _chat_input.setActive(false);
    _is_sending_message = false;
}

void LobbyMenu::activateChat()
{
    _chat_input.setActive(true);
    _is_sending_message = true;
    _just_opened = true;
}

void LobbyMenu::setReadyState(bool is_ready)
{
    if (is_ready) {
        _ready_button.setTexture(_ready_ready_texture);
        _ready_button.changehooverTexture(_ready_ready_hover_texture);
    } else {
        _ready_button.setTexture(_ready_normal_texture);
        _ready_button.changehooverTexture(_ready_normal_hover_texture);
    }
}
void LobbyMenu::toggleFriendlyFire()
{
    _friendly_fire_enabled = !_friendly_fire_enabled;
    if (_friendly_fire_enabled) {
        _friendly_fire_toggle.setTexture(_friendly_fire_on_texture);
        _friendly_fire_toggle.changehooverTexture(_friendly_fire_on_texture);
    } else {
        _friendly_fire_toggle.setTexture(_friendly_fire_off_texture);
        _friendly_fire_toggle.changehooverTexture(_friendly_fire_off_texture);
    }
    if (_client) {
        _client->sendFriendlyFireToggle(_friendly_fire_enabled);
    }
}

void LobbyMenu::setFriendlyFireState(bool enabled)
{
    _friendly_fire_enabled = enabled;
    if (_friendly_fire_enabled) {
        _friendly_fire_toggle.setTexture(_friendly_fire_on_texture);
        _friendly_fire_toggle.changehooverTexture(_friendly_fire_on_texture);
    } else {
        _friendly_fire_toggle.setTexture(_friendly_fire_off_texture);
        _friendly_fire_toggle.changehooverTexture(_friendly_fire_off_texture);
    }
}