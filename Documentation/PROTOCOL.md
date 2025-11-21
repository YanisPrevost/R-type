# R-Type Network Protocol

## Vue d'ensemble

Le protocole réseau R-Type utilise **UDP** pour la communication client-serveur. Les messages sont encodés en texte ASCII et terminés par `\r\n` (CRLF).

## Architecture

```
Client (UDP) <-----> Server (UDP Port 4242)
```

- **Transport** : UDP (User Datagram Protocol)
- **Port par défaut** : 4242
- **Format des messages** : Texte ASCII avec délimiteur `\r\n`
- **Encoding** : UTF-8

## Flux de connexion

```
1. Client se connecte au serveur
2. Serveur envoie HELLO
3. Serveur attribue un ID et envoie ID:<id>
4. Serveur envoie PLAYER_COUNT:<n>
5. Serveur broadcast SHIPS régulièrement
6. Client peut envoyer SET_NAME:<pseudo>
7. Serveur broadcast PLAYER_NAMES après changement de nom
8. Client envoie DISCONNECT lors de la déconnexion
```

## Messages Client → Serveur

### DISCONNECT
**Description** : Informe le serveur que le client se déconnecte  
**Format** : `DISCONNECT\r\n`  
**Réponse** : Aucune (le serveur supprime le client et broadcast la nouvelle liste)

### SET_NAME
**Description** : Définit le pseudo du joueur  
**Format** : `SET_NAME:<pseudo>\r\n`  
**Paramètres** :
- `<pseudo>` : Nom du joueur (max 16 caractères, optionnel)

**Exemples** :
```
SET_NAME:Alice\r\n
SET_NAME:Player123\r\n
SET_NAME:\r\n  (vide, utilise "Player<ID>" par défaut)
```

**Comportement** :
- Si pseudo vide, le serveur utilise `Player<ID>`
- Le serveur broadcast `PLAYER_NAMES` à tous les clients après mise à jour

## Messages Serveur → Client

### HELLO
**Description** : Message de bienvenue envoyé à la connexion  
**Format** : `HELLO\r\n`  
**Moment** : Première réception de données d'un nouveau client

### ID
**Description** : Attribution d'un identifiant unique au client  
**Format** : `ID:<id>\r\n`  
**Paramètres** :
- `<id>` : Entier positif unique (1, 2, 3...)

**Exemple** : `ID:1\r\n`

### PLAYER_COUNT
**Description** : Nombre total de joueurs connectés  
**Format** : `PLAYER_COUNT:<n>\r\n`  
**Paramètres** :
- `<n>` : Nombre de joueurs (entier >= 1)

**Exemple** : `PLAYER_COUNT:3\r\n`

### SHIPS
**Description** : Positions de tous les vaisseaux (broadcast régulier)  
**Format** : `SHIPS:<id>,<x>,<y>;<id>,<x>,<y>;...\r\n`  
**Paramètres** :
- `<id>` : ID du client
- `<x>` : Position X (float)
- `<y>` : Position Y (float)
- Délimiteur `;` entre les vaisseaux

**Exemples** :
```
SHIPS:1,100.5,200.0;2,150.0,180.5\r\n
SHIPS:1,105.0,205.0\r\n  (un seul joueur)
```

**Fréquence** : Environ 60 fois par seconde (chaque tick serveur)

### PLAYER_NAMES
**Description** : Liste des pseudos des joueurs (broadcast après changement)  
**Format** : `PLAYER_NAMES:<id>,<name>;<id>,<name>;...\r\n`  
**Paramètres** :
- `<id>` : ID du client
- `<name>` : Pseudo du joueur (ou `Player<ID>` par défaut)
- Délimiteur `;` entre les entrées

**Exemples** :
```
PLAYER_NAMES:1,Alice;2,Bob;3,Player3\r\n
PLAYER_NAMES:1,ProGamer123\r\n  (un seul joueur)
```

**Moment** : Envoyé après `SET_NAME` ou connexion d'un nouveau joueur

## États de connexion

### 1. Non connecté
- Le client n'a pas encore envoyé de données
- Aucun ID attribué

### 2. Connecté
- Le client a reçu `HELLO` et `ID:<id>`
- Le serveur connaît l'adresse UDP du client
- Le client peut recevoir `SHIPS` et envoyer `SET_NAME`

### 3. Lobby
- Le client a reçu `PLAYER_COUNT` et `PLAYER_NAMES`
- Le client affiche les autres joueurs avec leurs pseudos
- Le client visualise les vaisseaux en temps réel via `SHIPS`

### 4. Déconnexion
- Le client envoie `DISCONNECT\r\n`
- Le serveur supprime le client de sa liste
- Le serveur broadcast les nouvelles listes `SHIPS` et `PLAYER_NAMES`

## Gestion des erreurs

### Messages malformés
- Le serveur ignore les messages non reconnus
- Aucune réponse d'erreur n'est envoyée (UDP, pas de garantie)

### Déconnexion silencieuse
- Si le client ne répond plus (timeout réseau), le serveur peut le garder en liste
- Le client doit explicitement envoyer `DISCONNECT`

### Perte de paquets
- UDP ne garantit pas la livraison
- Les messages `SHIPS` sont broadcast régulièrement, donc la perte est compensée
- Les messages critiques (`SET_NAME`, `DISCONNECT`) devraient être confirmés (non implémenté actuellement)

## Limites du protocole

- **Pas de chiffrement** : Les données sont en clair
- **Pas d'authentification** : N'importe qui peut se connecter
- **Pas de checksum** : Pas de vérification d'intégrité (UDP a un checksum minimal)
- **Pas de versioning** : Aucune négociation de version de protocole
- **Mono-thread serveur** : Un seul thread gère tous les clients (peut être un bottleneck)

## Extensions futures possibles

1. **Messages de gameplay** :
   - `MOVE:<direction>` (déplacement du joueur)
   - `SHOOT` (tir de projectile)
   - `DAMAGE:<id>,<hp>` (dégâts reçus)

2. **Messages de matchmaking** :
   - `START_GAME` (lancement de la partie)
   - `GAME_STATE:<state>` (état du jeu : lobby, playing, game_over)

3. **Optimisations** :
   - Compression des positions (binary au lieu de texte)
   - Delta encoding (envoyer uniquement les changements)
   - Prédiction côté client pour compenser la latence

4. **Sécurité** :
   - Authentification par token
   - Rate limiting (limiter les messages par seconde)
   - Validation des données (x, y dans les limites de l'écran)
