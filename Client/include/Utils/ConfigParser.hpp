/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ConfigParser.hpp - Configuration parser for client settings
*/

#pragma once

#include <string>
#include <map>
#include <SFML/Window.hpp>

class ConfigParser {
    public:
        static std::map<std::string, sf::Keyboard::Key> keyMap;
        ConfigParser(const std::string& filepath = "Client/InputConfig.json");

        bool parseFile(const std::string& filepath);

        bool has(const std::string& key) const;
        const std::string& get(const std::string& key) const;
        const std::map<std::string, std::string>& getAll() const;

        std::string getString(const std::string& key, const std::string& defaultValue = "") const;
        int getInt(const std::string& key, int defaultValue = 0) const;
        float getFloat(const std::string& key, float defaultValue = 0.0f) const;
        bool getBool(const std::string& key, bool defaultValue = false) const;

        sf::Keyboard::Key stringToKey(const std::string& keyStr) const;

    private:
        std::map<std::string, std::string> _config_map;

        static std::string trim(const std::string& str);
        static std::string extractString(const std::string& str);
};
