# Système de Callbacks R-Type

## Vue d'ensemble

Le projet R-Type utilise un système de callbacks extensif pour gérer la communication entre les différentes couches du code :

1. **Callbacks Réseau** : Communication Réseau -> Logique Client
2. **Callbacks Gameplay** : Communication Serveur -> Niveaux (ECS -> Gameplay)
3. **Callbacks UI** : Communication Logique -> Interface Utilisateur

Les callbacks permettent de découpler les composants et de rendre le code modulaire et testable.

---

## 1. Callbacks Réseau (Client)

### Objectif
Permettre au `ManageClient` (couche réseau) de notifier le `GameController` (couche logique) des événements réseau sans créer de dépendance circulaire.

### Architecture

**Déclaration des types de callbacks** (dans `ManageClient.hpp` ou `GameController.hpp`) :

```cpp
using PlayerUpdateCallback = std::function<void(int32_t id, float x, float y)>;
using EnemySpawnCallback = std::function<void(int32_t id, float x, float y, uint8_t type)>;
using GameInfoCallback = std::function<void(uint8_t level, uint8_t wave, uint8_t total, int32_t enemies)>;
```

**Enregistrement des callbacks** (dans `ManageClient.hpp`) :

```cpp
class ManageClient {
private:
    PlayerUpdateCallback _on_player_update;
    EnemySpawnCallback _on_enemy_spawn;
    GameInfoCallback _on_game_info;

public:
    void setOnPlayerUpdate(PlayerUpdateCallback callback) { _on_player_update = callback; }
    void setOnEnemySpawn(EnemySpawnCallback callback) { _on_enemy_spawn = callback; }
    void setOnGameInfo(GameInfoCallback callback) { _on_game_info = callback; }
};
```

**Appel des callbacks lors de la réception** (dans `ManageClient.cpp` ou `ManageData.cpp`) :

```cpp
void ManageData::handlePlayerUpdate(const std::vector<char>& buffer) {
    int32_t count;
    size_t offset = deserializePlayerUpdate(buffer, count, positions);

    for (auto& [id, x, y] : positions) {
        if (_on_player_update) {
            _on_player_update(id, x, y);
        }
    }
}

void ManageData::handleGameInfo(const std::vector<char>& buffer) {
    uint8_t level, wave, total;
    int32_t enemies;
    deserializeGameInfo(buffer, level, wave, total, enemies);

    if (_on_game_info) {
        _on_game_info(level, wave, total, enemies);
    }
}
```

**Configuration des callbacks** (dans `InitController.cpp` ou `GameController.cpp`) :

```cpp
void GameController::setupNetworkCallbacks() {
    // Callback pour mise à jour des joueurs
    _client.setOnPlayerUpdate([this](int32_t id, float x, float y) {
        _ecs_manager.updatePlayerPosition(id, x, y);
    });

    // Callback pour apparition d'ennemi
    _client.setOnEnemySpawn([this](int32_t id, float x, float y, uint8_t type) {
        _ecs_manager.createEnemy(id, x, y, type, _enemy_textures[type]);
    });

    // Callback pour informations de jeu
    _client.setOnGameInfo([this](uint8_t level, uint8_t wave, uint8_t total, int32_t enemies) {
        _current_level = level;
        _current_wave = wave;
        _total_waves = total;
        _enemies_remaining = enemies;
    });
}
```

### Flux de données

```
1. Serveur envoie message GAME_INFO [0x19 01 02 03 00 00 00 05]
2. ManageClient::receiveData() reçoit le buffer
3. ManageData::handleGameInfo() désérialise les données
4. _on_game_info(1, 2, 3, 5) est appelé
5. Lambda dans GameController met à jour les variables
6. BaseGame::renderGameInfo() affiche les infos à l'écran
```

### Messages réseau avec callbacks

