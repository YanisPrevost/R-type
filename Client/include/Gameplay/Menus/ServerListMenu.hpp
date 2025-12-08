#pragma once

#include "BaseMenu.hpp"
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

        bool is_back_button_clicked = false;

    private:
        ManageClient& _network;

        // Construits dynamiquement après chargement des fonts
        std::unique_ptr<DynamicButton> _refreshButton;
        std::unique_ptr<DynamicButton> _createButton;
        std::unique_ptr<DynamicButton> _backButton;

        std::unique_ptr<TextInputField> _lobbyNameInput;

        struct LobbyButton {
            std::unique_ptr<DynamicButton> button;
            sf::Text infoText;
            uint16_t port{};
        };

        std::vector<LobbyButton> _lobbyButtons;

        bool _waitingForCreation = false;
        uint16_t _targetPort = 0;

        sf::Text _titleText;
        sf::Text _statusText;
        sf::Text _noLobbyText;

        sf::Sprite _backgroundSprite;
        sf::Texture _backgroundTexture;

        sf::Cursor _cursor_hand;
        sf::Cursor _cursor_arrow;
};
