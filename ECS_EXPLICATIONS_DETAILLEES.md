# ECS - Explications Détaillées pour Comprendre

## Qu'est-ce que le Registry ?

### Définition simple
Le **registry** (`entt::registry`) est comme une **base de données** qui stocke :
- Toutes les entités du jeu
- Tous leurs composants
- Les relations entre entités et composants

C'est le **conteneur central** de l'ECS. Tout passe par lui.

### Analogie concrète

Imaginez un grand tableau Excel :

```
┌──────────┬──────────┬──────────┬──────────┬──────────┬──────────┐
│ Entity   │ Position │  Sprite  │Animation │NetworkId │PlayerShip│
├──────────┼──────────┼──────────┼──────────┼──────────┼──────────┤
│ Entity#0 │  ✓       │  ✓       │  ✓       │  ✓       │  ✓       │
│ Entity#1 │  ✓       │  ✓       │  ✓       │  ✓       │  ✓       │
│ Entity#2 │  ✓       │  ✓       │  ✓       │  ✓       │  ✓       │
│ Entity#3 │  ✓       │          │          │          │          │
│ Entity#4 │  ✓       │  ✓       │          │          │          │
└──────────┴──────────┴──────────┴──────────┴──────────┴──────────┘
```

- **Colonnes** = Types de composants (Position, Sprite, etc.)
- **Lignes** = Entités (vaisseaux, ennemis, projectiles, etc.)
- **✓** = Cette entité possède ce composant

Le **registry** gère ce tableau automatiquement !

---

## Comment ça fonctionne dans votre code ?

### 1. Création du Registry

```cpp
// Dans ECSManager.hpp
class ECSManager {
private:
    entt::registry _registry;  // ← La base de données !
```

**Un seul registry** par jeu. Il contient TOUT.

---

### 2. Créer une entité

```cpp
// Dans EntityFactory::createPlayerShip()
auto entity = registry.create();
```

**Que fait `registry.create()` ?**
1. Créé un nouvel ID unique (ex: `Entity#0`, `Entity#1`, etc.)
2. Ajoute une ligne vide dans le tableau
3. Retourne cet ID (`entt::entity`)

**`entt::entity` c'est quoi ?**
C'est juste un **numéro** (un entier). C'est l'identifiant unique de l'entité.

```cpp
entt::entity entity = registry.create();
// entity = 0, 1, 2, 3... (numéro auto-incrémenté)
```

---

### 3. Ajouter des composants à une entité

```cpp
// Dans EntityFactory::createPlayerShip()
registry.emplace<Components::Position>(entity, x, y);
registry.emplace<Components::Sprite>(entity);
registry.emplace<Components::NetworkId>(entity, client_id);
registry.emplace<Components::PlayerShip>(entity);
```

**Que fait `registry.emplace<Composant>(entity, ...params)` ?**
1. Trouve la ligne de l'`entity` dans le tableau
2. Crée le composant avec les paramètres
3. Le stocke dans la colonne correspondante

**Exemple visuel :**

```cpp
auto entity = registry.create();  // Crée Entity#0

registry.emplace<Components::Position>(entity, 100.0f, 200.0f);
// ┌──────────┬──────────────┐
// │ Entity#0 │ Position     │
// │          │ x=100, y=200 │
// └──────────┴──────────────┘

registry.emplace<Components::NetworkId>(entity, 42);
// ┌──────────┬──────────────┬───────────────┐
// │ Entity#0 │ Position     │ NetworkId     │
// │          │ x=100, y=200 │ client_id=42  │
// └──────────┴──────────────┴───────────────┘

registry.emplace<Components::PlayerShip>(entity);
// ┌──────────┬──────────────┬───────────────┬───────────┐
// │ Entity#0 │ Position     │ NetworkId     │ PlayerShip│
// │          │ x=100, y=200 │ client_id=42  │    ✓      │
// └──────────┴──────────────┴───────────────┴───────────┘
```

---

### 4. Récupérer un composant

```cpp
// Lire un composant
auto& pos = registry.get<Components::Position>(entity);
std::cout << "x=" << pos.x << ", y=" << pos.y << std::endl;

// Modifier un composant
auto& pos = registry.get<Components::Position>(entity);
pos.x = 500.0f;  // Bouge l'entité
```

**`registry.get<Composant>(entity)` retourne une référence** au composant stocké.

---

### 5. Vérifier si une entité a un composant

