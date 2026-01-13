# R-Type Binary Network Protocol

## Vue d'ensemble

Le protocole réseau R-Type utilise **UDP** avec **sérialisation binaire** pour la communication client-serveur. Ce format binaire réduit la taille des messages de ~50-70% par rapport au format texte précédent.

## Architecture

```
Client (UDP) <-----> Server (UDP Port 4242)
```

- **Transport** : UDP (User Datagram Protocol)
- **Port par défaut** : 4242
- **Format des messages** : Binaire (big-endian)
- **Encoding** : Octets bruts (pas de texte)

## Format des messages

Tous les messages binaires commencent par **1 octet** indiquant le type de message :

```
[1 byte: MessageType] [payload...]
```

### Types de messages (MessageType)

| Type | Valeur | Nom | Description |
|------|--------|-----|-------------|
| 0x01 | 1 | HELLO | Bienvenue du serveur |
| 0x02 | 2 | ID | Attribution d'ID client |
| 0x03 | 3 | PLAYER_COUNT | Nombre de joueurs |
| 0x04 | 4 | SHIPS | Positions des vaisseaux |
| 0x05 | 5 | PLAYER_NAMES | Pseudos des joueurs |
| 0x06 | 6 | DISCONNECT | Déconnexion |
| 0x07 | 7 | SET_NAME | Définir le pseudo |
| 0x08 | 8 | INPUT | Entrée utilisateur (Z, Q, S, D, SPACE, A, E, R, F) |
| 0x09 | 9 | PING | Mesure de latence (Aller) |
| 0x0A | 10 | PONG | Mesure de latence (Retour) |
| 0x0B | 11 | CHAT_MESSAGE | Message de chat |
| 0x0C | 12 | READY | Marquer comme prêt/pas prêt |
| 0x0D | 13 | READY_PLAYERS | États ready de tous les joueurs |
| 0x0E | 14 | GAME_START | Démarrage de partie avec niveau |
| 0x0F | 15 | CONNECTION_REFUSED | Connexion refusée (serveur plein) |
| 0x10 | 16 | MISSILE_SPAWN | Apparition d'un missile |
| 0x11 | 17 | MISSILE_DISPAWN | Disparition d'un missile |
| 0x12 | 18 | ENEMY_SPAWN | Apparition d'un ennemi |
| 0x13 | 19 | ENEMY_UPDATE | Mise à jour positions ennemis |
| 0x14 | 20 | ENEMY_DESTROY | Destruction d'un ennemi |
| 0x15 | 21 | ENEMY_HIT | Ennemi touché par missile |
| 0x16 | 22 | PLAYER_COLLISION | Collision joueur-ennemi |
| 0x17 | 23 | PLAYER_DEATH | Mort d'un joueur |
| 0x18 | 24 | PLAYER_HATS | Chapeaux des joueurs |
| 0x19 | 25 | GAME_INFO | Informations de jeu (niveau/vague) |
| 0x1A | 26 | POWERUP_SPAWN | Apparition d'un power-up |
| 0x1B | 27 | POWERUP_COLLECT | Collecte d'un power-up |
| 0x1C | 28 | PLAYER_SHIELD | État du bouclier joueur |
| 0x1D | 29 | NUKE_ACTIVATION | Activation du power-up Nuke |
| 0x1E | 30 | BOSS_ANIMATION | Animation d'apparition du boss |
| 0x50 | 80 | REQ_LOBBY_LIST | Requête liste des lobbies |
| 0x51 | 81 | RES_LOBBY_LIST | Réponse liste des lobbies |
| 0x52 | 82 | REQ_CREATE_LOBBY | Requête création lobby |
| 0x53 | 83 | RES_LOBBY_CREATED | Réponse lobby créé |
| 0x54 | 84 | REQ_JOIN_LOBBY | Requête rejoindre lobby |
| 0xFF | 255 | ERROR_HANDLER | Gestion d'erreur globale |

## Messages Client → Serveur

### HELLO (0x01)
**Description** : Le client se connecte au serveur
**Format binaire** :
```
[0x01]
```
**Taille** : 1 octet

---

### DISCONNECT (0x06)
**Description** : Informe le serveur que le client se déconnecte  
**Format binaire** :
```
[0x06]
```
**Taille** : 1 octet

---

### SET_NAME (0x07)
**Description** : Définit le pseudo du joueur  
**Format binaire** :
```
[0x07] [name_len: uint8] [name: string]
```

