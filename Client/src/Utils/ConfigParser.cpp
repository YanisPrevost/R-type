/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ConfigParser.cpp - Configuration parser for client settings
*/

#include "../../include/Utils/ConfigParser.hpp"
#include <fstream>
#include <iostream>

std::map<std::string, sf::Keyboard::Key> ConfigParser::keyMap = {

    // Lettres
    {"A", sf::Keyboard::A}, {"B", sf::Keyboard::B}, {"C", sf::Keyboard::C},
    {"D", sf::Keyboard::D}, {"E", sf::Keyboard::E}, {"F", sf::Keyboard::F},
    {"G", sf::Keyboard::G}, {"H", sf::Keyboard::H}, {"I", sf::Keyboard::I},
    {"J", sf::Keyboard::J}, {"K", sf::Keyboard::K}, {"L", sf::Keyboard::L},
    {"M", sf::Keyboard::M}, {"N", sf::Keyboard::N}, {"O", sf::Keyboard::O},
    {"P", sf::Keyboard::P}, {"Q", sf::Keyboard::Q}, {"R", sf::Keyboard::R},
    {"S", sf::Keyboard::S}, {"T", sf::Keyboard::T}, {"U", sf::Keyboard::U},
    {"V", sf::Keyboard::V}, {"W", sf::Keyboard::W}, {"X", sf::Keyboard::X},
    {"Y", sf::Keyboard::Y}, {"Z", sf::Keyboard::Z},

    // Chiffres (ligne du haut)
    {"Num0", sf::Keyboard::Num0}, {"Num1", sf::Keyboard::Num1},
    {"Num2", sf::Keyboard::Num2}, {"Num3", sf::Keyboard::Num3},
    {"Num4", sf::Keyboard::Num4}, {"Num5", sf::Keyboard::Num5},
    {"Num6", sf::Keyboard::Num6}, {"Num7", sf::Keyboard::Num7},
    {"Num8", sf::Keyboard::Num8}, {"Num9", sf::Keyboard::Num9},

    // Pavé numérique
    {"Numpad0", sf::Keyboard::Numpad0},
    {"Numpad1", sf::Keyboard::Numpad1},
    {"Numpad2", sf::Keyboard::Numpad2},
    {"Numpad3", sf::Keyboard::Numpad3},
    {"Numpad4", sf::Keyboard::Numpad4},
    {"Numpad5", sf::Keyboard::Numpad5},
    {"Numpad6", sf::Keyboard::Numpad6},
    {"Numpad7", sf::Keyboard::Numpad7},
    {"Numpad8", sf::Keyboard::Numpad8},
    {"Numpad9", sf::Keyboard::Numpad9},

    {"NumpadAdd", sf::Keyboard::Add},
    {"NumpadSub", sf::Keyboard::Subtract},
    {"NumpadMul", sf::Keyboard::Multiply},
    {"NumpadDiv", sf::Keyboard::Divide},
    {"NumpadEnter", sf::Keyboard::Enter},

    // Touches de fonction
    {"F1", sf::Keyboard::F1},   {"F2", sf::Keyboard::F2},
    {"F3", sf::Keyboard::F3},   {"F4", sf::Keyboard::F4},
    {"F5", sf::Keyboard::F5},   {"F6", sf::Keyboard::F6},
    {"F7", sf::Keyboard::F7},   {"F8", sf::Keyboard::F8},
    {"F9", sf::Keyboard::F9},   {"F10", sf::Keyboard::F10},
    {"F11", sf::Keyboard::F11}, {"F12", sf::Keyboard::F12},
    {"F13", sf::Keyboard::F13}, {"F14", sf::Keyboard::F14},
    {"F15", sf::Keyboard::F15},

    // Contrôle
    {"Escape", sf::Keyboard::Escape},
    {"LControl", sf::Keyboard::LControl},
    {"LShift", sf::Keyboard::LShift},
    {"LAlt", sf::Keyboard::LAlt},
    {"LSystem", sf::Keyboard::LSystem},
    {"RControl", sf::Keyboard::RControl},
    {"RShift", sf::Keyboard::RShift},
    {"RAlt", sf::Keyboard::RAlt},
    {"RSystem", sf::Keyboard::RSystem},
    {"Menu", sf::Keyboard::Menu},

    // Spéciales
    {"Space", sf::Keyboard::Space},
    {"Enter", sf::Keyboard::Enter},
    {"Backspace", sf::Keyboard::Backspace},
    {"Tab", sf::Keyboard::Tab},

    // Navigation
    {"Left", sf::Keyboard::Left},
    {"Right", sf::Keyboard::Right},
    {"Up", sf::Keyboard::Up},
    {"Down", sf::Keyboard::Down},

    {"PageUp", sf::Keyboard::PageUp},
    {"PageDown", sf::Keyboard::PageDown},
    {"Home", sf::Keyboard::Home},
    {"End", sf::Keyboard::End},
    {"Insert", sf::Keyboard::Insert},
    {"Delete", sf::Keyboard::Delete},

    // Divers
    {"Pause", sf::Keyboard::Pause},

    // Valeur invalide
    {"Unknown", sf::Keyboard::Unknown}
};

