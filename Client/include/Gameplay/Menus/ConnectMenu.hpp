#pragma once

#include <SFML/Graphics.hpp>
#include "BaseMenu.hpp"
#include "../Elements/TextInputField.hpp"
#include <memory>

class ConnectMenu : public BaseMenu {
private:
    sf::Sprite _background_sprite;
    sf::Texture _background_texture;
    sf::Text _title_text;
    sf::Text _pseudo_label;
    sf::Text _ip_label;
    sf::Text _port_label;

    std::unique_ptr<TextInputField> _pseudoField;
    std::unique_ptr<TextInputField> _ipField;
    std::unique_ptr<TextInputField> _portField;

    Button _connect_button;
    Button _back_button;

public:
    ConnectMenu(unsigned int width, unsigned int height);
    ~ConnectMenu() override = default;

    void loadResources();
    void updatePositions(unsigned int width, unsigned int height) override;
    void render(sf::RenderWindow& window) override;

    int handleClick(int x, int y);
    bool handleHover(int x, int y);
    void handleTextInput(sf::Uint32 unicode);

    std::string getPseudoInput() const { return _pseudoField->getValue(); }
    std::string getIpInput() const { return _ipField->getValue(); }
    std::string getPortInput() const { return _portField->getValue(); }
};