**Structure** :
- `0x07` : Type de message (1 octet)
- `name_len` : Longueur du nom (1 octet, max 255)
- `name` : Nom du joueur (name_len octets)

**Exemples** :
```
SET_NAME "Alice" (6 octets) :
[07] [05] [41 6C 69 63 65]
 │    │    └─ "Alice" en ASCII
 │    └─ Longueur = 5
 └─ Type SET_NAME

SET_NAME vide (2 octets) :
[07] [00]
 │    └─ Longueur = 0 (utilise "Player<ID>" par défaut)
 └─ Type SET_NAME
```

**Comportement** :
- Si `name_len` = 0, le serveur utilise `Player<ID>` par défaut
- Le serveur broadcast `PLAYER_NAMES` après mise à jour

---

### INPUT (0x08)
**Description** : Entrée utilisateur pour contrôler le vaisseau et tirer
**Format binaire** :
```
[0x08] [key: uint8]
```

**Structure** :
- `0x08` : Type de message (1 octet)
- `key` : Touche pressée (1 octet)
  - `0x01` : Z (Haut)
  - `0x02` : Q (Gauche)
  - `0x03` : S (Bas)
  - `0x04` : D (Droite)
  - `0x05` : SPACE (Tir type 1 - Basic)
  - `0x06` : A (Tir type 2 - Rocket)
  - `0x07` : E (Tir type 3 - Heavy)
  - `0x08` : R (Tir type 5 - Laser traversant)
  - `0x09` : F (Tir type 7 - Missile chargé)

**Taille** : 2 octets

**Exemple** :
```
INPUT Z (monter) :
[08] [01]
 │    └─ Z
 └─ Type INPUT

INPUT SPACE (tirer) :
[08] [05]
 │    └─ SPACE
 └─ Type INPUT
```

---

### READY (0x0C)
**Description** : Marquer le joueur comme prêt ou pas prêt
**Format binaire** :
```
[0x0C] [ready: uint8]
```

**Structure** :
- `0x0C` : Type de message (1 octet)
- `ready` : État ready (1 octet, 0 = not ready, 1 = ready)

**Taille** : 2 octets

---

### CHAT_MESSAGE (0x0B)
**Description** : Envoi d'un message de chat
**Format binaire** :
```
[0x0B] [msg_len: uint16] [message: string]
```

**Structure** :
- `0x0B` : Type de message (1 octet)
- `msg_len` : Longueur du message (2 octets, big-endian)
- `message` : Contenu du message (msg_len octets)

**Taille** : 3 + msg_len octets

## Messages Serveur → Client

### HELLO (0x01)
**Description** : Message de bienvenue envoyé à la connexion  
**Format binaire** :
```
[0x01]
```
**Taille** : 1 octet  
**Moment** : Première réception de HELLO d'un nouveau client

---

### ID (0x02)
**Description** : Attribution d'un identifiant unique au client  
**Format binaire** :
```
[0x02] [client_id: int32]
```

**Structure** :
- `0x02` : Type de message (1 octet)
- `client_id` : Identifiant du client (4 octets, big-endian)

**Taille** : 5 octets

**Exemple** :
```
ID = 1 :
[02] [00 00 00 01]
 │    └─ client_id = 1 (big-endian)
 └─ Type ID

ID = 256 :
[02] [00 00 01 00]
```

---

### PLAYER_COUNT (0x03)
**Description** : Nombre total de joueurs connectés  
**Format binaire** :
```
[0x03] [count: int32]
```

**Structure** :
- `0x03` : Type de message (1 octet)
- `count` : Nombre de joueurs (4 octets, big-endian)

**Taille** : 5 octets

**Exemple** :
```
3 joueurs :
[03] [00 00 00 03]
 │    └─ count = 3
 └─ Type PLAYER_COUNT
```

---

### SHIPS (0x04)
**Description** : Positions de tous les vaisseaux (broadcast régulier)  
**Format binaire** :
```
[0x04] [sequence_id: uint32] [ship_count: int32] ([client_id: int32] [x: float] [y: float])*
```

**Structure** :
- `0x04` : Type de message (1 octet)
- `sequence_id` : ID de séquence pour l'ordre des paquets (4 octets, big-endian)
- `ship_count` : Nombre de vaisseaux (4 octets, big-endian)
- Pour chaque vaisseau (12 octets) :
  - `client_id` : ID du client (4 octets, big-endian)
  - `x` : Position X (4 octets, IEEE 754 float, big-endian)
  - `y` : Position Y (4 octets, IEEE 754 float, big-endian)