| Message | Callback | Paramètres |
|---------|----------|------------|
| PLAYER_UPDATE (0x04) | `_on_player_update` | id, x, y |
| ENEMY_SPAWN (0x12) | `_on_enemy_spawn` | id, x, y, type |
| ENEMY_UPDATE (0x13) | `_on_enemy_update` | vector<EnemyData> |
| ENEMY_DESTROY (0x14) | `_on_enemy_destroy` | id |
| ENEMY_HIT (0x15) | `_on_enemy_hit` | enemy_id, missile_id, missile_type, remaining_hp, x, y |
| MISSILE_SPAWN (0x10) | `_on_missile_spawn` | id, x, y, type, vx |
| MISSILE_DISPAWN (0x11) | `_on_missile_dispawn` | id |
| PLAYER_COLLISION (0x16) | `_on_player_collision` | player_id, enemy_id, damage, hp, x, y |
| PLAYER_DEATH (0x17) | `_on_player_death` | player_id, missile_type, x, y |
| PLAYER_HATS (0x18) | `_on_player_hats` | map<player_id, hat_id> |
| GAME_INFO (0x19) | `_on_game_info` | level, wave, total, enemies |
| POWERUP_SPAWN (0x1A) | `_on_powerup_spawn` | id, x, y, type |
| POWERUP_COLLECT (0x1B) | `_on_powerup_collect` | player_id, powerup_id |
| PLAYER_SHIELD (0x1C) | `_on_player_shield` | player_id, active |
| NUKE_ACTIVATION (0x1D) | `_on_nuke_activation` | - |
| BOSS_ANIMATION (0x1E) | `_on_boss_animation` | boss_id |

---

## 2. Callbacks Gameplay (Serveur)

### Objectif
Permettre aux systèmes ECS (comme CollisionSystem) de notifier les niveaux (Level1, Level2...) des événements gameplay sans créer de dépendance directe.

### Architecture

**Déclaration du type de callback** (dans `Systems.hpp`) :

```cpp
using EnemyKilledCallback = std::function<void()>;
```

**Ajout du callback au système** (dans `Systems.hpp`) :

```cpp
void CollisionDetection(
    entt::registry& registry,
    BroadcastCallback broadcast,
    EnemyKilledCallback enemyKilledCallback  // Callback ajouté
);
```

**Appel du callback dans le système** (dans `Collisions.cpp`) :

```cpp
void CollisionSystem::destroyMarkedEntities() {
    for (auto entity : _enemies_to_destroy) {
        _registry.destroy(entity);
        
        // Notifier le niveau qu'un ennemi a été tué
        if (_enemy_killed_callback) {
            _enemy_killed_callback();
        }
    }
    _enemies_to_destroy.clear();
}
```

**Configuration du callback dans ServerCore** (dans `ServerCore.cpp`) :

```cpp
void ServerCore::gameLoop() {
    while (_running) {
        // ...
        
        // Passer un lambda qui appelle la méthode du niveau
        CollisionDetection(
            _registry,
            [this](const std::vector<char>& msg) { broadcast(msg); },
            [this]() {
                if (_current_level) {
                    _current_level->onEnemyKilled();
                }
            }
        );
        
        // ...
    }
}
```

**Réaction dans le niveau** (dans `Level1.cpp`) :

```cpp
void Level1::onEnemyKilled() {
    _enemiesKilledInWave++;
    
    std::cout << "[LEVEL1] Enemy killed! ("
              << _enemiesKilledInWave << "/" << _enemiesSpawnedInWave
              << " in wave " << _currentWave << ")" << std::endl;
    
    checkWaveCompleted();
}

void Level1::checkWaveCompleted() {
    if (_enemiesKilledInWave >= _enemiesSpawnedInWave) {
        std::cout << "[LEVEL1] Wave " << _currentWave << " completed!" << std::endl;
        
        if (_currentWave < _totalWaves) {
            _nextWaveTime = _lastUpdateTime + 2.0f;  // Délai de 2 secondes
        }
    }
}
```

### Flux de données

```
1. Missile touche un ennemi
2. CollisionSystem::checkCollisions() marque l'ennemi pour destruction
3. CollisionSystem::destroyMarkedEntities() détruit l'entité
4. _enemy_killed_callback() est appelé
5. Lambda dans ServerCore appelle _current_level->onEnemyKilled()
6. Level1::onEnemyKilled() incrémente _enemiesKilledInWave
7. Level1::checkWaveCompleted() vérifie si la vague est terminée
8. Si terminée, Level1::update() démarre la vague suivante après délai
```

### Pourquoi ce callback est critique

Sans ce callback, le système de vagues ne fonctionne pas correctement :

**Problème original** : Seuls les ennemis sortant de l'écran déclenchaient `onEnemyKilled()`, pas ceux détruits par collision.

**Solution** : Ajouter un callback dans CollisionSystem pour notifier le niveau à chaque destruction.

**Résultat** : Progression correcte des vagues (3 ennemis -> 5 ennemis -> 7 ennemis).

---

## 3. Callbacks UI (Client)

### Objectif
Mettre à jour l'interface utilisateur (affichage niveau/vague) depuis la logique de jeu.

### Exemple : Affichage des informations de jeu

**Dans BaseGame.hpp** :