ConfigParser::ConfigParser(const std::string& filepath)
{
    if (!filepath.empty())
        parseFile(filepath);
     keyMap = {

        // Lettres
        {"A", sf::Keyboard::A}, {"B", sf::Keyboard::B}, {"C", sf::Keyboard::C},
        {"D", sf::Keyboard::D}, {"E", sf::Keyboard::E}, {"F", sf::Keyboard::F},
        {"G", sf::Keyboard::G}, {"H", sf::Keyboard::H}, {"I", sf::Keyboard::I},
        {"J", sf::Keyboard::J}, {"K", sf::Keyboard::K}, {"L", sf::Keyboard::L},
        {"M", sf::Keyboard::M}, {"N", sf::Keyboard::N}, {"O", sf::Keyboard::O},
        {"P", sf::Keyboard::P}, {"Q", sf::Keyboard::Q}, {"R", sf::Keyboard::R},
        {"S", sf::Keyboard::S}, {"T", sf::Keyboard::T}, {"U", sf::Keyboard::U},
        {"V", sf::Keyboard::V}, {"W", sf::Keyboard::W}, {"X", sf::Keyboard::X},
        {"Y", sf::Keyboard::Y}, {"Z", sf::Keyboard::Z},

        // Chiffres (ligne du haut)
        {"Num0", sf::Keyboard::Num0}, {"Num1", sf::Keyboard::Num1},
        {"Num2", sf::Keyboard::Num2}, {"Num3", sf::Keyboard::Num3},
        {"Num4", sf::Keyboard::Num4}, {"Num5", sf::Keyboard::Num5},
        {"Num6", sf::Keyboard::Num6}, {"Num7", sf::Keyboard::Num7},
        {"Num8", sf::Keyboard::Num8}, {"Num9", sf::Keyboard::Num9},

        // Pavé numérique
        {"Numpad0", sf::Keyboard::Numpad0},
        {"Numpad1", sf::Keyboard::Numpad1},
        {"Numpad2", sf::Keyboard::Numpad2},
        {"Numpad3", sf::Keyboard::Numpad3},
        {"Numpad4", sf::Keyboard::Numpad4},
        {"Numpad5", sf::Keyboard::Numpad5},
        {"Numpad6", sf::Keyboard::Numpad6},
        {"Numpad7", sf::Keyboard::Numpad7},
        {"Numpad8", sf::Keyboard::Numpad8},
        {"Numpad9", sf::Keyboard::Numpad9},

        {"NumpadAdd", sf::Keyboard::Add},
        {"NumpadSub", sf::Keyboard::Subtract},
        {"NumpadMul", sf::Keyboard::Multiply},
        {"NumpadDiv", sf::Keyboard::Divide},
        {"NumpadEnter", sf::Keyboard::Enter},

        // Touches de fonction
        {"F1", sf::Keyboard::F1},   {"F2", sf::Keyboard::F2},
        {"F3", sf::Keyboard::F3},   {"F4", sf::Keyboard::F4},
        {"F5", sf::Keyboard::F5},   {"F6", sf::Keyboard::F6},
        {"F7", sf::Keyboard::F7},   {"F8", sf::Keyboard::F8},
        {"F9", sf::Keyboard::F9},   {"F10", sf::Keyboard::F10},
        {"F11", sf::Keyboard::F11}, {"F12", sf::Keyboard::F12},
        {"F13", sf::Keyboard::F13}, {"F14", sf::Keyboard::F14},
        {"F15", sf::Keyboard::F15},

        // Contrôle
        {"Escape", sf::Keyboard::Escape},
        {"LControl", sf::Keyboard::LControl},
        {"LShift", sf::Keyboard::LShift},
        {"LAlt", sf::Keyboard::LAlt},
        {"LSystem", sf::Keyboard::LSystem},
        {"RControl", sf::Keyboard::RControl},
        {"RShift", sf::Keyboard::RShift},
        {"RAlt", sf::Keyboard::RAlt},
        {"RSystem", sf::Keyboard::RSystem},
        {"Menu", sf::Keyboard::Menu},

        // Spéciales
        {"Space", sf::Keyboard::Space},
        {"Enter", sf::Keyboard::Enter},
        {"Backspace", sf::Keyboard::Backspace},
        {"Tab", sf::Keyboard::Tab},

        // Navigation
        {"Left", sf::Keyboard::Left},
        {"Right", sf::Keyboard::Right},
        {"Up", sf::Keyboard::Up},
        {"Down", sf::Keyboard::Down},

        {"PageUp", sf::Keyboard::PageUp},
        {"PageDown", sf::Keyboard::PageDown},
        {"Home", sf::Keyboard::Home},
        {"End", sf::Keyboard::End},
        {"Insert", sf::Keyboard::Insert},
        {"Delete", sf::Keyboard::Delete},

        // Divers
        {"Pause", sf::Keyboard::Pause},

        // Valeur invalide
        {"Unknown", sf::Keyboard::Unknown}
    };

}