**Taille** : 9 + (ship_count × 12) octets

**Exemple** :
```
2 vaisseaux : ID=1 à (100.5, 200.0), ID=2 à (150.0, 180.5)
[04] [00 00 00 02] [00 00 00 01] [42 C9 00 00] [43 48 00 00] [00 00 00 02] [43 16 00 00] [43 34 80 00]
 │    │              │              │              │              │              │              └─ y=180.5
 │    │              │              │              │              │              └─ x=150.0
 │    │              │              │              │              └─ client_id=2
 │    │              │              │              └─ y=200.0
 │    │              │              └─ x=100.5
 │    │              └─ client_id=1
 │    └─ ship_count=2
 └─ Type SHIPS
```

**Fréquence** : Environ 30 Hz (toutes les 33ms)

---

### PLAYER_NAMES (0x05)
**Description** : Liste des pseudos des joueurs (broadcast après changement)  
**Format binaire** :
```
[0x05] [player_count: int32] ([client_id: int32] [name_len: uint8] [name: string])*
```

**Structure** :
- `0x05` : Type de message (1 octet)
- `player_count` : Nombre de joueurs (4 octets, big-endian)
- Pour chaque joueur (variable) :
  - `client_id` : ID du client (4 octets, big-endian)
  - `name_len` : Longueur du nom (1 octet)
  - `name` : Nom du joueur (name_len octets)

**Taille** : 5 + Σ(5 + name_len) octets

**Exemple** :
```
2 joueurs : ID=1 "Alice", ID=2 "Bob"
[05] [00 00 00 02] [00 00 00 01] [05] [41 6C 69 63 65] [00 00 00 02] [03] [42 6F 62]
 │    │              │              │    └─ "Alice"       │              │    └─ "Bob"
 │    │              │              └─ len=5            │              └─ len=3
 │    │              └─ client_id=1                      └─ client_id=2
 │    └─ player_count=2
 └─ Type PLAYER_NAMES
```

**Moment** : Envoyé après `SET_NAME` ou connexion d'un nouveau joueur

---

### READY_PLAYERS (0x0D)
**Description** : États ready de tous les joueurs
**Format binaire** :
```
[0x0D] [player_count: int32] ([client_id: int32] [ready: uint8])*
```

**Structure** :
- `0x0D` : Type de message (1 octet)
- `player_count` : Nombre de joueurs (4 octets, big-endian)
- Pour chaque joueur (5 octets) :
  - `client_id` : ID du client (4 octets, big-endian)
  - `ready` : État ready (1 octet, 0 = not ready, 1 = ready)

**Taille** : 5 + (player_count × 5) octets

**Exemple** :
```
2 joueurs : ID=1 ready, ID=2 not ready
[0D] [00 00 00 02] [00 00 00 01] [01] [00 00 00 02] [00]
 │    │              │              │    │              └─ not ready
 │    │              │              │    └─ client_id=2
 │    │              │              └─ ready
 │    │              └─ client_id=1
 │    └─ player_count=2
 └─ Type READY_PLAYERS
```

**Moment** : Broadcast après qu'un joueur change son état ready

---

### GAME_START (0x0E)
**Description** : Démarrage de la partie avec le niveau spécifié
**Format binaire** :
```
[0x0E] [level: int32]
```

**Structure** :
- `0x0E` : Type de message (1 octet)
- `level` : Numéro du niveau (4 octets, big-endian)

**Taille** : 5 octets

**Exemple** :
```
Démarrage niveau 1 :
[0E] [00 00 00 01]
 │    └─ level = 1
 └─ Type GAME_START
```

**Moment** : Envoyé quand tous les joueurs sont ready

---

### CONNECTION_REFUSED (0x0F)
**Description** : Connexion refusée (serveur plein)
**Format binaire** :
```
[0x0F]
```

**Taille** : 1 octet

**Moment** : Envoyé si le serveur a atteint le nombre maximum de joueurs (7)

---

### MISSILE_SPAWN (0x10)
**Description** : Apparition d'un missile dans le jeu
**Format binaire** :
```
[0x10] [id: int32] [x: float] [y: float] [type: uint8] [vx: float]
```

