/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** main.cpp
*/

#include "../include/rtype_server.hpp"
#include <iostream>

int main(int argc, char** argv)
{
    try {
        if (argc < 2 || argc > 3) {
            std::cerr << "Usage: " << argv[0] << " <port> [-d]" << std::endl;
            return 84;
        }
        int port = std::stoi(argv[1]);
        bool debug_mode = (argc == 3 && std::string(argv[2]) == "-d");
        RTypeServer server(port, debug_mode);
        server.run();
    } catch (const std::exception& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
