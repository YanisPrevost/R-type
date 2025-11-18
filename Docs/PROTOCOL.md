# Protocole de Communication R-Type

## Vue d'ensemble

Le protocole R-Type utilise un format binaire pour optimiser la taille des messages et améliorer les performances réseau. Tous les messages sont transmis via UDP.

## Structure des Messages

Chaque message suit cette structure :

```
+--------+--------+-------------+
| Type   | Length |   Payload   |
| 1 byte | 2 bytes| N bytes     |
+--------+--------+-------------+
```

- **Type** (1 byte) : Identifiant du type de message
- **Length** (2 bytes) : Longueur du payload en octets (Little Endian)
- **Payload** : Données du message (variable selon le type)

## Types de Messages

### 0x01 - CONNECT
**Direction** : Client → Serveur
**Payload** : Aucun
**Description** : Demande de connexion au serveur

**Structure** :
```
Type: 0x01
Length: 0x0000
```

---

### 0x02 - HELLO
**Direction** : Serveur → Client
**Payload** : Aucun
**Description** : Confirmation de connexion

**Structure** :
```
Type: 0x02
Length: 0x0000
```

---

### 0x03 - ASSIGN_ID
**Direction** : Serveur → Client
**Payload** : 4 bytes (ID client)
**Description** : Attribution d'un ID unique au client

**Structure** :
```
Type: 0x03
Length: 0x0004
Payload: [ID client - 4 bytes, Little Endian]
```

**Exemple** :
- ID = 42
- Message : `03 04 00 2A 00 00 00`

---

### 0x04 - DISCONNECT
**Direction** : Client → Serveur
**Payload** : Aucun
**Description** : Demande de déconnexion

**Structure** :
```
Type: 0x04
Length: 0x0000
```

---

### 0x05 - BYE
**Direction** : Serveur → Client
**Payload** : Aucun
**Description** : Confirmation de déconnexion

**Structure** :
```
Type: 0x05
Length: 0x0000
```

---

### 0xFF - ERROR
**Direction** : Serveur → Client
**Payload** : Variable (message d'erreur)
**Description** : Notification d'erreur

**Structure** :
```
Type: 0xFF
Length: N
Payload: Message d'erreur (N bytes, UTF-8)
```

## Exemples de Communication

### Connexion Réussie
```
Client → Serveur:  01 00 00               (CONNECT)
Serveur → Client:  02 00 00               (HELLO)
Serveur → Client:  03 04 00 01 00 00 00   (ASSIGN_ID, ID=1)
```

### Déconnexion
```
Client → Serveur:  04 00 00               (DISCONNECT)
Serveur → Client:  05 00 00               (BYE)
```

## Notes d'Implémentation

- Toutes les valeurs multi-octets sont en **Little Endian**
- Les floats utilisent le format **IEEE 754**
- Taille maximale d'un message : **1024 bytes**
- Le serveur peut envoyer plusieurs messages groupés
- Pas d'accusé de réception (UDP)