```cpp
class BaseGame {
protected:
    uint8_t _level_number = 1;
    uint8_t _current_wave = 0;
    uint8_t _total_waves = 0;
    int32_t _enemies_remaining = 0;

public:
    void updateGameInfo(uint8_t level, uint8_t wave, uint8_t total, int32_t enemies);
    void renderGameInfo(sf::RenderWindow& window);
};
```

**Dans BaseGame.cpp** :

```cpp
void BaseGame::updateGameInfo(uint8_t level, uint8_t wave, uint8_t total, int32_t enemies) {
    _level_number = level;
    _current_wave = wave;
    _total_waves = total;
    _enemies_remaining = enemies;
}

void BaseGame::renderGameInfo(sf::RenderWindow& window) {
    std::string info = "Level : " + std::to_string(_level_number) + "\n"
                     + "Wave : " + std::to_string(_current_wave) + "/" + std::to_string(_total_waves) + "\n"
                     + "Total Enemy remaining : " + std::to_string(_enemies_remaining);
    
    _info_text.setString(info);
    // Position en haut à droite
    sf::FloatRect bounds = _info_text.getLocalBounds();
    _info_text.setPosition(1920 - bounds.width - 30, 30);
    
    window.setView(_uiView);
    window.draw(_info_text);
}
```

**Configuration dans InitController.cpp** :

```cpp
_controller.setOnGameInfo([this](uint8_t level, uint8_t wave, uint8_t total, int32_t enemies) {
    updateGameInfo(level, wave, total, enemies);
});
```

---

## 4. Pattern général

### Étapes pour ajouter un nouveau callback

1. **Déclarer le type de callback** :
```cpp
using MyCallback = std::function<void(int param1, float param2)>;
```

2. **Ajouter un membre privé dans la classe source** :
```cpp
class SourceClass {
private:
    MyCallback _my_callback;
public:
    void setMyCallback(MyCallback callback) { _my_callback = callback; }
};
```

3. **Appeler le callback au bon moment** :
```cpp
void SourceClass::someMethod() {
    // ... logique ...
    if (_my_callback) {
        _my_callback(42, 3.14f);
    }
}
```

4. **Enregistrer le callback dans la classe consommatrice** :
```cpp
void ConsumerClass::setup() {
    _source.setMyCallback([this](int param1, float param2) {
        // Réagir à l'événement
        handleEvent(param1, param2);
    });
}
```

### Avantages du pattern

- **Découplage** : Les classes n'ont pas besoin de se connaître directement
- **Flexibilité** : Facile d'ajouter ou modifier des callbacks
- **Testabilité** : Chaque composant peut être testé indépendamment
- **Extensibilité** : Plusieurs consommateurs peuvent écouter le même événement

### Conventions de nommage

- Type de callback : `XxxCallback` (ex: `EnemyKilledCallback`)
- Membre privé : `_on_xxx` (ex: `_on_enemy_spawn`)
- Setter : `setOnXxx` (ex: `setOnEnemySpawn`)
- Vérification avant appel : `if (_on_xxx) { _on_xxx(...); }`

---

## 5. Exemple complet : GAME_INFO

### Serveur (émission)

**ServerCore.cpp** :
```cpp
void ServerCore::sendGameInfo() {
    if (!_current_level) return;
    
    GameInfoData info;
    info.level_number = 1;
    info.current_wave = _current_level->getCurrentWave();
    info.total_waves = _current_level->getTotalWaves();
    info.enemies_remaining = _current_level->getEnemyCount();
    
    std::vector<char> msg = serializeGameInfo(info);
    broadcast(msg);
}
```

### Réseau (désérialisation)

**ManageData.cpp** :
```cpp
void ManageData::handleGameInfo(const std::vector<char>& buffer) {
    uint8_t level, wave, total;
    int32_t enemies;
    
    deserializeGameInfo(buffer, level, wave, total, enemies);
    
    if (_on_game_info) {
        _on_game_info(level, wave, total, enemies);
    }
}
```

### Client (réception et affichage)

**InitController.cpp** :
```cpp
void GameController::setupCallbacks() {
    _client.setOnGameInfo([this](uint8_t level, uint8_t wave, uint8_t total, int32_t enemies) {
        updateGameInfo(level, wave, total, enemies);
    });
}
```

**BaseGame.cpp** :
```cpp
void BaseGame::updateGameInfo(uint8_t level, uint8_t wave, uint8_t total, int32_t enemies) {
    _level_number = level;
    _current_wave = wave;
    _total_waves = total;
    _enemies_remaining = enemies;
}

void BaseGame::render() {
    // ...
    renderGameInfo(_window);
}
```

### Flux complet

