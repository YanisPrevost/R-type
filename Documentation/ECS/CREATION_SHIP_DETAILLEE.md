# Création d'un Ship - Explications Ligne par Ligne

## 🎯 Introduction : Comprendre les Callbacks

**Un callback, c'est quoi ?** → C'est une **fonction stockée dans une variable** pour être appelée plus tard.

```cpp
// ANALOGIE : Un réveil
std::function<void()> _on_alarm;  // Slot pour stocker "quoi faire"

// Tu programmes : "Quand ça sonne, fais ça"
_on_alarm = []() { cout << "Debout !"; };

// Plus tard, le réveil appelle
if (_on_alarm) {
    _on_alarm();  // Exécute "Debout !"
}
```

**Dans R-Type :**
- `ManageData` stocke des callbacks (`_on_ships_update`)
- `GameController` donne la fonction à exécuter (lambda avec code ECS)
- Quand le réseau reçoit `"SHIPS:..."`, `ManageData` **appelle** la fonction stockée

---

## Flux complet de la création d'un ship

### Étape 1 : Le serveur décide de la position

```cpp
// 📍 Server/src/Network/ClientManager.cpp (ligne 43-73)
int ClientManager::findOrCreateClient(const struct sockaddr_in& client_addr)
{
    // Cherche si ce client existe déjà
    for (auto& pair : _clients) {
        if (isSameAddress(pair.second.address, client_addr)) {
            pair.second.last_activity = std::chrono::steady_clock::now();
            return pair.second.client_id;  // Client existant → retourne son ID
        }
    }
    
    // NOUVEAU CLIENT → Obtenir un ID disponible
    int new_id = getNextAvailableId();
    if (new_id == -1) {
        std::cout << "[SERVER] Serveur plein" << std::endl;
        return -1;
    }
    
    // Créer les infos du client
    ClientInfo new_client;
    new_client.address = client_addr;
    new_client.client_id = new_id;
    new_client.connected = true;
    new_client.last_activity = std::chrono::steady_clock::now();

    // 🎯 CALCUL DE LA POSITION DU VAISSEAU
    float base_y = 300.0f;
    float spacing_y = 100.0f;
    new_client.ship_position.x = 100.0f;  // Position X fixe (à gauche)
    new_client.ship_position.y = base_y + (new_id - 1) * spacing_y;
    //                                      ↑
    //          Exemples :
    //          new_id=1 → y = 300 + (1-1)*100 = 300
    //          new_id=2 → y = 300 + (2-1)*100 = 400
    //          new_id=3 → y = 300 + (3-1)*100 = 500

    _clients[new_client.client_id] = new_client;
    return new_client.client_id;
}
```

**Qui décide de la position ?** → **Le SERVEUR** ! Pas le client.

---

### Étape 2 : Le serveur envoie la position au client

```cpp
// 📍 Server/src/Network/BroadcastData.cpp (ligne 32-59)
void MessageHandler::broadcastShipPositions()
{
    std::string message = "SHIPS:";
    bool first = true;

    // Pour chaque client connecté
    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected) {
            if (!first) {
                message += ";";  // Séparateur entre joueurs
            }
            // Format : "client_id,x,y"
            message += std::to_string(client.client_id) + ","
                    + std::to_string(client.ship_position.x) + ","
                    + std::to_string(client.ship_position.y);
            first = false;
        }
    }
    message += "\r\n";
    
    // Exemple : "SHIPS:1,100.000000,300.000000;2,100.000000,400.000000\r\n"
    //                 ↑              ↑         ↑             ↑
    //              Joueur 1      Position  Joueur 2     Position
    
    broadcastToAll(message);  // Envoie à TOUS les clients
}
```

**Le serveur envoie :** `"SHIPS:2,100.000000,400.000000\r\n"` → Tous les clients reçoivent ça.

---

### Étape 3 : Le client reçoit et parse le message

