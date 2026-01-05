# Système de Gestion d'Erreurs - R-Type

## Vue d'ensemble

Le système de gestion d'erreurs permet au serveur d'informer les clients des problèmes rencontrés pendant la communication ou l'exécution du jeu. Le message `ERROR_HANDLER` (0xFF) est conçu pour gérer toutes les erreurs potentielles : perte de paquets, crash serveur, timeouts, etc.

## Format du Message ERROR_HANDLER

### Structure binaire

```
[0xFF] [error_code: uint16] [msg_len: uint16] [message: string] [timestamp: uint64]
```

**Taille** : 13 + msg_len octets

**Champs** :
- `0xFF` : Type de message (1 octet)
- `error_code` : Code d'erreur (2 octets, big-endian)
- `msg_len` : Longueur du message (2 octets, big-endian)
- `message` : Message d'erreur descriptif (msg_len octets, UTF-8)
- `timestamp` : Horodatage Unix en millisecondes (8 octets, big-endian)

### Exemple

Message d'erreur "Serveur plein" :
```
[FF] [00 05] [00 0F] [53 65 72 76 65 75 72 20 70 6C 65 69 6E] [00 00 01 8C 9E 3F 12 40]
 │    │       │       └─ "Serveur plein" (15 octets)          └─ timestamp = 1705234567232ms
 │    │       └─ msg_len = 15
 │    └─ error_code = 0x0005 (SERVER_FULL)
 └─ Type ERROR_HANDLER
```

## Codes d'Erreur

| Code | Valeur | Nom | Description | Action Client |
|------|--------|-----|-------------|---------------|
| 0x00 | 0 | UNKNOWN_ERROR | Erreur non catégorisée | Afficher et logger |
| 0x01 | 1 | PACKET_LOSS | Perte de paquets détectée | Avertir, continuer |
| 0x02 | 2 | SERVER_CRASH | Le serveur a crashé | Déconnecter |
| 0x03 | 3 | CONNECTION_TIMEOUT | Timeout de connexion | Déconnecter |
| 0x04 | 4 | INVALID_PACKET | Paquet malformé reçu | Ignorer, continuer |
| 0x05 | 5 | SERVER_FULL | Serveur plein (max joueurs) | Déconnecter |
| 0x06 | 6 | GAME_ERROR | Erreur dans la logique du jeu | Afficher, continuer |
| 0x07 | 7 | NETWORK_ERROR | Problème réseau générique | Avertir, continuer |
| 0x08 | 8 | AUTHENTICATION_FAILED | Échec d'authentification | Déconnecter |
| 0x09 | 9 | VERSION_MISMATCH | Version client incompatible | Déconnecter |

## Utilisation Côté Serveur

### Inclusion

```cpp
#include "Network/ErrorHandler.hpp"
```

### Méthode 1 : Helpers rapides (recommandé)

```cpp
// Utilisation des helpers prédéfinis
auto errorMsg = Server::createServerFullError("Le serveur a atteint 7 joueurs");
socket->sendTo(errorMsg.data(), errorMsg.size(), clientAddr);

auto crashMsg = Server::createServerCrashError("Exception non gérée dans GameSystem");
socket->broadcast(crashMsg.data(), crashMsg.size());

auto timeoutMsg = Server::createConnectionTimeoutError("Pas de réponse depuis 30s");
socket->sendTo(timeoutMsg.data(), timeoutMsg.size(), clientAddr);
```

### Méthode 2 : API complète

```cpp
// Création d'un message personnalisé
auto errorMsg = Server::ErrorHandler::createErrorMessage(
    BINARY::ErrorCode::PACKET_LOSS,
    "Perte de 15% des paquets détectée"
);
socket->sendTo(errorMsg.data(), errorMsg.size(), clientAddr);

// Avec timestamp personnalisé
uint64_t specificTime = 1705234567000;
auto errorMsg = Server::ErrorHandler::createErrorMessage(
    BINARY::ErrorCode::GAME_ERROR,
    "Collision invalide détectée",
    specificTime
);
```

### Exemples d'Intégration

#### 1. Détection de perte de paquets

```cpp
void ServerCore::checkPacketLoss(Client& client) {
    float packetLoss = client.getPacketLoss();
    
    if (packetLoss > 20.0f) {
        auto errorMsg = Server::createPacketLossError(
            "Perte de " + std::to_string(static_cast<int>(packetLoss)) + "% des paquets"
        );
        _socket->sendTo(errorMsg.data(), errorMsg.size(), client.getAddress());
    }
}
```