```cpp
if (registry.all_of<Components::PlayerShip>(entity)) {
    std::cout << "C'est un vaisseau joueur !" << std::endl;
}

if (registry.any_of<Components::Sprite, Components::Animation>(entity)) {
    std::cout << "A au moins un sprite OU une animation" << std::endl;
}
```

---

### 6. Supprimer un composant ou une entité

```cpp
// Retirer un composant
registry.remove<Components::Animation>(entity);

// Détruire complètement l'entité
registry.destroy(entity);
```

---

## Les Views : Filtrer les entités

### C'est quoi une View ?

Une **view** est comme une **requête SQL** sur le registry :
- "Donne-moi toutes les entités qui ont Position ET Sprite"
- "Donne-moi tous les PlayerShip avec NetworkId"

```cpp
auto view = registry.view<Components::Position, Components::Sprite>();
```

**Que fait `registry.view<...>()` ?**
1. Cherche dans le tableau toutes les lignes qui ont **tous** les composants demandés
2. Retourne un objet itérable (comme un `std::vector`)

---

### Exemples de Views

#### Exemple 1 : Afficher tous les sprites

```cpp
// Dans Systems::RenderSystem::update()
auto view = registry.view<Components::Position, Components::Sprite>();

for (auto entity : view) {
    // entity = Entity#0, Entity#1, Entity#2...
    
    auto& pos = view.get<Components::Position>(entity);
    auto& sprite = view.get<Components::Sprite>(entity);
    
    sprite.sprite.setPosition(pos.x, pos.y);
    window.draw(sprite.sprite);
}
```

**Équivalent SQL :**
```sql
SELECT entity, Position, Sprite 
FROM registry 
WHERE Position IS NOT NULL 
  AND Sprite IS NOT NULL;
```

---

#### Exemple 2 : Animer seulement les entités animées

```cpp
// Dans Systems::AnimationSystem::update()
auto view = registry.view<Components::Sprite, Components::Animation>();

for (auto entity : view) {
    auto& sprite = view.get<Components::Sprite>(entity);
    auto& anim = view.get<Components::Animation>(entity);
    
    // Change la frame du sprite
    if (anim.clock.getElapsedTime().asSeconds() >= anim.animation_speed) {
        sprite.current_frame++;
        anim.clock.restart();
    }
}
```

**Tableau filtré :**
```
┌──────────┬──────────┬──────────┐
│ Entity   │  Sprite  │Animation │
├──────────┼──────────┼──────────┤
│ Entity#0 │    ✓     │    ✓     │  ← Sera animé
│ Entity#1 │    ✓     │    ✓     │  ← Sera animé
│ Entity#2 │    ✓     │    ✓     │  ← Sera animé
│ Entity#3 │    ✓     │          │  ← IGNORÉ (pas d'Animation)
│ Entity#4 │          │    ✓     │  ← IGNORÉ (pas de Sprite)
└──────────┴──────────┴──────────┘
```

---

#### Exemple 3 : Trouver un joueur par son client_id

```cpp
// Dans InitController::setupNetworkCallbacks()
auto view = registry.view<Components::NetworkId>();

for (auto entity : view) {
    auto& net_id = view.get<Components::NetworkId>(entity);
    
    if (net_id.client_id == 42) {
        // Trouvé l'entité du joueur 42 !
        auto& pos = registry.get<Components::Position>(entity);
        pos.x = 300.0f;  // Téléporter le joueur
        break;
    }
}
```

---

## Flux complet dans votre code R-Type

### 1. **Serveur envoie : "Le joueur 2 est à (400, 300)"**

```cpp
// Dans InitController::setupNetworkCallbacks()
_client.setShipsUpdateCallback([this](const std::map<int, ShipData>& ships) {
    for (const auto& pair : ships) {
        int client_id = pair.second.client_id;  // 2
        float x = pair.second.x;                // 400
        float y = pair.second.y;                // 300
        
        // Cherche si le joueur 2 existe déjà
        auto& registry = _ecs_manager.getRegistry();
        auto entity = _ecs_manager.getEntityByClientId(client_id);
        
        if (entity == entt::null) {
            // Nouveau joueur → Créer l'entité
            _ecs_manager.createPlayerShip(client_id, x, y, _ship_texture);
        } else {
            // Joueur existe → Mettre à jour sa position
            _ecs_manager.updatePlayerPosition(client_id, x, y);
        }
    }
});
```

---

### 2. **Création du vaisseau (si nouveau joueur)**

