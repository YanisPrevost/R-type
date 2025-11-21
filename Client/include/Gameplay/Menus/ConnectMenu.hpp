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
#include "BaseMenu.hpp"

#define BACKSPACE_KEY 8

class ConnectMenu : public BaseMenu {
    private:
        sf::Text _title_text;
        sf::Text _pseudo_label;
        sf::Text _pseudo_input_text;
        sf::RectangleShape _pseudo_input_box;
        sf::Text _ip_label;
        sf::Text _ip_input_text;
        sf::RectangleShape _ip_input_box;
        sf::Text _port_label;
        sf::Text _port_input_text;
        sf::RectangleShape _port_input_box;
        sf::Text _connect_button_text;
        sf::RectangleShape _connect_button;

        std::string _pseudo_input;
        std::string _ip_input;
        std::string _port_input;
        bool _pseudo_input_active;
        bool _ip_input_active;
        bool _port_input_active;

        void updateInputBoxes();

    public:
        ConnectMenu(unsigned int width, unsigned int height);
        ~ConnectMenu() override;
        void loadResources();
        void updatePositions(unsigned int width, unsigned int height) override;
        void render(sf::RenderWindow& window) override;
        void handleClick(int x, int y);
        void handleTextInput(sf::Uint32 unicode);
        bool isConnectButtonClicked(int x, int y);
        std::string getPseudoInput() const { return _pseudo_input; }
        std::string getIpInput() const { return _ip_input; }
        std::string getPortInput() const { return _port_input; }
};