```cpp
// 📍 Client/src/Network/ManageData.cpp (ligne 76-105)
void ManageData::processMessage(const std::string& message)
{
    // ... (autres messages HELLO, ID, etc.)
    
    else if (message.find("SHIPS:") == 0) {
        std::string ships_str = message.substr(6);  // Enlève "SHIPS:"
        std::map<int, ShipData> ships;
        size_t pos = 0;
        
        // Parse "1,100,300;2,100,400;3,100,500"
        while (pos < ships_str.length()) {
            size_t semicolon_pos = ships_str.find(';', pos);
            std::string ship_data = (semicolon_pos != std::string::npos)
                ? ships_str.substr(pos, semicolon_pos - pos)
                : ships_str.substr(pos);
            
            // Parse "2,100,400"
            size_t comma1 = ship_data.find(',');
            size_t comma2 = ship_data.find(',', comma1 + 1);
            if (comma1 != std::string::npos && comma2 != std::string::npos) {
                ShipData ship;
                ship.client_id = std::stoi(ship_data.substr(0, comma1));  // 2
                ship.x = std::stof(ship_data.substr(comma1 + 1, comma2 - comma1 - 1));  // 100
                ship.y = std::stof(ship_data.substr(comma2 + 1));  // 400
                ships[ship.client_id] = ship;
            }
            if (semicolon_pos == std::string::npos) break;
            pos = semicolon_pos + 1;
        }
        
        // 🚀 APPEL DU CALLBACK STOCKÉ
        if (_on_ships_update) {
            _on_ships_update(ships);  // ← Exécute la lambda définie dans InitController.cpp
        }
    }
}
```

**Résultat du parsing :**
```cpp
ships[1] = {client_id: 1, x: 100.0, y: 300.0}
ships[2] = {client_id: 2, x: 100.0, y: 400.0}
```

---

---

### Étape 4 : Callback réseau - Décision de créer ou mettre à jour

```cpp
// 📍 Client/src/Controller/InitController.cpp (ligne 34-62)
void GameController::setupNetworkCallbacks()
{
    // ... (autres callbacks)
    
    // 🎯 CALLBACK SHIPS UPDATE - EXÉCUTÉ QUAND SHIPS: ARRIVE
    _client.setShipsUpdateCallback([this](const std::map<int, ShipData>& ships) {
        //                              ↑
        //          Map reçue de ManageData : {1: {id:1,x:100,y:300}, 2: {id:2,x:100,y:400}}
        
        // ÉTAPE A : Récupérer les IDs actuels du serveur
        std::set<int> current_ids;
        for (const auto& pair : ships) {
            current_ids.insert(pair.second.client_id);
        }
        // Exemple : current_ids = {1, 2, 3}
        
        // ÉTAPE B : Supprimer les joueurs déconnectés
        auto& registry = _ecs_manager.getRegistry();
        auto view = registry.view<Components::NetworkId>();
        std::vector<entt::entity> to_remove;
        
        for (auto entity : view) {
            auto& net_id = view.get<Components::NetworkId>(entity);
            // Si le joueur n'est plus dans la liste du serveur
            if (current_ids.find(net_id.client_id) == current_ids.end()) {
                to_remove.push_back(entity);  // Marquer pour suppression
            }
        }
        for (auto entity : to_remove) {
            auto& net_id = registry.get<Components::NetworkId>(entity);
            _ecs_manager.removePlayerShip(net_id.client_id);
        }
        
        // ÉTAPE C : Mettre à jour ou créer les vaisseaux
        for (const auto& pair : ships) {
            int client_id = pair.second.client_id;  // Ex: 2
            float x = pair.second.x;                // Ex: 100.0
            float y = pair.second.y;                // Ex: 400.0
            
            // Cherche si ce joueur existe déjà dans le registry
            auto entity = _ecs_manager.getEntityByClientId(client_id);
            
            if (entity != entt::null && registry.valid(entity)) {
                // ✅ Existe déjà → METTRE À JOUR la position
                _ecs_manager.updatePlayerPosition(client_id, x, y);
            } else {
                // ❌ N'existe PAS → CRÉER le ship
                _ecs_manager.createPlayerShip(client_id, x, y, _ship_texture);
                //                                        ↑   ↑
                //                          Position du serveur !
            }
        }
    });
}
```

