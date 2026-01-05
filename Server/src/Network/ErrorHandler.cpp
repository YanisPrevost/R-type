/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ErrorHandler.cpp - Implémentation de la gestion des erreurs serveur
*/

#include "../include/Network/ErrorHandler.hpp"
#include <iostream>

namespace Server {

    std::vector<uint8_t> ErrorHandler::createErrorMessage(BINARY::ErrorCode code, const std::string& message)
    {
        return createErrorMessage(code, message, getCurrentTimestamp());
    }

    std::vector<uint8_t> ErrorHandler::createErrorMessage(BINARY::ErrorCode code, const std::string& message, uint64_t timestamp)
    {
        std::cout << "[SERVER ERROR] Code: 0x" << std::hex << static_cast<uint16_t>(code) << std::dec
                << " - " << getErrorDescription(code) << ": " << message << std::endl;
        return BINARY::BinaryProtocol::serializeErrorHandler(code, message, timestamp);
    }

    uint64_t ErrorHandler::getCurrentTimestamp()
    {
        auto now = std::chrono::system_clock::now().time_since_epoch();
        return std::chrono::duration_cast<std::chrono::milliseconds>(now).count();
    }

    std::string ErrorHandler::getErrorDescription(BINARY::ErrorCode code)
    {
        switch (code) {
            case BINARY::ErrorCode::PACKET_LOSS:
                return "Perte de paquets";
            case BINARY::ErrorCode::SERVER_CRASH:
                return "Crash serveur";
            case BINARY::ErrorCode::CONNECTION_TIMEOUT:
                return "Timeout de connexion";
            case BINARY::ErrorCode::INVALID_PACKET:
                return "Paquet invalide";
            case BINARY::ErrorCode::SERVER_FULL:
                return "Serveur plein";
            case BINARY::ErrorCode::GAME_ERROR:
                return "Erreur de jeu";
            case BINARY::ErrorCode::NETWORK_ERROR:
                return "Erreur réseau";
            case BINARY::ErrorCode::AUTHENTICATION_FAILED:
                return "Échec d'authentification";
            case BINARY::ErrorCode::VERSION_MISMATCH:
                return "Version incompatible";
            case BINARY::ErrorCode::UNKNOWN_ERROR:
            default:
                return "Erreur inconnue";
        }
    }

}