**Structure** :
- `0x10` : Type de message (1 octet)
- `id` : ID unique du missile (4 octets, big-endian)
- `x` : Position X (4 octets, IEEE 754 float, big-endian)
- `y` : Position Y (4 octets, IEEE 754 float, big-endian)
- `type` : Type de missile (1 octet, 1-3)
- `vx` : Vélocité horizontale (4 octets, IEEE 754 float, big-endian)

**Taille** : 21 octets

**Exemple** :
```
Missile ID=42, pos=(100.0, 200.0), type=1, vx=300.0 :
[10] [00 00 00 2A] [42 C8 00 00] [43 48 00 00] [01] [43 96 00 00]
 │    │              │              │              │    └─ vx=300.0
 │    │              │              │              └─ type=1
 │    │              │              └─ y=200.0
 │    │              └─ x=100.0
 │    └─ id=42
 └─ Type MISSILE_SPAWN
```

---

### MISSILE_DISPAWN (0x11)
**Description** : Disparition d'un missile (collision, hors écran, etc.)
**Format binaire** :
```
[0x11] [id: int32]
```

**Structure** :
- `0x11` : Type de message (1 octet)
- `id` : ID du missile à supprimer (4 octets, big-endian)

**Taille** : 5 octets

**Exemple** :
```
Suppression missile ID=42 :
[11] [00 00 00 2A]
 │    └─ id=42
 └─ Type MISSILE_DISPAWN
```

---

### ENEMY_SPAWN (0x12)
**Description** : Apparition d'un ennemi dans le jeu
**Format binaire** :
```
[0x12] [id: int32] [x: float] [y: float] [type: uint8]
```

**Structure** :
- `0x12` : Type de message (1 octet)
- `id` : ID unique de l'ennemi (4 octets, big-endian)
- `x` : Position X (4 octets, IEEE 754 float, big-endian)
- `y` : Position Y (4 octets, IEEE 754 float, big-endian)
- `type` : Type d'ennemi (1 octet, 1=BASIC, 2=FAST, 3=TANK)

**Taille** : 18 octets

---

### ENEMY_UPDATE (0x13)
**Description** : Mise à jour des positions de tous les ennemis
**Format binaire** :
```
[0x13] [count: int32] ([id: int32] [x: float] [y: float])*
```

**Structure** :
- `0x13` : Type de message (1 octet)
- `count` : Nombre d'ennemis (4 octets, big-endian)
- Pour chaque ennemi (12 octets) :
  - `id` : ID de l'ennemi (4 octets, big-endian)
  - `x` : Position X (4 octets, IEEE 754 float, big-endian)
  - `y` : Position Y (4 octets, IEEE 754 float, big-endian)

**Taille** : 5 + (count × 12) octets

---

### ENEMY_DESTROY (0x14)
**Description** : Destruction d'un ennemi
**Format binaire** :
```
[0x14] [id: int32]
```

**Structure** :
- `0x14` : Type de message (1 octet)
- `id` : ID de l'ennemi détruit (4 octets, big-endian)

**Taille** : 5 octets

---

### ENEMY_HIT (0x15)
**Description** : Un ennemi a été touché par un missile
**Format binaire** :
```
[0x15] [enemy_id: int32] [missile_id: int32] [missile_type: uint8] [remaining_hp: int32] [x: float] [y: float]
```

**Structure** :
- `0x15` : Type de message (1 octet)
- `enemy_id` : ID de l'ennemi touché (4 octets, big-endian)
- `missile_id` : ID du missile (4 octets, big-endian)
- `missile_type` : Type du missile (1 octet, 1-3)
- `remaining_hp` : Points de vie restants (4 octets, big-endian)
- `x` : Position X de l'impact (4 octets, IEEE 754 float, big-endian)
- `y` : Position Y de l'impact (4 octets, IEEE 754 float, big-endian)

**Taille** : 26 octets

---

### PLAYER_COLLISION (0x16)
**Description** : Collision entre un joueur et un ennemi
**Format binaire** :
```
[0x16] [player_id: int32] [enemy_id: int32] [damage: int32] [remaining_hp: int32] [x: float] [y: float]
```

**Structure** :
- `0x16` : Type de message (1 octet)
- `player_id` : ID du joueur (4 octets, big-endian)
- `enemy_id` : ID de l'ennemi (4 octets, big-endian)
- `damage` : Dégâts infligés (4 octets, big-endian)
- `remaining_hp` : Points de vie restants du joueur (4 octets, big-endian)
- `x` : Position X de la collision (4 octets, IEEE 754 float, big-endian)
- `y` : Position Y de la collision (4 octets, IEEE 754 float, big-endian)

