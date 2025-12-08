/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** ServerListMenu.cpp
*/

#include "../../include/Gameplay/Menus/ServerListMenu.hpp"
#include <iostream>

ServerListMenu::ServerListMenu(unsigned int width, unsigned int height, ManageClient& network)
    : BaseMenu(width, height), _network(network)
{
    // Charge les polices avant toute création de textes/boutons
    loadFont();

    _cursor_hand.loadFromSystem(sf::Cursor::Hand);
    _cursor_arrow.loadFromSystem(sf::Cursor::Arrow);

    // Title
    _titleText.setFont(_retro);
    _titleText.setString("SERVER LIST");
    _titleText.setCharacterSize(50);
    _titleText.setFillColor(sf::Color::White);

    // Status
    _statusText.setFont(_retro);
    _statusText.setCharacterSize(20);
    _statusText.setFillColor(sf::Color::Yellow);

    // No Lobby Text
    _noLobbyText.setFont(_retro);
    _noLobbyText.setString("Aucun Lobby, créer en un");
    _noLobbyText.setCharacterSize(30);
    _noLobbyText.setFillColor(sf::Color(200, 200, 200));

    // Buttons (créés après loadFont pour garantir des fonts valides dans les textes)
    _refreshButton = std::make_unique<DynamicButton>(
        "assets/button/blank_button.png",
        "assets/button/blank_button_hover.png",
        "refreshBtn",
        sf::Vector2f(0.f, 0.f),
        sf::Vector2f(200.f, 50.f),
        _retro,
        "Refresh",
        22
    );

    _createButton = std::make_unique<DynamicButton>(
        "assets/button/blank_button.png",
        "assets/button/blank_button_hover.png",
        "createBtn",
        sf::Vector2f(0.f, 0.f),
        sf::Vector2f(200.f, 50.f),
        _retro,
        "Create Lobby",
        20
    );

    _backButton = std::make_unique<DynamicButton>(
        "assets/button/blank_button.png",
        "assets/button/blank_button_hover.png",
        "backBtn",
        sf::Vector2f(0.f, 0.f),
        sf::Vector2f(100.f, 50.f),
        _retro,
        "Back",
        20
    );

    // Input Field for new lobby name
    _lobbyNameInput = std::make_unique<TextInputField>("assets/button/blank_button.png", _arial, 20);
    _lobbyNameInput->setPlaceholder("New Lobby Name");
    _lobbyNameInput->setSize(sf::Vector2f(300.f, 50.f));

    updatePositions(width, height);

    // Setup Network Callbacks
    _network.setOnLobbyList([this](const std::vector<BINARY::LobbyInfo>& lobbies) {
        this->onLobbyListReceived(lobbies);
    });

    _network.setOnLobbyCreated([this](uint16_t port) {
        this->onLobbyCreated(port);
    });

    // bakcground

    if (!_backgroundTexture.loadFromFile("assets/background/end_bg.png"))
        std::cerr << "Erreur: Impossible de charger end_bg.png" << std::endl;
    _backgroundSprite.setTexture(_backgroundTexture);
    _backgroundSprite.setScale(
        static_cast<float>(width) / _backgroundTexture.getSize().x,
        static_cast<float>(height) / _backgroundTexture.getSize().y
    );
}

void ServerListMenu::updatePositions(unsigned int width, unsigned int height)
{
    _window_width = width;
    _window_height = height;

    // Title centered top
    sf::FloatRect textRect = _titleText.getLocalBounds();
    _titleText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    _titleText.setPosition(width / 2.0f, 50.0f);

    // Back button top left
    if (_backButton) _backButton->setPosition(sf::Vector2f(20.f, 20.f));

    // Refresh button top right
    if (_refreshButton) _refreshButton->setPosition(sf::Vector2f(width - 220.f, 20.f));

    // Create Lobby Section at bottom
    float bottomY = height - 100.0f;
    if (_lobbyNameInput) _lobbyNameInput->setPosition(sf::Vector2f(width / 2.0f - 260.0f, bottomY));
    if (_createButton) _createButton->setPosition(sf::Vector2f(width / 2.0f + 60.0f, bottomY));

    // Status text above input
    _statusText.setPosition(sf::Vector2f(width / 2.0f - 100.0f, bottomY - 40.0f));

    // No Lobby Text centered
    sf::FloatRect noLobbyRect = _noLobbyText.getLocalBounds();
    _noLobbyText.setOrigin(noLobbyRect.left + noLobbyRect.width / 2.0f, noLobbyRect.top + noLobbyRect.height / 2.0f);
    _noLobbyText.setPosition(width / 2.0f, height / 2.0f);

    // Update existing lobby buttons positions (simple list layout)
    float startY = 150.0f;
    for (size_t i = 0; i < _lobbyButtons.size(); ++i) {
        float y = startY + i * 70.0f;
        if (_lobbyButtons[i].button) {
            _lobbyButtons[i].button->setPosition(sf::Vector2f(width / 2.0f - 200.0f, y));
        }
        _lobbyButtons[i].infoText.setPosition(sf::Vector2f(width / 2.0f + 220.0f, y + 15.0f));
    }
}

