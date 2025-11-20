# Création d'un Ship - Explications Ligne par Ligne

## Flux complet de la création d'un ship

### Étape 1 : Le serveur décide de la position

```cpp
// Dans Server/src/Network/ClientManager.cpp
ShipPosition ClientManager::findOrCreateClient(int client_id, const std::string& ip, int port) {
    auto it = _clients.find(client_id);
    
    if (it == _clients.end()) {
        // NOUVEAU CLIENT → Calculer sa position
        ShipPosition ship_pos;
        ship_pos.x = 100.0f;                    // Position X fixe (à gauche)
        ship_pos.y = 300.0f + (client_id * 100.0f);  // Position Y selon l'ID
        
        // Exemples :
        // client_id 1 → y = 300 + (1 * 100) = 400
        // client_id 2 → y = 300 + (2 * 100) = 500
        // client_id 3 → y = 300 + (3 * 100) = 600
        
        _clients[client_id] = ClientInfo{ip, port, ship_pos};
        return ship_pos;
    }
    
    return it->second.ship_position;  // Client existant → retourne sa position actuelle
}
```

**Qui décide de la position ?** → **Le SERVEUR** ! Pas le client.

---

### Étape 2 : Le serveur envoie la position au client

```cpp
// Dans Server/src/Network/MessageHandler.cpp
void MessageHandler::broadcastShipPositions() {
    for (const auto& pair : _client_manager.getClients()) {
        int client_id = pair.first;
        const ClientInfo& client = pair.second;
        
        // Message SHIPS : "client_id:x:y"
        // Exemple : "2:100.0:500.0" (Joueur 2 à x=100, y=500)
        std::string message = "SHIPS " + 
                              std::to_string(client_id) + ":" +
                              std::to_string(client.ship_position.x) + ":" +
                              std::to_string(client.ship_position.y);
        
        // Envoie à TOUS les clients
        broadcast(message);
    }
}
```

**Le serveur envoie :** `"SHIPS 2:100.0:500.0"` → Tous les clients reçoivent ça.

---

### Étape 3 : Le client reçoit le message

```cpp
// Dans Client/src/Network/ManageData.cpp
void ManageData::parse(const std::string& data) {
    if (data.substr(0, 6) == "SHIPS ") {
        // Parse le message : "SHIPS 2:100.0:500.0,3:100.0:600.0,..."
        std::map<int, ShipData> ships;
        
        // Exemple après parsing :
        // ships[2] = {client_id: 2, x: 100.0, y: 500.0}
        // ships[3] = {client_id: 3, x: 100.0, y: 600.0}
        
        // Appelle le callback
        if (_ships_update_callback) {
            _ships_update_callback(ships);
        }
    }
}
```

**Le client parse :** `"SHIPS 2:100.0:500.0"` → `{client_id: 2, x: 100.0, y: 500.0}`

---

### Étape 4 : Callback réseau - Décision de créer ou mettre à jour

```cpp
// Dans Client/src/Controller/InitController.cpp
_client.setShipsUpdateCallback([this](const std::map<int, ShipData>& ships) {
    
    // Pour chaque joueur reçu du serveur
    for (const auto& pair : ships) {
        int client_id = pair.second.client_id;  // Ex: 2
        float x = pair.second.x;                // Ex: 100.0
        float y = pair.second.y;                // Ex: 500.0
        
        // Cherche si ce joueur existe déjà dans le registry
        auto& registry = _ecs_manager.getRegistry();
        auto entity = _ecs_manager.getEntityByClientId(client_id);
        
        if (entity == entt::null) {
            // ❌ N'existe PAS → CRÉER le ship
            _ecs_manager.createPlayerShip(client_id, x, y, _ship_texture);
            //                                        ↑   ↑
            //                          Position du serveur !
        } else {
            // ✅ Existe déjà → METTRE À JOUR la position
            _ecs_manager.updatePlayerPosition(client_id, x, y);
        }
    }
});
```

**Première fois :** Joueur 2 n'existe pas → Appelle `createPlayerShip(2, 100.0, 500.0, texture)`

---

### Étape 5 : ECSManager délègue à EntityFactory

