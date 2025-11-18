/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** main.cpp
*/

#include "../include/client.hpp"
#include "../include/game.hpp"

int main(int argc, char** argv)
{
    try {
        bool debug_mode = (argc == 2 && std::string(argv[1]) == "-d");
        RTypeClient client(debug_mode);
        RTypeGame game(client);

        game.run();

    } catch (const std::exception& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