std::string ConfigParser::trim(const std::string& str)
{
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end   = str.find_last_not_of(" \t\n\r");

    if (start == std::string::npos)
        return "";

    return str.substr(start, end - start + 1);
}

std::string ConfigParser::extractString(const std::string& str)
{
    size_t first = str.find('"');
    size_t last  = str.find_last_of('"');

    if (first == std::string::npos || last <= first)
        return "";

    return str.substr(first + 1, last - first - 1);
}

bool ConfigParser::parseFile(const std::string& filepath)
{
    std::ifstream file(filepath);
    if (!file)
        return false;

    _config_map.clear();

    std::string line;
    bool inKeyBindings = false;
    std::map<std::string, std::string> reverseBindings;

    while (std::getline(file, line))
    {
        line = trim(line);

        if (line.find("\"KeyBindings\"") != std::string::npos)
        {
            inKeyBindings = true;
            continue;
        }

        if (inKeyBindings)
        {
            if (line.find("}") != std::string::npos)
                break;

            size_t colon = line.find(':');
            if (colon == std::string::npos)
                continue;

            std::string key = extractString(line.substr(0, colon));
            std::string val = extractString(line.substr(colon + 1));

            if (!key.empty() && !val.empty()) {
                auto it = reverseBindings.find(val);
                if (it != reverseBindings.end() && it->second != key) {
                    // default inputs
                    std::cerr << "Warning: Duplicate key binding for '" << val << "' found. Using default inputs" << std::endl;
                    _config_map = {
                        {"MoveUp", "Z"},
                        {"MoveDown", "S"},
                        {"MoveLeft", "Q"},
                        {"MoveRight", "D"},
                        {"BasicShoot", "Space"},
                        {"MissileShoot", "A"},
                        {"RocketShoot", "E"},
                        {"LazerShoot", "R"},
                        {"ChargeMissile", "F"},
                        {"ToggleHUD", "P"}
                    };
                    return true;
                }
                reverseBindings[val] = key;
                _config_map[key] = val;
            }
        }
    }

    return true;
}

bool ConfigParser::has(const std::string& key) const
{
    return _config_map.find(key) != _config_map.end();
}

const std::string& ConfigParser::get(const std::string& key) const
{
    static const std::string empty;
    auto it = _config_map.find(key);
    return (it != _config_map.end()) ? it->second : empty;
}

const std::map<std::string, std::string>& ConfigParser::getAll() const
{
    return _config_map;
}

std::string ConfigParser::getString(const std::string& key, const std::string& defaultValue) const
{
    auto it = _config_map.find(key);
    return (it != _config_map.end()) ? it->second : defaultValue;
}

int ConfigParser::getInt(const std::string& key, int defaultValue) const
{
    auto it = _config_map.find(key);
    if (it != _config_map.end()) {
        try {
            return std::stoi(it->second);
        } catch (...) {
            return defaultValue;
        }
    }
    return defaultValue;
}

bool ConfigParser::getBool(const std::string& key, bool defaultValue) const
{
    auto it = _config_map.find(key);
    if (it != _config_map.end()) {
        std::string val = it->second;
        if (val == "true" || val == "1")
            return true;
        if (val == "false" || val == "0")
            return false;
    }
    return defaultValue;
}

sf::Keyboard::Key ConfigParser::stringToKey(const std::string& keyStr) const
{

    auto it = _config_map.find(keyStr);
    if (it != _config_map.end()) {
        std::string val = it->second;
        auto key_it = keyMap.find(val);
        if (key_it != keyMap.end()) {
            return key_it->second;
        }
    }
    return keyMap.find("Unknown")->second;
}