#### 2. Gestion du serveur plein

```cpp
void MessageHandler::handleHello(const sockaddr_in& clientAddr) {
    if (_client_manager->getClientCount() >= MAX_CLIENTS) {
        auto errorMsg = Server::createServerFullError(
            "Le serveur est complet (7/7 joueurs). Réessayez plus tard."
        );
        _socket->sendTo(errorMsg.data(), errorMsg.size(), clientAddr);
        return;
    }
    // ... continuer la connexion
}
```

#### 3. Crash graceful

```cpp
void ServerCore::handleCriticalError(const std::exception& e) {
    std::string crashMsg = std::string("Erreur critique: ") + e.what();
    auto errorMsg = Server::createServerCrashError(crashMsg);
    
    // Notifier tous les clients
    _client_manager->broadcastToAll(errorMsg.data(), errorMsg.size());
    
    // Logger et arrêter proprement
    std::cerr << "[FATAL] " << crashMsg << std::endl;
    stop();
}
```

#### 4. Timeout de connexion

```cpp
void ClientManager::checkTimeouts() {
    auto now = std::chrono::steady_clock::now();
    
    for (auto& [clientId, client] : _clients) {
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            now - client.getLastActivity()
        ).count();
        
        if (elapsed > 30) {
            auto errorMsg = Server::createConnectionTimeoutError(
                "Aucune activité depuis " + std::to_string(elapsed) + " secondes"
            );
            _socket->sendTo(errorMsg.data(), errorMsg.size(), client.getAddress());
            removeClient(clientId);
        }
    }
}
```

#### 5. Validation de paquets

```cpp
void MessageHandler::processMessage(const uint8_t* data, size_t length, const sockaddr_in& addr) {
    try {
        BINARY::MessageType msgType = BINARY::BinaryProtocol::getMessageType(data, length);
        // ... traiter le message
    } catch (const std::runtime_error& e) {
        auto errorMsg = Server::createInvalidPacketError(
            std::string("Paquet malformé: ") + e.what()
        );
        _socket->sendTo(errorMsg.data(), errorMsg.size(), addr);
    }
}
```

## Utilisation Côté Client

### Enregistrement du Callback

```cpp
#include "Network/ManageClient.hpp"

ManageClient client(true); // debug mode activé

// Enregistrer un callback pour gérer les erreurs
client.setOnErrorHandler([](BINARY::ErrorCode code, const std::string& message, uint64_t timestamp) {
    std::cout << "Erreur reçue: " << message << std::endl;
    
    // Actions selon le code d'erreur
    switch (code) {
        case BINARY::ErrorCode::SERVER_CRASH:
        case BINARY::ErrorCode::CONNECTION_TIMEOUT:
            // Retourner au menu principal
            gameController.returnToMenu();
            break;
            
        case BINARY::ErrorCode::PACKET_LOSS:
            // Afficher un avertissement de latence
            showLatencyWarning(message);
            break;
            
        case BINARY::ErrorCode::SERVER_FULL:
            // Afficher message "Serveur plein"
            showServerFullDialog();
            break;
            
        default:
            // Logger pour debug
            logError(code, message, timestamp);
            break;
    }
});
```

### Comportements Automatiques

Le client effectue automatiquement certaines actions à la réception d'erreurs :

- **SERVER_CRASH, CONNECTION_TIMEOUT, SERVER_FULL, AUTHENTICATION_FAILED, VERSION_MISMATCH** :
  - Déconnexion automatique (`_connected = false`)
  - Affichage d'un message d'erreur formaté dans la console
  
- **PACKET_LOSS, INVALID_PACKET, NETWORK_ERROR, GAME_ERROR** :
  - Affichage d'un avertissement
  - Connexion maintenue

### Affichage Console Automatique

Lorsqu'une erreur est reçue, le client affiche automatiquement :

```
========================================
  ⚠️  ERREUR SERVEUR
  Type: SERVEUR PLEIN
  Code: 0x5
  Message: Le serveur est complet (7/7 joueurs)
  Timestamp: 1705234567232
========================================
```

## Bonnes Pratiques

### Côté Serveur