**Taille** : 29 octets

---

### PLAYER_DEATH (0x17)
**Description** : Un joueur est mort
**Format binaire** :
```
[0x17] [player_id: int32] [missile_type: uint8] [x: float] [y: float]
```

**Structure** :
- `0x17` : Type de message (1 octet)
- `player_id` : ID du joueur mort (4 octets, big-endian)
- `missile_type` : Type du missile qui l'a tué (1 octet, 0=ennemi, 1-3=type missile)
- `x` : Position X de la mort (4 octets, IEEE 754 float, big-endian)
- `y` : Position Y de la mort (4 octets, IEEE 754 float, big-endian)

**Taille** : 18 octets

---

### PLAYER_HATS (0x18)
**Description** : Chapeaux équipés par les joueurs
**Format binaire** :
```
[0x18] [count: int32] ([player_id: int32] [hat_id: uint8])*
```

**Structure** :
- `0x18` : Type de message (1 octet)
- `count` : Nombre de joueurs (4 octets, big-endian)
- Pour chaque joueur (5 octets) :
  - `player_id` : ID du joueur (4 octets, big-endian)
  - `hat_id` : ID du chapeau (1 octet, 0=aucun, 1-11=chapeau)

**Taille** : 5 + (count × 5) octets

---

### GAME_INFO (0x19)
**Description** : Informations sur l'état du jeu (niveau, vague, ennemis)
**Format binaire** :
```
[0x19] [level: uint8] [current_wave: uint8] [total_waves: uint8] [enemies: int32]
```

**Structure** :
- `0x19` : Type de message (1 octet)
- `level` : Numéro du niveau actuel (1 octet)
- `current_wave` : Numéro de la vague actuelle (1 octet)
- `total_waves` : Nombre total de vagues du niveau (1 octet)
- `enemies` : Nombre d'ennemis restants (4 octets, big-endian)

**Taille** : 8 octets

**Exemple** :
```
Niveau 1, Vague 2/3, 5 ennemis restants :
[19] [01] [02] [03] [00 00 00 05]
 │    │    │    │    └─ enemies=5
 │    │    │    └─ total_waves=3
 │    │    └─ current_wave=2
 │    └─ level=1
 └─ Type GAME_INFO
```

---

### PING (0x09) / PONG (0x0A)
**Description** : Mesure de la latence (RTT)
**Format binaire** :
```
[0x09/0x0A] [timestamp: uint64]
```
**Structure** :
- `0x09` (PING) ou `0x0A` (PONG) : Type de message (1 octet)
- `timestamp` : Horodatage en millisecondes/microsecondes (8 octets, big-endian)

**Taille** : 9 octets

---

### CHAT_MESSAGE (0x0B)
**Description** : Réception de message de chat
**Format binaire** :
```
[0x0B] [msg_len: uint16] [message: string]
```
**Structure** :
- `0x0B` : Type de message (1 octet)
- `msg_len` : Longueur du message (2 octets, big-endian)
- `message` : Contenu du message (msg_len octets)

**Taille** : 3 + msg_len octets

## Comparaison Texte vs Binaire

### Exemple : Message SHIPS avec 2 vaisseaux

**Protocole texte (ancien)** :
```
SHIPS:1,100.5,200.0;2,150.0,180.5\r\n
```
**Taille** : 35 octets

**Protocole binaire (nouveau)** :
```
[04] [00 00 00 02] [00 00 00 01] [42 C9 00 00] [43 48 00 00] [00 00 00 02] [43 16 00 00] [43 34 80 00]
```
**Taille** : 29 octets

**Réduction** : 17% (~6 octets économisés)

### Exemple : Message PLAYER_NAMES avec 3 joueurs

**Protocole texte** :
```
PLAYER_NAMES:1,Alice;2,Bob;3,Charlie\r\n
```
**Taille** : 40 octets

**Protocole binaire** :
```
[05] [00 00 00 03] [00 00 00 01] [05] [Alice] [00 00 00 02] [03] [Bob] [00 00 00 03] [07] [Charlie]
```
**Taille** : 34 octets

**Réduction** : 15% (~6 octets)

## Avantages du protocole binaire

1. **Compacité** : Réduction de 15-50% de la taille des messages
2. **Performance** : Pas de parsing de texte, lecture directe des octets
3. **Type-safe** : Les types sont explicites (int32, float, uint8)
4. **Pas de délimiteurs** : Pas besoin de `\r\n`, `;`, `,`
5. **Robustesse** : Pas de problèmes avec les caractères spéciaux dans les noms

