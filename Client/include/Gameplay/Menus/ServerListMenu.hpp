/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** ServerListMenu.hpp
*/

#pragma once

#include "BaseMenu.hpp"
#include "../../Elements/Button.hpp"
#include "../../Elements/TextInputField.hpp"
#include "../../Network/ManageClient.hpp"
#include "../../../Common/BinaryProtocol.hpp"
#include <vector>
#include <memory>

class ServerListMenu : public BaseMenu {
    public:
        ServerListMenu(unsigned int width, unsigned int height, ManageClient& network);
        ~ServerListMenu() override = default;

        void render(sf::RenderWindow& window) override;
        void updatePositions(unsigned int width, unsigned int height) override;
        uint16_t handleEvents(sf::Event& event, sf::RenderWindow& window);
        void refreshLobbyList();
        void onLobbyListReceived(const std::vector<BINARY::LobbyInfo>& lobbies);
        void onLobbyCreated(uint16_t port);

    private:
        struct SimpleButton {
            sf::RectangleShape shape;
            sf::Text text;
            
            void setup(const std::string& label, const sf::Font& font, const sf::Vector2f& size) {
                shape.setSize(size);
                shape.setFillColor(sf::Color(50, 50, 50));
                shape.setOutlineThickness(2);
                shape.setOutlineColor(sf::Color::White);
                
                text.setFont(font);
                text.setString(label);
                text.setCharacterSize(20);
                text.setFillColor(sf::Color::White);
            }

            void setPosition(const sf::Vector2f& pos) {
                shape.setPosition(pos);
                sf::FloatRect textRect = text.getLocalBounds();
                text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
                text.setPosition(pos.x + shape.getSize().x/2.0f, pos.y + shape.getSize().y/2.0f);
            }

            void render(sf::RenderWindow& window) {
                window.draw(shape);
                window.draw(text);
            }

            bool isClicked(int x, int y) {
                return shape.getGlobalBounds().contains(x, y);
            }

            void update(int x, int y) {
                if (shape.getGlobalBounds().contains(x, y)) {
                    shape.setFillColor(sf::Color(100, 100, 100));
                } else {
                    shape.setFillColor(sf::Color(50, 50, 50));
                }
            }
        };

        ManageClient& _network;
        // UI Elements
        SimpleButton _refreshButton;
        SimpleButton _createButton;
        SimpleButton _backButton;
        std::unique_ptr<TextInputField> _lobbyNameInput;

        // Dynamic Lobby Buttons
        struct LobbyButton {
            SimpleButton button;
            sf::Text infoText;
            uint16_t port;
        };
        std::vector<LobbyButton> _lobbyButtons;

        bool _waitingForCreation = false;
        uint16_t _targetPort = 0;

        sf::Text _titleText;
        sf::Text _statusText;
        sf::Text _noLobbyText;
};