1. **Toujours notifier avant déconnexion**
   ```cpp
   // ❌ Mauvais
   clientManager.removeClient(clientId);
   
   // ✅ Bon
   auto msg = Server::createConnectionTimeoutError("Timeout détecté");
   socket->sendTo(msg.data(), msg.size(), client.getAddress());
   std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Laisser le temps d'envoyer
   clientManager.removeClient(clientId);
   ```

2. **Messages clairs et actionnables**
   ```cpp
   // ❌ Mauvais
   auto msg = Server::createServerFullError("Erreur");
   
   // ✅ Bon
   auto msg = Server::createServerFullError(
       "Serveur complet (7/7). Réessayez dans quelques minutes."
   );
   ```

3. **Ne pas spammer les erreurs**
   ```cpp
   // Limiter la fréquence des notifications de packet loss
   if (now - lastPacketLossNotification > std::chrono::seconds(5)) {
       auto msg = Server::createPacketLossError(...);
       socket->sendTo(msg.data(), msg.size(), addr);
       lastPacketLossNotification = now;
   }
   ```

### Côté Client

1. **Toujours enregistrer un callback**
   - Permet de réagir de manière appropriée aux erreurs
   - Améliore l'expérience utilisateur

2. **Gérer gracieusement les déconnexions**
   ```cpp
   client.setOnErrorHandler([&gameController](auto code, auto msg, auto ts) {
       if (code == BINARY::ErrorCode::SERVER_CRASH) {
           gameController.saveGameState();  // Sauvegarder avant de quitter
           gameController.returnToMenu();
       }
   });
   ```

3. **Logger pour debug**
   ```cpp
   void logError(BINARY::ErrorCode code, const std::string& msg, uint64_t ts) {
       std::ofstream logFile("errors.log", std::ios::app);
       logFile << "[" << ts << "] Code 0x" << std::hex 
               << static_cast<uint16_t>(code) << ": " << msg << std::endl;
   }
   ```

## Tests

### Test d'envoi d'erreur depuis le serveur

```cpp
// Dans ServerCore.cpp ou un fichier de test
void testErrorSystem() {
    // Test chaque type d'erreur
    std::vector<std::pair<BINARY::ErrorCode, std::string>> testCases = {
        {BINARY::ErrorCode::PACKET_LOSS, "Test packet loss"},
        {BINARY::ErrorCode::SERVER_CRASH, "Test crash"},
        {BINARY::ErrorCode::CONNECTION_TIMEOUT, "Test timeout"},
        // ... etc
    };
    
    for (const auto& [code, msg] : testCases) {
        auto errorMsg = Server::ErrorHandler::createErrorMessage(code, msg);
        _socket->broadcast(errorMsg.data(), errorMsg.size());
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
```

### Test de réception côté client

Vérifier que :
1. Le message s'affiche correctement dans la console
2. Le callback est appelé avec les bons paramètres
3. Les déconnexions automatiques fonctionnent pour les erreurs critiques

## Extension Future

Pour ajouter un nouveau code d'erreur :

1. **Ajouter dans `BinaryProtocol.hpp`** :
   ```cpp
   enum class ErrorCode : uint16_t {
       // ... codes existants
       NEW_ERROR = 0x0A
   };
   ```

2. **Ajouter dans `ErrorHandler.cpp`** :
   ```cpp
   case BINARY::ErrorCode::NEW_ERROR:
       return "Description de la nouvelle erreur";
   ```

3. **Créer un helper (optionnel)** dans `ErrorHandler.hpp` :
   ```cpp
   inline std::vector<uint8_t> createNewError(const std::string& details) {
       return ErrorHandler::createErrorMessage(BINARY::ErrorCode::NEW_ERROR, details);
   }
   ```

4. **Gérer côté client** dans `ProcessData.cpp` :
   ```cpp
   case BINARY::ErrorCode::NEW_ERROR:
       error_type = "NOUVELLE ERREUR";
       // Action spécifique si nécessaire
       break;
   ```

## Conclusion

Le système `ERROR_HANDLER` offre une gestion robuste et extensible des erreurs dans R-Type. Il permet :
- **Communication claire** des problèmes entre serveur et clients
- **Déconnexions gracieuses** avec notification préalable
- **Debugging facilité** avec timestamps et messages descriptifs
- **Expérience utilisateur améliorée** avec des messages explicites

Utilisez les helpers prédéfinis pour les cas courants et l'API complète pour les situations spécifiques.
