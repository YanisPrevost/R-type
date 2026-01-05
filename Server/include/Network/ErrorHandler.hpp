/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ErrorHandler.hpp - Gestion centralisée des erreurs serveur
*/

#pragma once

#include <cstdint>
#include <string>
#include <chrono>
#include "../../../Common/BinaryProtocol.hpp"

namespace Server {

    class ErrorHandler {
        public:
            static std::vector<uint8_t> createErrorMessage(BINARY::ErrorCode code, const std::string& message);
            static std::vector<uint8_t> createErrorMessage(BINARY::ErrorCode code, const std::string& message, uint64_t timestamp);
            static uint64_t getCurrentTimestamp();
            static std::string getErrorDescription(BINARY::ErrorCode code);
    };

    inline std::vector<uint8_t> createPacketLossError(const std::string& details = "Perte de paquets détectée") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::PACKET_LOSS, details);
    }
    inline std::vector<uint8_t> createServerCrashError(const std::string& details = "Le serveur a rencontré une erreur critique") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::SERVER_CRASH, details);
    }
    inline std::vector<uint8_t> createConnectionTimeoutError(const std::string& details = "Délai de connexion dépassé") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::CONNECTION_TIMEOUT, details);
    }
    inline std::vector<uint8_t> createInvalidPacketError(const std::string& details = "Paquet malformé reçu") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::INVALID_PACKET, details);
    }
    inline std::vector<uint8_t> createServerFullError(const std::string& details = "Le serveur est complet") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::SERVER_FULL, details);
    }
    inline std::vector<uint8_t> createGameError(const std::string& details = "Erreur de jeu détectée") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::GAME_ERROR, details);
    }
    inline std::vector<uint8_t> createNetworkError(const std::string& details = "Erreur réseau détectée") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::NETWORK_ERROR, details);
    }
    inline std::vector<uint8_t> createAuthenticationError(const std::string& details = "Échec d'authentification") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::AUTHENTICATION_FAILED, details);
    }
    inline std::vector<uint8_t> createVersionMismatchError(const std::string& details = "Version du client incompatible") {
        return ErrorHandler::createErrorMessage(BINARY::ErrorCode::VERSION_MISMATCH, details);
    }

} // namespace Server