```
[Serveur]
Level1::update() -> checkWaveCompleted() -> modifie _currentWave
    |
    v
ServerCore::gameLoop() -> sendGameInfo()
    |
    v
serializeGameInfo() -> [0x19 01 02 03 00 00 00 05]
    |
    v
broadcast() -> envoie à tous les clients

[Réseau]
    |
    v
Client reçoit le buffer

[Client]
    |
    v
ManageClient::receiveData() -> buffer
    |
    v
ManageData::handleGameInfo(buffer)
    |
    v
deserializeGameInfo(buffer) -> level=1, wave=2, total=3, enemies=5
    |
    v
_on_game_info(1, 2, 3, 5)
    |
    v
Lambda dans GameController
    |
    v
BaseGame::updateGameInfo(1, 2, 3, 5)
    |
    v
Membre _current_wave = 2, _total_waves = 3, etc.
    |
    v
BaseGame::renderGameInfo()
    |
    v
Affichage : "Level : 1\nWave : 2/3\nTotal Enemy remaining : 5"
```

---

## 6. Liste complète des callbacks du projet

### Callbacks Réseau (Client)

| Callback | Fichier | Déclencheur | Action |
|----------|---------|-------------|--------|
| `_on_player_update` | ManageClient | PLAYER_UPDATE (0x04) | Met à jour position joueur dans ECS |
| `_on_enemy_spawn` | ManageClient | ENEMY_SPAWN (0x12) | Crée entité ennemi dans ECS |
| `_on_enemy_update` | ManageClient | ENEMY_UPDATE (0x13) | Met à jour positions ennemis |
| `_on_enemy_destroy` | ManageClient | ENEMY_DESTROY (0x14) | Détruit entité ennemi dans ECS |
| `_on_enemy_hit` | ManageClient | ENEMY_HIT (0x15) | Affiche effet de hit sur ennemi |
| `_on_missile_spawn` | ManageClient | MISSILE_SPAWN (0x10) | Crée entité missile dans ECS |
| `_on_missile_dispawn` | ManageClient | MISSILE_DISPAWN (0x11) | Détruit entité missile dans ECS |
| `_on_player_collision` | ManageClient | PLAYER_COLLISION (0x16) | Affiche effet collision joueur |
| `_on_player_death` | ManageClient | PLAYER_DEATH (0x17) | Gère mort du joueur |
| `_on_game_info` | ManageClient | GAME_INFO (0x19) | Met à jour UI niveau/vague |

### Callbacks Gameplay (Serveur)

| Callback | Fichier | Déclencheur | Action |
|----------|---------|-------------|--------|
| `EnemyKilledCallback` | Systems.hpp | Collision missile-ennemi | Incrémente compteur vague dans Level |
| `BroadcastCallback` | ServerCore | Tout événement gameplay | Envoie message à tous les clients |

### Callbacks UI (Client)

| Callback | Fichier | Déclencheur | Action |
|----------|---------|-------------|--------|
| Button onClick | Button.hpp | Clic sur bouton | Execute action associée (lambda) |

---

## 7. Debugging des callbacks

### Vérifier qu'un callback est enregistré

```cpp
void SourceClass::someMethod() {
    if (_my_callback) {
        std::cout << "[DEBUG] Callback is registered" << std::endl;
        _my_callback(param1, param2);
    } else {
        std::cout << "[WARNING] Callback is NOT registered!" << std::endl;
    }
}
```

### Tracer l'exécution d'un callback

```cpp
_source.setMyCallback([this](int param1, float param2) {
    std::cout << "[CALLBACK] Received: " << param1 << ", " << param2 << std::endl;
    handleEvent(param1, param2);
});
```

### Erreurs courantes

1. **Callback non enregistré** : Vérifier que `setOnXxx()` est appelé avant utilisation
2. **Callback appelé trop tôt** : S'assurer que les objets capturés par lambda existent encore
3. **Capture incorrecte** : Utiliser `[this]` pour capturer le contexte, `[&]` pour les références locales
4. **Callback appelé plusieurs fois** : Vérifier qu'il n'y a qu'un seul appel par événement

---

## Conclusion

Le système de callbacks est essentiel à l'architecture du projet R-Type. Il permet :

- Une communication unidirectionnelle claire (Réseau -> Logique, ECS -> Gameplay, Logique -> UI)
- Un découplage fort entre les composants
- Une extensibilité facile pour ajouter de nouvelles fonctionnalités
- Une testabilité améliorée de chaque composant

Pour ajouter une nouvelle fonctionnalité, il suffit de :
1. Définir le type de callback
2. Ajouter le setter dans la classe source
3. Appeler le callback au bon moment
4. Enregistrer le callback dans la classe consommatrice