**Première fois :** Joueur 2 n'existe pas → Appelle `createPlayerShip(2, 100.0, 400.0, texture)`

---

### Étape 5 : ECSManager délègue à EntityFactory

```cpp
// 📍 Client/src/ECS/ECSManager.cpp (ligne 13-19)
entt::entity ECSManager::createPlayerShip(int client_id, float x, float y, const sf::Texture& texture)
{
    // Appelle la factory pour créer l'entité
    auto entity = EntityFactory::createPlayerShip(_registry, client_id, x, y, texture);
    //                                                       ↑          ↑   ↑
    //                                          Registry + ID + Position du serveur
    
    // Stocke dans la map pour retrouver l'entité via client_id
    _network_entities[client_id] = entity;
    //                ↑            ↑
    //         client_id=2    →  Entity#5 (exemple)
    
    return entity;
}
```

**Map réseau :** `{2 → Entity#5}` pour retrouver rapidement "quelle entité correspond au joueur 2 ?"

**Méthode utilisée pour récupérer une entité :**
```cpp
// 📍 Client/src/ECS/ECSManager.cpp (ligne 23-30)
entt::entity ECSManager::getEntityByClientId(int client_id)
{
    auto it = _network_entities.find(client_id);  // Cherche client_id=2
    
    if (it != _network_entities.end()) {
        return it->second;  // Retourne Entity#5
    }
    return entt::null;  // Pas trouvé
}
```

**Méthode de mise à jour de position :**
```cpp
// 📍 Client/src/ECS/ECSManager.cpp (ligne 31-38)
void ECSManager::updatePlayerPosition(int client_id, float x, float y)
{
    auto entity = getEntityByClientId(client_id);
    if (entity != entt::null && _registry.valid(entity)) {
        auto& pos = _registry.get<Components::Position>(entity);
        pos.x = x;  // Met à jour X
        pos.y = y;  // Met à jour Y
    }
}
```

---

### Étape 6 : EntityFactory crée l'entité complète

```cpp
// 📍 Client/src/ECS/EntityFactory.cpp (ligne 23-52)
entt::entity createPlayerShip(entt::registry& registry, int client_id, float x, float y, const sf::Texture& texture)
{
    // 1️⃣ CRÉER L'ENTITÉ (juste un numéro)
    auto entity = registry.create();  // → Entity#5 (exemple)
    
    // 2️⃣ AJOUTER LE COMPOSANT POSITION
    registry.emplace<Components::Position>(entity, x, y);
    //                                             ↑   ↑
    //                     Position reçue du SERVEUR : (100.0, 400.0)
    
    // 3️⃣ AJOUTER LE COMPOSANT SPRITE
    auto& image = registry.emplace<Components::Sprite>(entity);
    image.texture = &texture;  // Pointeur vers texture partagée
    image.sprite.setTexture(*image.texture);
    image.current_frame = 0;  // Démarre à la première frame
    image.total_frames = 5;   // 5 frames d'animation
    image.frame_width = 33;   // Largeur d'une frame
    image.frame_height = 18;  // Hauteur d'une frame
    image.color_offset_y = getColorOffsetFromId(client_id);  // Calcule la couleur
    //                                          ↑
    //          client_id=2 → offset=18 (violet) car (2-1) % 5 = 1 → color_offsets[1] = 18
    image.scale = 2.0f;
    image.sprite.setScale(image.scale, image.scale);
    image.sprite.setTextureRect(sf::IntRect(0, image.color_offset_y, 33, 18));
    //                                       ↑      ↑                  ↑   ↑
    //                                   frame X   couleur Y      largeur hauteur
    //                          Premier carré de la spritesheet à y=18 (violet)
    
    // 4️⃣ AJOUTER LE COMPOSANT ANIMATION
    registry.emplace<Components::Animation>(entity, 0.1f);
    //                                              ↑
    //                           Vitesse : 0.1s par frame
    
    // 5️⃣ AJOUTER LE COMPOSANT NETWORKID
    registry.emplace<Components::NetworkId>(entity, client_id);
    //                                              ↑
    //                                      client_id = 2

    // 6️⃣ AJOUTER LE TAG PLAYERSHIP
    registry.emplace<Components::PlayerShip>(entity);
    //                                       ↑
    //                  Tag vide pour filtrer "entités de type joueur"

    return entity;  // Retourne Entity#5
}
```

