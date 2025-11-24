/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** main.cpp
*/

#include "../include/Controller/GameController.hpp"
#include "../include/Network/ManageClient.hpp"
#include <csignal>
#include <memory>

static std::unique_ptr<ManageClient>* g_client_ptr = nullptr;

void signalHandler(int signal)
{
    if (signal == SIGINT && g_client_ptr && *g_client_ptr) {
        std::cout << "\n[CLIENT] Interruption détectée, déconnexion en cours..." << std::endl;
        (*g_client_ptr)->stop();
    }
    exit(0);
}

int main(int argc, char** argv)
{
    std::signal(SIGINT, signalHandler);

    try {
        bool debug_mode = (argc == 2 && std::string(argv[1]) == "-d");
        auto client = std::make_unique<ManageClient>(debug_mode);
        g_client_ptr = &client;
        GameController game(*client);

        game.run();

        g_client_ptr = nullptr;

    } catch (const std::exception& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
        g_client_ptr = nullptr;
        return 84;
    }
    return 0;
}
