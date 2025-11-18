/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ConnectMenu.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <string>

class ConnectMenu {
    private:
        sf::Font _font;
        sf::Text _title_text;
        sf::Text _ip_label;
        sf::Text _ip_input_text;
        sf::RectangleShape _ip_input_box;
        sf::Text _port_label;
        sf::Text _port_input_text;
        sf::RectangleShape _port_input_box;
        sf::Text _connect_button_text;
        sf::RectangleShape _connect_button;

        std::string _ip_input;
        std::string _port_input;
        bool _ip_input_active;
        bool _port_input_active;

        unsigned int _window_width;
        unsigned int _window_height;

        void updateInputBoxes();

    public:
        ConnectMenu(unsigned int width, unsigned int height);
        ~ConnectMenu();
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height);
        void render(sf::RenderWindow& window);
        void handleClick(int x, int y);
        void handleTextInput(sf::Uint32 unicode);
        bool isConnectButtonClicked(int x, int y);
        std::string getIpInput() const { return _ip_input; }
        std::string getPortInput() const { return _port_input; }
};
