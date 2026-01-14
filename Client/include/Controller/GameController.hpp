/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** GameController.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include <map>
#include "../Network/ManageClient.hpp"
#include "../Gameplay/Menus/HomeMenu.hpp"
#include "../Gameplay/Menus/SettingsMenu.hpp"
#include "../Gameplay/Menus/ConnectMenu.hpp"
#include "../Gameplay/Menus/LobbyMenu.hpp"
#include "../Gameplay/Menus/ServerListMenu.hpp"
#include "../Gameplay/InGame/BaseGame.hpp"
#include "../Gameplay/InGame/GameView.hpp"
#include "../ECS/ECSManager.hpp"
#include "../Utils/DebugHUD.hpp"
#include "../Utils/MusicManager.hpp"
#include "../Utils/SoundManager.hpp"
#include "../Utils/VisualEffects.hpp"
#include "../Utils/ConfigParser.hpp"
#include "../Utils/CooldownDisplay.hpp"
#include <mutex>
#include <functional>
#include <vector>

#define MIN_WIDTH 800
#define MAX_HEIGHT 600
#define ICON_SIZE 324

class GameController {
    public:
        enum GameState {
            MAIN_MENU,
            SETTINGS_MENU,
            CONNECTION_MENU,
            SERVER_LIST,
            LOBBY,
            GAME_PLAY
        };

    private:
        ManageClient& _client;
        sf::RenderWindow _window;
        sf::Image _icon;
        sf::Clock _input_clock;
        GameState _current_state;
        MusicManager _music_manager;
        SoundManager _sound_manager;
        ConfigParser _config_parser;
        unsigned int _window_width;
        unsigned int _window_height;
        std::atomic<int> _player_count;
        std::map<int, std::string> _player_names;

        // Gestion ECS centralisée
        sf::Texture _ship_texture;
        sf::Texture _shop_texture;
        sf::Texture _missile1_texture;
        sf::Texture _missile2_texture;
        sf::Texture _missile3_texture;
        sf::Texture _laser_texture;
        sf::Texture _explode1_texture;
        sf::Texture _explode2_texture;
        sf::Texture _explode3_texture;
        sf::Texture _enemie1_texture;
        sf::Texture _enemie2_texture;
        sf::Texture _enemie3_texture;
        sf::Texture _toxic_coral_texture;
        sf::Texture _boss_texture;
        sf::Texture _boss_missile_texture;
        sf::Texture _laser_missile_texture;
        sf::Texture _boss2_texture;
        sf::Texture _boss2_missile_texture;
        sf::Texture _charged_missile_texture;
        std::map<uint8_t, const sf::Texture*> _enemy_textures;
        std::map<uint8_t, sf::Texture> _hat_textures;
        sf::Texture _powerup_heart_texture;
        sf::Texture _powerup_instant_kill_texture;
        sf::Texture _powerup_nuke_texture;
        sf::Texture _powerup_shield_texture;
        std::map<uint8_t, const sf::Texture*> _powerup_textures;
        ECSManager _ecs_manager;

        sf::Clock _fps_clock;
        sf::Clock _ping_clock;
        int _frame_count = 0;
        float _fps = 0.0f;

        std::unique_ptr<HomeMenu> _home_menu;
        std::unique_ptr<SettingsMenu> _settings_menu;
        std::unique_ptr<ConnectMenu> _connect_menu;
        std::unique_ptr<ServerListMenu> _server_list_menu;
        std::unique_ptr<LobbyMenu> _lobby_menu;
        std::unique_ptr<BaseGame> _game;

        DebugHUD _debug_hud;
        VisualEffectsManager _visual_effects_manager;
        CooldownDisplay _cooldown_display;
        bool _is_ready;
        bool _is_charging_missile;

        sf::Cursor _cursor_arrow;
        sf::Cursor _cursor_hand;
        void setCursor(bool hand);

        std::mutex _mutex;
        std::vector<std::function<void()>> _pending_actions;
        void processPendingActions();

        void initWindow();
        void initMenus();
        void loadSharedResources();
        void setupNetworkCallbacks();
        void setupBasicCallbacks();
        void setupGameplayCallbacks();
        void setupCombatCallbacks();
        void setupHatCallbacks();
        void setupChargedMissileCallbacks();

        void handleEvents();

        // Sous-méthodes pour handleEvents
        void handleWindowEvents(const sf::Event& event);
        void handleResizeEvent(const sf::Event& event);
        void updateMenusPositions();
        void dispatchEventByState(const sf::Event& event);

        // Menus event handlers (Menu, Connect, Settings, Lobby)
        void handleMainMenuEvents(const sf::Event& event);
        void handleSettingsMenuEvents(const sf::Event& event);
        void handleConnectionMenuEvents(const sf::Event& event);
        void handleServerListEvents(const sf::Event& event);
        void handleLobbyEvents(const sf::Event& event);

        // Game event handler (Level gameplay)
        void handleGameEvents(const sf::Event& event, sf::RenderWindow& window);
        void handleGameStart();

        // Player input handling
        void handlePlayerInput();
        void handleMovementInput();
        void handleShootingInput(const sf::Event& event);

        void update();
        void render();

        void changeWindowRatio(float ratioX, float ratioY, unsigned int baseHeight);
        void toggleFullscreen();

    public:
        GameController(ManageClient& client);
        ~GameController();
        void run();
};