void ServerListMenu::render(sf::RenderWindow& window)
{
    window.draw(_backgroundSprite);
    window.draw(_titleText);
    window.draw(_statusText);

    if (_refreshButton) _refreshButton->render(window);
    if (_createButton) _createButton->render(window);
    if (_backButton) _backButton->render(window);
    if (_lobbyNameInput) _lobbyNameInput->render(window);

    if (_lobbyButtons.empty()) {
        window.draw(_noLobbyText);
    } else {
        for (auto& item : _lobbyButtons) {
            if (item.button) item.button->render(window);
            if (item.infoText.getString() == "5/5")
                item.infoText.setFillColor(sf::Color::Red);
            else
                item.infoText.setFillColor(sf::Color::Green);
            window.draw(item.infoText);
        }
    }
}

uint16_t ServerListMenu::handleEvents(sf::Event& event, sf::RenderWindow& window)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);

    // Text input
    if (event.type == sf::Event::TextEntered) {
        if (_lobbyNameInput && _lobbyNameInput->isActive()) {
            _lobbyNameInput->handleInput(event.text.unicode);
        }
    }

    // Mouse moved -> hover detection & applyHover
    if (event.type == sf::Event::MouseMoved) {
        bool anyHover = false;
        // Refresh
        if (_refreshButton) {
            bool hover = _refreshButton->isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y));
            _refreshButton->applyHover(hover);
            if (hover) anyHover = true;
        }

        // Create
        if (_createButton) {
            bool hover = _createButton->isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y));
            _createButton->applyHover(hover);
            if (hover) anyHover = true;
        }

        // Back
        if (_backButton) {
            bool hover = _backButton->isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y));
            _backButton->applyHover(hover);
            if (hover) anyHover = true;
        }

        // Lobbies
        for (auto& item : _lobbyButtons) {
            if (item.button) {
                bool hover = item.button->isHovered(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y));
                item.button->applyHover(hover);
                if (hover) anyHover = true;
            }
        }

        if (anyHover) {
            window.setMouseCursor(_cursor_hand);
        } else {
            window.setMouseCursor(_cursor_arrow);
        }
    }

    // Mouse button pressed -> immediate action on press (left mouse only)
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        // Activate / deactivate input field
        if (_lobbyNameInput) {
            bool clickedInput = _lobbyNameInput->isClicked(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y));
            _lobbyNameInput->setActive(clickedInput);
        }

        // Refresh pressed?
        if (_refreshButton && _refreshButton->isClicked(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y))) {
            refreshLobbyList();
        }

        // Create pressed?
        if (_createButton && _createButton->isClicked(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y))) {
            std::string name = _lobbyNameInput ? _lobbyNameInput->getValue() : std::string();
            if (name.empty() || name == "New Lobby Name") {
                _statusText.setString("Please enter a lobby name");
            } else {
                _statusText.setString("Creating lobby...");
                _waitingForCreation = true;
                _network.requestCreateLobby(name);
            }
        }

        // Back pressed?
        if (_backButton && _backButton->isClicked(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y))) {
            is_back_button_clicked = true;
        }

        // Lobby join pressed?
        for (auto& item : _lobbyButtons) {
            if (item.button && item.button->isClicked(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y))) {
                std::cout << "Joining lobby on port " << item.port << std::endl;
                return item.port;
            }
        }
    }

    // Check if we received a creation response
    if (_targetPort != 0) {
        uint16_t port = _targetPort;
        _targetPort = 0;
        return port;
    }

    return 0;
}

void ServerListMenu::refreshLobbyList()
{
    _statusText.setString("Refreshing...");
    _network.requestLobbyList();
}

void ServerListMenu::onLobbyListReceived(const std::vector<BINARY::LobbyInfo>& lobbies)
{
    _lobbyButtons.clear();
    _statusText.setString("");

    float startY = 150.0f;
    float centerX = _window_width / 2.0f;

    for (size_t i = 0; i < lobbies.size(); ++i) {
        const auto& lobby = lobbies[i];

        LobbyButton item;
        // Create button with Lobby Name (on construit la DynamicButton correctement)
        std::string btnText = lobby.name;
        if (btnText.empty()) btnText = "Lobby " + std::to_string(lobby.port);

        item.button = std::make_unique<DynamicButton>(
            "assets/button/blank_button.png",
            "assets/button/blank_button_hover.png",
            "lobbyBtn_" + std::to_string(lobby.port),
            sf::Vector2f(centerX - 200.0f, startY + i * 70.0f),
            sf::Vector2f(400.0f, 50.0f),
            _retro,
            btnText,
            22
        );

        item.port = lobby.port;

        // Info text (Players count)
        item.infoText.setFont(_retro);
        item.infoText.setString(std::to_string(lobby.currentPlayers) + "/" + std::to_string(lobby.maxPlayers));
        item.infoText.setCharacterSize(20);
        item.infoText.setFillColor(sf::Color::White);
        item.infoText.setPosition(centerX + 220.0f, startY + i * 70.0f + 15.0f);

        _lobbyButtons.push_back(std::move(item));
    }
}

void ServerListMenu::onLobbyCreated(uint16_t port)
{
    if (_waitingForCreation) {
        _waitingForCreation = false;
        _targetPort = port;
        _statusText.setString("Lobby created! Joining...");
    }
}