**Fonction auxiliaire - Calcul de la couleur :**
```cpp
// 📍 Client/src/ECS/EntityFactory.cpp (ligne 12-21)
static int getColorOffsetFromId(int client_id)
{
    const int color_offsets[] = {0, 18, 36, 54, 72};
    //                           ↑   ↑   ↑   ↑   ↑
    //                        Jaune Violet Bleu Rouge Vert (Y dans spritesheet)
    const int num_colors = 5;

    if (client_id < 1 || client_id > 7) {
        return 0;  // Par défaut : jaune
    }
    return color_offsets[(client_id - 1) % num_colors];
    //                    ↑
    //    Exemples :
    //    client_id=1 → (1-1) % 5 = 0 → color_offsets[0] = 0  (jaune)
    //    client_id=2 → (2-1) % 5 = 1 → color_offsets[1] = 18 (violet)
    //    client_id=6 → (6-1) % 5 = 0 → color_offsets[0] = 0  (jaune - cycle)
}
```

---

## Explication détaillée : Pourquoi PlayerShip est un composant ?

### C'est un TAG (composant vide)

```cpp
struct PlayerShip {};  // ← Struct vide = TAG
```

**Pourquoi c'est un composant ?**

Parce qu'en ECS, **tout est composant** ! Même les "étiquettes".

### Scénario futur : Collisions

Imaginons plus tard, vous avez :
- Des vaisseaux joueurs
- Des vaisseaux ennemis
- Des projectiles joueurs
- Des projectiles ennemis

```cpp
// Collision entre projectile joueur et ennemi
auto playerProjectiles = registry.view<Components::Projectile, Components::PlayerOwned>();
auto enemies = registry.view<Components::EnemyShip>();

for (auto projectile : playerProjectiles) {
    auto& projPos = registry.get<Components::Position>(projectile);

    for (auto enemy : enemies) {
        auto& enemyPos = registry.get<Components::Position>(enemy);

        if (collision(projPos, enemyPos)) {
            // ✅ Dégâts à l'ennemi !
            registry.destroy(enemy);
        }
    }
}
```

**Grâce au tag `EnemyShip`**, vous filtrez UNIQUEMENT les ennemis, pas les joueurs !

### Alternative sans tag (MAUVAIS)

```cpp
// ❌ Sans tag - Comment savoir si c'est un ennemi ou un joueur ?
auto allEntities = registry.view<Components::Position>();

for (auto entity : allEntities) {
    // ??? C'est un joueur ? Un ennemi ? Un décor ? Aucune idée !
    // Il faut vérifier plein de trucs...
    if (!registry.all_of<Components::NetworkId>(entity) &&
        registry.all_of<Components::AI>(entity)) {
        // Peut-être un ennemi ?
    }
}
```

**Avec tag (BON) :**

```cpp
// ✅ Avec tag - Super clair !
auto enemies = registry.view<Components::EnemyShip>();

for (auto enemy : enemies) {
    // C'est forcément un ennemi, rien d'autre !
}
```

---