```cpp
// Dans EntityFactory::createPlayerShip()
entt::entity createPlayerShip(entt::registry& registry, int client_id, float x, float y, const sf::Texture& texture) {
    auto entity = registry.create();  // Crée Entity#2
    
    // Ajoute les composants
    registry.emplace<Components::Position>(entity, x, y);           // x=400, y=300
    registry.emplace<Components::NetworkId>(entity, client_id);     // client_id=2
    
    auto& sprite = registry.emplace<Components::Sprite>(entity);
    sprite.texture = &texture;
    sprite.color_offset_y = getColorOffsetFromId(client_id);        // Couleur violette
    // ... config sprite
    
    registry.emplace<Components::Animation>(entity, 0.1f);
    registry.emplace<Components::PlayerShip>(entity);
    
    return entity;
}
```

**Résultat dans le registry :**
```
┌──────────┬──────────────┬───────────┬──────────┬──────────┬───────────┐
│ Entity   │ Position     │ NetworkId │  Sprite  │Animation │PlayerShip │
├──────────┼──────────────┼───────────┼──────────┼──────────┼───────────┤
│ Entity#2 │ x=400, y=300 │ id=2      │    ✓     │    ✓     │     ✓     │
└──────────┴──────────────┴───────────┴──────────┴──────────┴───────────┘
```

---

### 3. **Mise à jour de la position (si joueur existe)**

```cpp
// Dans ECSManager::updatePlayerPosition()
void ECSManager::updatePlayerPosition(int client_id, float x, float y) {
    auto entity = getEntityByClientId(client_id);  // Trouve Entity#2
    
    if (entity != entt::null && _registry.valid(entity)) {
        auto& pos = _registry.get<Components::Position>(entity);
        pos.x = x;  // 450 (a bougé)
        pos.y = y;  // 310 (a bougé)
    }
}
```

**Résultat :**
```
┌──────────┬──────────────┬───────────┬──────────┬──────────┬───────────┐
│ Entity   │ Position     │ NetworkId │  Sprite  │Animation │PlayerShip │
├──────────┼──────────────┼───────────┼──────────┼──────────┼───────────┤
│ Entity#2 │ x=450, y=310 │ id=2      │    ✓     │    ✓     │     ✓     │
└──────────┴──────────────┴───────────┴──────────┴──────────┴───────────┘
                  ↑
            Position modifiée !
```

---

### 4. **Animation (chaque frame)**

```cpp
// Dans Systems::AnimationSystem::update()
auto view = registry.view<Components::Sprite, Components::Animation>();

for (auto entity : view) {
    auto& sprite = view.get<Components::Sprite>(entity);
    auto& anim = view.get<Components::Animation>(entity);
    
    if (anim.clock.getElapsedTime().asSeconds() >= 0.1f) {
        sprite.current_frame = (sprite.current_frame + 1) % 5;  // 0→1→2→3→4→0
        
        // Change la texture rect
        sprite.sprite.setTextureRect(sf::IntRect(
            sprite.current_frame * 33,  // Décalage X
            sprite.color_offset_y,      // Couleur
            33, 18                      // Taille
        ));
        
        anim.clock.restart();
    }
}
```

**Ce qui se passe :**
```
Frame 0: current_frame=0 → Affiche pixels [0-33]
Frame 1: current_frame=1 → Affiche pixels [33-66]
Frame 2: current_frame=2 → Affiche pixels [66-99]
Frame 3: current_frame=3 → Affiche pixels [99-132]
Frame 4: current_frame=4 → Affiche pixels [132-165]
Frame 5: current_frame=0 → Boucle !
```

---

### 5. **Rendu (chaque frame)**

```cpp
// Dans Systems::RenderSystem::update()
auto view = registry.view<Components::Position, Components::Sprite>();

for (auto entity : view) {
    auto& pos = view.get<Components::Position>(entity);
    auto& sprite_comp = view.get<Components::Sprite>(entity);
    
    sprite_comp.sprite.setPosition(pos.x, pos.y);  // Place le sprite
    window.draw(sprite_comp.sprite);               // Dessine !
}
```

**Ce qui est affiché :**
- Vaisseau joueur 2 à la position (450, 310)
- Avec la frame d'animation actuelle
- Avec la couleur violette (color_offset_y = 18)

---

## Schéma global du flux

