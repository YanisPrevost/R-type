/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** main.cpp
*/

#include "../include/MasterServer.hpp"
#include <iostream>
#include <csignal>
#include <memory>

static std::unique_ptr<MasterServer>* g_server_ptr = nullptr;

void signalHandler(int signal)
{
    if (signal == SIGINT && g_server_ptr && *g_server_ptr) {
        std::cout << "\n[SERVER] Interruption détectée, arrêt du serveur..." << std::endl;
        (*g_server_ptr)->stop();
    }
    exit(0);
}

int main(int argc, char** argv)
{
    std::signal(SIGINT, signalHandler);

    try {
        if (argc < 2 || argc > 3) {
            std::cerr << "Usage: " << argv[0] << " <port> [-d]" << std::endl;
            return 84;
        }
        int port = std::stoi(argv[1]);
        bool debug_mode = (argc == 3 && std::string(argv[2]) == "-d");
        auto server = std::make_unique<MasterServer>(port, debug_mode);

        g_server_ptr = &server;
        server->run();
        g_server_ptr = nullptr;

    } catch (const std::exception& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
        g_server_ptr = nullptr;
        return 84;
    }
    return 0;
}