## 🔄 Résumé complet du flux avec callbacks

```
┌─────────────────────────────────────────────────────────────────────┐
│ PHASE 1 : CONFIGURATION DES CALLBACKS (au démarrage)               │
└─────────────────────────────────────────────────────────────────────┘
1. GameController::setupNetworkCallbacks()
   └─> _client.setShipsUpdateCallback([this](ships) { ... })
       └─> ManageClient::setShipsUpdateCallback(λ)
           └─> ManageData::setShipsUpdateCallback(λ)
               └─> _on_ships_update = λ  ← STOCKÉ dans ManageData


┌─────────────────────────────────────────────────────────────────────┐
│ PHASE 2 : EXÉCUTION (quand serveur envoie SHIPS:...)               │
└─────────────────────────────────────────────────────────────────────┘
1. SERVEUR
   └─> ClientManager::findOrCreateClient()
       └─> Calcule position : client_id=2 → (x=100, y=400)
   └─> MessageHandler::broadcastShipPositions()
       └─> Envoie UDP : "SHIPS:1,100,300;2,100,400\r\n"

2. CLIENT (Réseau)
   └─> ManageClient::receiveData()
       └─> ManageData::handleReceivedData(buffer)
           └─> ManageData::parseMessages()
               └─> ManageData::processMessage("SHIPS:1,100,300;2,100,400")
                   └─> Parse en map : {1: {id:1,x:100,y:300}, 2: {id:2,x:100,y:400}}
                   └─> if (_on_ships_update) _on_ships_update(ships);  ← APPEL CALLBACK

3. CLIENT (ECS - Exécution de la lambda)
   └─> InitController.cpp ligne 34-62 : Code de la lambda s'exécute
       ├─> Récupère les IDs actuels : {1, 2}
       ├─> Supprime joueurs déconnectés : removePlayerShip(client_id)
       └─> Pour chaque ship reçu :
           ├─> entity = getEntityByClientId(2)  ← Cherche si existe
           ├─> Si entity == entt::null (n'existe pas) :
           │   └─> createPlayerShip(2, 100, 400, texture)
           └─> Sinon (existe déjà) :
               └─> updatePlayerPosition(2, 100, 400)

4. ENTITYFACTORY (Création)
   └─> registry.create() → Entity#5
   └─> registry.emplace<Position>(Entity#5, 100, 400)  ← POSITION SERVEUR
   └─> registry.emplace<Sprite>(Entity#5)
       ├─> texture = pointeur vers texture partagée
       ├─> current_frame = 0 (première frame)
       ├─> total_frames = 5
       ├─> frame_width/height = 33x18
       ├─> color_offset_y = 18 (violet, car client_id=2)
       ├─> scale = 2.0
       └─> setTextureRect(0, 18, 33, 18) → Affiche frame 0, couleur violet
   └─> registry.emplace<Animation>(Entity#5, 0.1f)
   └─> registry.emplace<NetworkId>(Entity#5, 2)
   └─> registry.emplace<PlayerShip>(Entity#5)  ← TAG pour filtrer "joueur"

5. REGISTRY (État final)
   ┌──────────┬────────────┬──────────┬──────────┬───────────┬───────────┐
   │ Entity#5 │ Position   │  Sprite  │Animation │ NetworkId │PlayerShip │
   │          │ x=100      │ texture  │ speed=0.1│ id=2      │    ✓      │
   │          │ y=400      │ frame=0  │          │           │           │
   │          │            │ color=18 │          │           │           │
   └──────────┴────────────┴──────────┴──────────┴───────────┴───────────┘

6. RENDU (Chaque frame)
   └─> AnimationSystem::update() change current_frame : 0→1→2→3→4→0
   └─> RenderSystem::update() dessine à (100, 400) avec frame actuelle
```

---

## ❓ Réponses aux questions

### Q: Où est faite l'attribution de la position ?

**Réponse :** Ligne 28 de `Client/src/ECS/EntityFactory.cpp`