```
┌─────────────┐
│   Serveur   │ Envoie: "Joueur 2 à (400, 300)"
└──────┬──────┘
       │
       ▼
┌──────────────────────────┐
│ setupNetworkCallbacks()  │
│ - Reçoit les données     │
│ - Cherche Entity du      │
│   joueur 2 dans registry │
└──────┬───────────────────┘
       │
       ▼
  ┌────────────┐
  │ Existe ?   │
  └─┬────────┬─┘
    │ NON    │ OUI
    ▼        ▼
┌─────────────────┐   ┌──────────────────────┐
│ createPlayerShip│   │ updatePlayerPosition │
│ - registry.     │   │ - registry.get<Pos>()│
│   create()      │   │ - Modifie x, y       │
│ - emplace<Pos>  │   └──────────────────────┘
│ - emplace<Spr>  │
│ - emplace<Ani>  │
│ - emplace<Net>  │
└─────────────────┘
       │
       ▼
┌──────────────────┐
│    Registry      │
│ ┌──────┬───┬───┐ │
│ │Entity│Pos│Spr│ │
│ ├──────┼───┼───┤ │
│ │  #2  │ ✓ │ ✓ │ │
│ └──────┴───┴───┘ │
└──────────────────┘
       │
       ▼
┌─────────────────────┐
│ GameController      │
│ ::update()          │
│ - AnimationSystem   │ ← Lit/modifie Sprite, Animation
│ - (autres systèmes) │
└─────────────────────┘
       │
       ▼
┌─────────────────────┐
│ GameController      │
│ ::render()          │
│ - RenderSystem      │ ← Lit Position, Sprite
│ - Dessine tout      │
└─────────────────────┘
       │
       ▼
    Écran !
```

---

## Questions/Réponses

### Q: Pourquoi utiliser un registry au lieu de `std::vector<Ship>` ?

**Ancien système (orienté objet) :**
```cpp
std::vector<Ship> ships;
ships.push_back(Ship(client_id, x, y));

// Pour animer :
for (auto& ship : ships) {
    ship.update();  // Parcourt TOUS les ships, même ceux sans animation
}
```

**ECS (data-oriented) :**
```cpp
registry.emplace<Components::Animation>(entity);

// Pour animer :
auto view = registry.view<Components::Animation>();  // SEULEMENT ceux avec Animation !
for (auto entity : view) {
    // Uniquement les entités animées
}
```

**Avantages :**
- ✅ Plus rapide (cache CPU)
- ✅ Plus flexible (on ajoute/retire des composants dynamiquement)
- ✅ Moins de mémoire (pas de vtables, pas de pointeurs virtuels)

---

### Q: `entt::entity entity` c'est quoi exactement ?

C'est juste un **ID numérique** (un `uint32_t` en interne).

```cpp
entt::entity entity0 = registry.create();  // entity0 = 0
entt::entity entity1 = registry.create();  // entity1 = 1
entt::entity entity2 = registry.create();  // entity2 = 2
```

**Ça ne contient PAS les données**, juste le numéro pour retrouver les données dans le registry.

---

### Q: C'est quoi la différence entre `entity` et `registry` ?

| **Entity**                  | **Registry**                        |
|-----------------------------|-------------------------------------|
| Un numéro (ID)              | La base de données complète         |
| Représente UN objet du jeu  | Contient TOUS les objets du jeu     |
| Comme une clé primaire SQL  | Comme une base de données SQL       |
| `entt::entity entity = 42`  | `entt::registry registry;`          |

**Analogie :**
- **Entity** = Numéro de client bancaire (ex: 123456)
- **Registry** = La banque entière (avec tous les comptes)

---

### Q: Pourquoi on passe `registry` partout en paramètre ?

Parce que **tout le monde doit accéder à la base de données** !

```cpp
void createPlayerShip(entt::registry& registry, ...) {
    // Besoin du registry pour créer une entité
    auto entity = registry.create();
}

void AnimationSystem::update(entt::registry& registry) {
    // Besoin du registry pour trouver les entités à animer
    auto view = registry.view<Components::Animation>();
}
```

Le registry est **centralisé** dans `ECSManager::_registry`, et tout le monde y accède via `getRegistry()`.

---

## Résumé final

1. **Registry** = Base de données centrale qui stocke tout
2. **Entity** = Numéro d'identification unique (comme un ID SQL)
3. **Composants** = Colonnes de données (Position, Sprite, etc.)
4. **Views** = Requêtes pour filtrer les entités (comme SELECT en SQL)
5. **Systèmes** = Fonctions qui lisent/modifient les composants via les views

**Flux typique :**
```
Serveur → setupNetworkCallbacks() → createPlayerShip() → Registry
                                                             ↓
Registry → AnimationSystem (lit/modifie) → Registry
                                              ↓
Registry → RenderSystem (lit) → Affichage écran
```

Tout tourne autour du **registry** !