## Désavantages

1. **Lisibilité** : Difficile à déboguer sans outil (pas de texte clair)
2. **Complexité** : Nécessite une classe de sérialisation/désérialisation
3. **Endianness** : Doit gérer big-endian/little-endian (résolu via big-endian réseau)

## Implémentation

### Classe BinaryProtocol

La classe `BINARY::BinaryProtocol` fournit les méthodes de sérialisation et désérialisation :

**Sérialisation** :
- `serializeHello()` → `std::vector<uint8_t>`
- `serializeID(int32_t)` → `std::vector<uint8_t>`
- `serializePlayerCount(int32_t)` → `std::vector<uint8_t>`
- `serializeShips(vector<ShipPosition>)` → `std::vector<uint8_t>`
- `serializePlayerNames(vector<PlayerName>)` → `std::vector<uint8_t>`
- `serializeDisconnect()` → `std::vector<uint8_t>`
- `serializeSetName(string)` → `std::vector<uint8_t>`

**Désérialisation** :
- `getMessageType(data, len)` → `MessageType`
- `deserializeID(data, len)` → `int32_t`
- `deserializePlayerCount(data, len)` → `int32_t`
- `deserializeShips(data, len)` → `vector<ShipPosition>`
- `deserializePlayerNames(data, len)` → `vector<PlayerName>`
- `deserializeSetName(data, len)` → `string`

### Format des nombres

- **int32** : Big-endian, 4 octets
  ```cpp
  // Écriture
  buffer.push_back((value >> 24) & 0xFF);
  buffer.push_back((value >> 16) & 0xFF);
  buffer.push_back((value >> 8) & 0xFF);
  buffer.push_back(value & 0xFF);
  ```

- **float** : IEEE 754, big-endian, 4 octets
  ```cpp
  uint32_t raw;
  memcpy(&raw, &value, sizeof(float));
  // Puis écriture comme int32
  ```

- **string** : Préfixé par longueur (uint8), max 255 caractères
  ```cpp
  buffer.push_back(length);
  for (char c : str) buffer.push_back(c);
  ```

## Gestion des erreurs

### Messages malformés
- Si `length < 1` : Exception `Invalid message: too short`
- Si données incomplètes : Exception avec message spécifique
- Le client/serveur ignore et attend plus de données

### Perte de paquets UDP
- Les messages `SHIPS` sont broadcast régulièrement (30 Hz)
- La perte d'un paquet est compensée par le suivant
- Messages critiques (`SET_NAME`, `DISCONNECT`) devraient être confirmés (non implémenté)

## Extensions futures possibles

1. **Messages de gameplay** (implémenté) :
   - `INPUT` (0x08) : Déplacement et tir du joueur (Z, Q, S, D, SPACE, A, E)
   - `MISSILE_SPAWN` (0x10) : Apparition de missile
   - `MISSILE_DISPAWN` (0x11) : Disparition de missile
   - `ENEMY_SPAWN` (0x12) : Apparition d'ennemi
   - `ENEMY_UPDATE` (0x13) : Mise à jour positions ennemis
   - `ENEMY_DESTROY` (0x14) : Destruction d'ennemi
   - `ENEMY_HIT` (0x15) : Ennemi touché
   - `PLAYER_COLLISION` (0x16) : Collision joueur-ennemi
   - `PLAYER_DEATH` (0x17) : Mort du joueur
   - `PLAYER_HATS` (0x18) : Système de chapeaux
   - `GAME_INFO` (0x19) : Informations niveau/vague

2. **Système de lobby** (implémenté) :
   - `READY` (0x0C) : Marquer comme prêt
   - `READY_PLAYERS` (0x0D) : États ready de tous
   - `GAME_START` (0x0E) : Démarrage de partie
   - `CONNECTION_REFUSED` (0x0F) : Serveur plein

3. **Compression** :
   - Delta encoding pour les positions (envoyer seulement les changements)
   - Compression zlib/lz4 pour messages volumineux

4. **Sécurité** :
   - Checksum CRC32 pour vérifier l'intégrité
   - Chiffrement AES pour les données sensibles
   - Authentification par token

5. **Optimisations** :
   - Message batching (grouper plusieurs petits messages)
   - Prédiction côté client pour compenser la latence
   - Interpolation des positions pour animations fluides