```cpp
registry.emplace<Components::Position>(entity, x, y);
//                                             ↑   ↑
//                     Position reçue du SERVEUR (100.0, 400.0)
```

**La position vient du serveur, pas du client !**

Flux complet :
1. **Serveur calcule** → `ClientManager.cpp` ligne 63-64 : `y = 300 + (new_id-1)*100`
2. **Serveur envoie** → `BroadcastData.cpp` ligne 34-48 : `"SHIPS:2,100,400"`
3. **Client parse** → `ManageData.cpp` ligne 76-105 : Extrait `{id:2, x:100, y:400}`
4. **Callback exécute** → `InitController.cpp` ligne 49-58 : Appelle `createPlayerShip(2, 100, 400, texture)`
5. **Factory crée** → `EntityFactory.cpp` ligne 28 : `emplace<Position>(entity, 100, 400)`

---

### Q: Pourquoi PlayerShip est un composant ?

**Réponse :** Pour **filtrer** les entités par type.

```cpp
// Dans Components.hpp
struct PlayerShip {};  // ← Struct vide = TAG
```

**Cas d'usage - Filtrage par tag :**

Imaginons plus tard, vous avez :
- Vaisseaux joueurs (`PlayerShip`)
- Vaisseaux ennemis (`EnemyShip`)
- Projectiles joueurs (`ProjectilePlayer`)
- Projectiles ennemis (`ProjectileEnemy`)

**Avec tag (BON) ✅ :**
```cpp
// Collision entre projectile joueur et ennemi
auto playerProjectiles = registry.view<Components::ProjectilePlayer, Components::Position>();
auto enemies = registry.view<Components::EnemyShip, Components::Position>();

for (auto projectile : playerProjectiles) {
    auto& projPos = registry.get<Components::Position>(projectile);

    for (auto enemy : enemies) {
        auto& enemyPos = registry.get<Components::Position>(enemy);

        if (collision(projPos, enemyPos)) {
            // ✅ Dégâts à l'ennemi uniquement !
            registry.destroy(enemy);
        }
    }
}
```

**Sans tag (MAUVAIS) ❌ :**
```cpp
auto allEntities = registry.view<Components::Position>();

for (auto entity : allEntities) {
    // ??? C'est un joueur ? Un ennemi ? Un décor ? Aucune idée !
    // Il faut vérifier plein de trucs...
    if (!registry.all_of<Components::NetworkId>(entity) &&
        registry.all_of<Components::AI>(entity)) {
        // Peut-être un ennemi ? Pas sûr...
    }
}
```

**Conclusion :** Les tags (composants vides) permettent de **catégoriser** les entités sans données supplémentaires.

---

### Q: Pourquoi `auto&` et pas `auto` ?

**Réponse :** Pour modifier **directement** le composant dans le registry.

```cpp
// ✅ BON - Référence
auto& sprite = registry.emplace<Sprite>(entity);
sprite.current_frame = 5;  // Modifie directement dans le registry

// ❌ MAUVAIS - Copie
auto sprite = registry.emplace<Sprite>(entity);
sprite.current_frame = 5;  // Modifie une COPIE locale, registry inchangé
```

**Exemple concret :**
```cpp
// Dans Systems.cpp
auto view = registry.view<Components::Sprite, Components::Animation>();

for (auto entity : view) {
    auto& sprite = view.get<Components::Sprite>(entity);  // ← Référence
    //   ↑ OBLIGATOIRE pour modifier le sprite dans le registry
    
    sprite.current_frame++;  // Modifie directement
}

// Si on enlève le &
for (auto entity : view) {
    auto sprite = view.get<Components::Sprite>(entity);  // ← Copie
    sprite.current_frame++;  // Modifie la copie locale
    // Le registry n'est PAS affecté → BUG !
}
```

**Règle :** Toujours utiliser `auto&` quand on modifie un composant !