```cpp
// Dans Client/src/ECS/ECSManager.cpp
entt::entity ECSManager::createPlayerShip(int client_id, float x, float y, const sf::Texture& texture) {
    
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

---

### Étape 6 : EntityFactory crée l'entité complète

```cpp
// Dans Client/src/ECS/EntityFactory.cpp
entt::entity createPlayerShip(entt::registry& registry, int client_id, float x, float y, const sf::Texture& texture) {
    
    // 1. Créer l'entité (juste un numéro)
    auto entity = registry.create();  // → Entity#5
    
    // 2. AJOUTER LE COMPOSANT POSITION
    registry.emplace<Components::Position>(entity, x, y);
    //                                             ↑   ↑
    //                             Position reçue du serveur : (100.0, 500.0)
    
    // 3. AJOUTER LE COMPOSANT SPRITE
    auto& sprite = registry.emplace<Components::Sprite>(entity);
    // ... (voir section suivante)
    
    // 4. AJOUTER LE COMPOSANT ANIMATION
    registry.emplace<Components::Animation>(entity, 0.1f);
    
    // 5. AJOUTER LE COMPOSANT NETWORKID
    registry.emplace<Components::NetworkId>(entity, client_id);
    //                                              ↑
    //                                      client_id = 2
    
    // 6. AJOUTER LE TAG PLAYERSHIP
    registry.emplace<Components::PlayerShip>(entity);
    
    return entity;  // Retourne Entity#5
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

## Explication ligne par ligne du setup du Sprite

### Ligne 1 : Créer et récupérer une référence au composant Sprite

```cpp
auto& sprite = registry.emplace<Components::Sprite>(entity);
```

**Que fait `emplace` ?**
1. Crée un composant `Components::Sprite` vide (avec le constructeur par défaut)
2. L'attache à l'entité `entity`
3. Retourne une **référence** à ce composant (`auto&`)

**Équivalent :**
```cpp
Components::Sprite sprite_temp;  // Crée un sprite vide
registry.add(entity, sprite_temp);  // L'attache à l'entité
auto& sprite = registry.get<Components::Sprite>(entity);  // Récupère la référence
```

**Pourquoi `auto&` et pas `auto` ?**
- `auto&` = **référence** → Modifie directement le composant dans le registry
- `auto` = **copie** → Modifierait une copie, le registry ne serait pas affecté

**Résultat :** `sprite` pointe vers le composant Sprite dans le registry.

---

### Ligne 2 : Stocker le pointeur vers la texture

```cpp
sprite.texture = &texture;
```

**Pourquoi un pointeur ?**

Parce que la texture est **partagée** entre tous les joueurs !

```cpp
// Dans GameController
sf::Texture _ship_texture;  // ← UNE SEULE texture pour TOUS les joueurs

// Lors de la création
_ecs_manager.createPlayerShip(client_id, x, y, _ship_texture);
//                                              ↑
//                            Passe la référence, pas une copie
```

**Si on copiait la texture :**
```cpp
// ❌ Mauvais : copier la texture
sprite.texture = texture;  // Copie 1 Mo de données par joueur !
// 10 joueurs → 10 Mo de mémoire gaspillée
```

**Avec pointeur :**
```cpp
// ✅ Bon : pointeur vers la texture partagée
sprite.texture = &texture;  // Copie 8 octets (taille d'un pointeur)
// 10 joueurs → 80 octets + 1 Mo de texture partagée
```

**Analogie :**
- Texture = Un livre dans une bibliothèque
- Pointeur = Un post-it avec "Va voir livre X, étagère 5"
- Tous les joueurs utilisent le MÊME livre (texture), pas besoin de 10 copies !

---

### Ligne 3 : Attacher la texture au sprite SFML

```cpp
sprite.sprite.setTexture(*sprite.texture);
```

**Décomposition :**
- `sprite` = Le composant `Components::Sprite`
- `sprite.sprite` = Le `sf::Sprite` SFML à l'intérieur du composant
- `*sprite.texture` = Déréférence le pointeur → obtient la vraie texture
- `setTexture()` = Fonction SFML qui dit "utilise cette texture pour l'affichage"

**Pourquoi `*sprite.texture` ?**

```cpp
sprite.texture        // Type: const sf::Texture*  (pointeur)
*sprite.texture       // Type: const sf::Texture&  (référence)
                      //       ↑ Déréférence le pointeur
```

`setTexture()` attend une **référence**, pas un pointeur.

**Analogie :**
- `sprite.texture` = "Adresse du livre : bibliothèque, étagère 5"
- `*sprite.texture` = "Le livre lui-même"
- `setTexture()` = "Utilise CE livre pour dessiner"

---

### Lignes 4-5 : Configuration de l'animation

```cpp
sprite.current_frame = 0;
sprite.total_frames = 5;
```

**Structure de la texture :**

```
Fichier: default.png (165x90 pixels)

┌───────┬───────┬───────┬───────┬───────┐
│Frame 0│Frame 1│Frame 2│Frame 3│Frame 4│  ← Couleur 1 (bleu)
│ 33x18 │ 33x18 │ 33x18 │ 33x18 │ 33x18 │
├───────┼───────┼───────┼───────┼───────┤
│Frame 0│Frame 1│Frame 2│Frame 3│Frame 4│  ← Couleur 2 (violet)
│ 33x18 │ 33x18 │ 33x18 │ 33x18 │ 33x18 │
├───────┼───────┼───────┼───────┼───────┤
│Frame 0│Frame 1│Frame 2│Frame 3│Frame 4│  ← Couleur 3 (vert)
└───────┴───────┴───────┴───────┴───────┘
```

**total_frames = 5** → Il y a 5 frames d'animation (0, 1, 2, 3, 4)

**current_frame = 0** → On commence à la première frame

**Plus tard, AnimationSystem changera `current_frame` :**
```cpp
// Dans Systems::AnimationSystem::update()
sprite.current_frame = (sprite.current_frame + 1) % 5;
// 0 → 1 → 2 → 3 → 4 → 0 (boucle)
```

---

### Lignes 6-7 : Taille d'une frame

```cpp
sprite.frame_width = 33;
sprite.frame_height = 18;
```

**Chaque frame fait 33x18 pixels.**

Ces valeurs servent à calculer le rectangle à afficher :

```cpp
// Calculer la position X de la frame actuelle
int frame_x = sprite.current_frame * sprite.frame_width;
//            ↓
// Frame 0 → 0 * 33 = 0     (pixels 0-33)
// Frame 1 → 1 * 33 = 33    (pixels 33-66)
// Frame 2 → 2 * 33 = 66    (pixels 66-99)
// Frame 3 → 3 * 33 = 99    (pixels 99-132)
// Frame 4 → 4 * 33 = 132   (pixels 132-165)
```

---

### Ligne 8 : Couleur du joueur

```cpp
sprite.color_offset_y = getColorOffsetFromId(client_id);
```

**Fonction `getColorOffsetFromId` :**

```cpp
static int getColorOffsetFromId(int client_id) {
    const int color_offsets[] = {0, 18, 36, 54, 72};
    //                           ↑   ↑   ↑   ↑   ↑
    //                         Bleu Violet Vert Rouge Bleu foncé
    
    return color_offsets[(client_id - 1) % 5];
}

// Exemples :
// client_id = 1 → (1-1) % 5 = 0 → color_offsets[0] = 0   (bleu)
// client_id = 2 → (2-1) % 5 = 1 → color_offsets[1] = 18  (violet)
// client_id = 3 → (3-1) % 5 = 2 → color_offsets[2] = 36  (vert)
// client_id = 4 → (4-1) % 5 = 3 → color_offsets[3] = 54  (rouge)
// client_id = 5 → (5-1) % 5 = 4 → color_offsets[4] = 72  (bleu foncé)
// client_id = 6 → (6-1) % 5 = 0 → color_offsets[0] = 0   (bleu, cycle)
```

**Pourquoi `% 5` ?**

Pour que ça boucle ! Si vous avez 10 joueurs mais seulement 5 couleurs :
- Joueur 1 → Bleu
- Joueur 2 → Violet
- Joueur 6 → Bleu (même couleur que joueur 1)

**Structure de la texture avec couleurs :**

```
Y=0   ┌───────┐ Couleur bleu (client_id 1, 6)
      │Frame 0│
Y=18  ├───────┤ Couleur violet (client_id 2, 7)
      │Frame 0│
Y=36  ├───────┤ Couleur vert (client_id 3)
      │Frame 0│
Y=54  ├───────┤ Couleur rouge (client_id 4)
      │Frame 0│
Y=72  ├───────┤ Couleur bleu foncé (client_id 5)
      │Frame 0│
Y=90  └───────┘
```

---

### Ligne 9 : Échelle du sprite

```cpp
sprite.scale = 2.0f;
```

**Le sprite original fait 33x18 pixels, c'est petit !**

**Avec `scale = 2.0f` :**
- Largeur affichée : 33 × 2 = 66 pixels
- Hauteur affichée : 18 × 2 = 36 pixels

C'est plus visible à l'écran.

---

### Ligne 10 : Appliquer l'échelle au sprite SFML

```cpp
sprite.sprite.setScale(sprite.scale, sprite.scale);
//                     ↑             ↑
//                  Scale X       Scale Y
//                  (2.0)         (2.0)
```

**Fonction SFML** qui agrandit le sprite de 2× en largeur ET en hauteur.

**Pourquoi stocker `sprite.scale` si on l'applique directement ?**

Pour le garder en mémoire. Plus tard, si vous voulez changer la taille :

```cpp
// Rendre le sprite plus gros quand il prend un power-up
sprite.scale = 3.0f;
sprite.sprite.setScale(sprite.scale, sprite.scale);
```

---

### Ligne 11 : Définir le rectangle de texture à afficher

```cpp
sprite.sprite.setTextureRect(sf::IntRect(0, sprite.color_offset_y, 33, 18));
//                                       ↑  ↑                      ↑   ↑
//                                       X  Y                      W   H
```

**`sf::IntRect` = Rectangle dans la texture**

**Paramètres :**
- `X = 0` → Commence à la frame 0 (première colonne)
- `Y = sprite.color_offset_y` → Ligne de la couleur (ex: 18 pour violet)
- `W = 33` → Largeur de la frame
- `H = 18` → Hauteur de la frame

**Exemple visuel pour joueur 2 (violet) :**

```
Texture complète (165x90) :

    X=0   X=33  X=66
Y=0  ┌─────┬─────┬─────┐ Bleu
     │ F0  │ F1  │ F2  │
Y=18 ├─────┼─────┼─────┤ Violet ← color_offset_y = 18
     │[F0] │ F1  │ F2  │    ↑
Y=36 ├─────┼─────┼─────┤    └─ Rectangle (0, 18, 33, 18)
     │ F0  │ F1  │ F2  │       Affiche cette zone !
     └─────┴─────┴─────┘

Rectangle :
X=0, Y=18 → Coin supérieur gauche
W=33, H=18 → Taille
```

**Ce rectangle sera mis à jour par AnimationSystem :**

```cpp
// Plus tard, quand current_frame change
int frame_x = sprite.current_frame * 33;
sprite.sprite.setTextureRect(sf::IntRect(
    frame_x,                    // X change : 0, 33, 66, 99, 132
    sprite.color_offset_y,      // Y reste 18 (violet)
    33, 18                      // Taille reste la même
));
```

---

## Résumé complet du flux

```
1. SERVEUR
   └─> Décide position : client_id=2 → (x=100, y=500)
   └─> Envoie : "SHIPS 2:100.0:500.0"

2. CLIENT (Réseau)
   └─> Reçoit et parse : {client_id: 2, x: 100.0, y: 500.0}
   └─> Callback : setupNetworkCallbacks()

3. CLIENT (ECS)
   └─> Cherche entité avec client_id=2 → Pas trouvé
   └─> Appelle : createPlayerShip(2, 100.0, 500.0, texture)

4. ENTITYFACTORY
   └─> registry.create() → Entity#5
   └─> registry.emplace<Position>(Entity#5, 100.0, 500.0)  ← POSITION ICI !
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
   └─> registry.emplace<PlayerShip>(Entity#5)  ← TAG pour identifier "joueur"

5. REGISTRY (État final)
   ┌──────────┬────────────┬──────────┬──────────┬───────────┬───────────┐
   │ Entity#5 │ Position   │  Sprite  │Animation │ NetworkId │PlayerShip │
   │          │ x=100      │ texture  │ speed=0.1│ id=2      │    ✓      │
   │          │ y=500      │ frame=0  │          │           │           │
   │          │            │ color=18 │          │           │           │
   └──────────┴────────────┴──────────┴──────────┴───────────┴───────────┘

6. RENDU (Chaque frame)
   └─> AnimationSystem change current_frame : 0→1→2→3→4→0
   └─> RenderSystem dessine à (100, 500) avec frame actuelle
```

---

## Réponses aux questions

### Q: Où est faite l'attribution de la position ?

**Réponse :** Ligne 26 de `EntityFactory.cpp`

```cpp
registry.emplace<Components::Position>(entity, x, y);
//                                             ↑   ↑
//                     Position reçue du SERVEUR (100.0, 500.0)
```

La position vient du serveur, pas du client !

---

### Q: Pourquoi PlayerShip est un composant ?

**Réponse :** Pour **filtrer** les entités.

Plus tard, vous aurez :
```cpp
auto players = registry.view<Components::PlayerShip>();  // Seulement joueurs
auto enemies = registry.view<Components::EnemyShip>();   // Seulement ennemis
```

C'est un **tag** (composant vide) pour dire "cette entité EST un vaisseau joueur".

Alternative sans tag → Très compliqué de savoir qui est qui !

---

### Q: Pourquoi `auto&` et pas `auto` ?

**Réponse :**

```cpp
auto& sprite = registry.emplace<Sprite>(entity);  // ✅ Référence
// Modifie directement le composant dans le registry

auto sprite = registry.emplace<Sprite>(entity);   // ❌ Copie
// Modifie une copie locale, le registry n'est PAS affecté
```

Toujours utiliser `auto&` pour modifier un composant !
