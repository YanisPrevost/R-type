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
| 0x08 | 8 | INPUT | Entrée utilisateur (Z, Q, S, D) |
| 0x09 | 9 | PING | Mesure de latence (Aller) |
| 0x0A | 10 | PONG | Mesure de latence (Retour) |
| 0x0B | 11 | CHAT_MESSAGE | Message de chat |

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

### PING (0x09) / PONG (0x0A)
**Description** : Mesure de la latence (RTT)
**Format binaire** :
```
[0x09/0x0A] [timestamp: uint64]
```
**Structure** :
- `0x09` (PING) ou `0x0A` (PONG) : Type de message (1 octet)
- `timestamp` : Horodatage en millisecondes/microsecondes (8 octets, big-endian)

---

### CHAT_MESSAGE (0x0B)
**Description** : Envoi/Réception de message de chat
**Format binaire** :
```
[0x0B] [msg_len: uint16] [message: string]
```
**Structure** :
- `0x0B` : Type de message (1 octet)
- `msg_len` : Longueur du message (2 octets, big-endian)
- `message` : Contenu du message (msg_len octets)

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

1. **Messages de gameplay** :
   - `MOVE` (0x08) : Déplacement du joueur
   - `SHOOT` (0x09) : Tir de projectile
   - `DAMAGE` (0x0A) : Dégâts reçus

2. **Compression** :
   - Delta encoding pour les positions (envoyer seulement les changements)
   - Compression zlib/lz4 pour messages volumineux

3. **Sécurité** :
   - Checksum CRC32 pour vérifier l'intégrité
   - Chiffrement AES pour les données sensibles
   - Authentification par token

4. **Optimisations** :
   - Message batching (grouper plusieurs petits messages)
   - Prédiction côté client pour compenser la latence
