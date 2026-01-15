# Fonctionnalités Récentes - R-Type

## Date de mise à jour : 13 janvier 2026

Ce document répertorie les fonctionnalités les plus récemment implémentées dans le projet R-Type.

---

## 🎨 Système d'Effets Visuels

### Description
Implémentation d'un gestionnaire d'effets visuels temporaires pour améliorer le feedback visuel du jeu.

### Fichiers concernés
- `Client/src/Utils/VisualEffects.cpp`
- `Client/include/Utils/VisualEffects.hpp`

### Fonctionnalités
- **NukeExplosionEffect** : Animation d'explosion nucléaire plein écran
  - 8 frames de 48×63 pixels
  - Échelle 8.0x, vitesse 0.15s/frame
  - Position : centre + 200px en X
  - Déclenchée lors de l'activation du power-up Nuke

- **BossExplosionEffect** : Animation d'explosion de boss
  - 6 frames de 32×32 pixels
  - Échelle 8.0x, vitesse 0.1s/frame
  - Déclenchée à la mort d'un BOSS1 ou BOSS2

### Utilisation
```cpp
// Dans InitController.cpp
_effects_manager.addBossExplosion(boss_x, boss_y);
_effects_manager.addNukeExplosion(window_width, window_height);

// Dans la boucle de jeu
_effects_manager.update();
_effects_manager.render(window);
```

---

## 🎮 Mode Infini Amélioré

### Description
Mode de jeu infini avec difficulté progressive et spawn de boss multiples.

### Fichiers concernés
- `Server/src/Gameplay/Levels/InfiniteLevel.cpp`
- `Server/include/Gameplay/Levels/InfiniteLevel.hpp`

### Fonctionnalités

#### Boss1 (Type BOSS1)
- **Fréquence de spawn** : Toutes les 60 secondes (minimum 30s)
- **Protection** : Entouré de coraux défensifs (orientation Up/Down)
- **Un seul actif** : Impossible de spawn si un Boss1 existe déjà
- **Spawn ralenti** : Intervalle réduit selon nombre de joueurs
- **Coraux** : 6 coraux autour du boss, alternance haut/bas

#### Boss2 (Type BOSS2)
- **Fréquence de spawn** : Toutes les 90 secondes (minimum 60s)
- **Condition** : Ne peut apparaître que si Boss1 est mort
- **Pattern de tir** : Zigzag, Circle, Spiral
- **Mouvement** : Vitesse -140px/s, mouvement vertical sinusoïdal (amplitude 50px)

#### Difficulté progressive
- **Multiplicateur joueurs** : 1.0 + (joueurs - 1) × 0.4
- **Vitesse ennemis** : Augmente jusqu'à 2.5× la vitesse de base
- **Intervalle spawn** : Réduit progressivement (minimum 20% de l'intervalle de base)
- **Max ennemis** : 30 × multiplicateur (plafonné à 50)

#### Power-ups
- **Types** : Shield, Speed, Damage, Health, Nuke
- **Fréquence** : Toutes les 25-30 secondes
- **Position** : Aléatoire en Y (100-600px), spawn à droite de l'écran


#### Touches personnalisabales
  - **Utilisation** : Fichier `Client/InputConfig.json`
  - **Exemple** :
    ```json
    {
      "MOVE_UP": "Z",
      "MOVE_DOWN": "S",
      "MOVE_LEFT": "Q",
      "MOVE_RIGHT": "D",
      "SHOOT_BASIC": "SPACE",
      "SHOOT_ROCKET": "A",
      "SHOOT_HEAVY": "E",
      "SHOOT_LASER": "R",
      "SHOOT_CHARGED_MISSILE": "F"
    }
    ```
---

## 🎩 Système de Chapeaux

### Description
Système de cosmétiques permettant aux joueurs d'équiper des chapeaux sur leurs vaisseaux.

### Fichiers concernés
- `Client/src/Controller/InitController.cpp`
- `Client/src/ECS/ECSManager.cpp`
- `Server/src/Network/MessageHandler.cpp`
- `Common/Components.hpp`

### Composants
- **HatData** : Stocké sur l'entité joueur
  - `uint8_t hat_id` : 0 = aucun chapeau, 1-11 = ID du chapeau
- **HatEntity** : Tag pour l'entité chapeau
  - `int owner_id` : ID réseau du joueur propriétaire

### Fonctionnement
1. Joueur sélectionne un chapeau dans le shop (lobby)
2. Serveur synchronise via message `PLAYER_HATS` (0x18)
3. Client crée une entité chapeau avec offset de position
4. Chapeau suit automatiquement le joueur

### Offset de position
- **X** : 0.0f (centré)
- **Y** : -20.0f (au-dessus du vaisseau)

### Textures
- 11 chapeaux disponibles dans `assets/hats/`
- Synchronisés en réseau pour tous les joueurs

---

## 📊 Compteur de Stage

### Description
Affichage du stage actuel basé sur le nombre d'ennemis tués.

### Fichiers concernés
- `Client/src/Gameplay/InGame/BaseGame.cpp`

### Calcul
```cpp
_boss_stage = 1 + (_enemies_killed / 50);
```

### Affichage
- **Position** : Haut à droite de l'écran
- **Format** : "Stage : X"
- **Incrémentation** : Tous les 50 ennemis tués

---

## 🚀 Nouveaux Types de Missiles

### Description
Ajout de nouveaux types de missiles avec mécaniques spécifiques.

### Types ajoutés

#### Laser (Type 5 - Touche R)
- Traverse les ennemis sans être détruit
- Dégâts continus
- Animation spécifique

#### Missile Chargé (Type 7 - Touche F)
- Version améliorée du missile basique
- Dégâts augmentés
- Explosion personnalisée (explode3.png)

#### Boss Missiles
- **BossMissile (Type 4)** : Missile du Boss1, ciblé vers les joueurs
- **Boss2Missile (Type 6)** : Missile du Boss2, patterns complexes

### Animation d'explosion
- Missile chargé utilise `explode3.png` au lieu de `explode1.png`
- Animation plus impressionnante pour feedback visuel

---

## 🎯 Amélioration du HUD

### Fichiers concernés
- `Client/src/Gameplay/InGame/BaseGame.cpp`

### Informations affichées
- **Temps écoulé** : Format MM:SS
- **Ennemis tués** : Compteur total
- **Stage actuel** : Basé sur kills / 50
- **Niveau** : Toujours 1 en mode infini
- **Vague** : Non utilisé en mode infini (0/0)

### Position
Coin supérieur droit de l'écran avec fond semi-transparent.

---

## 🔧 Corrections et Optimisations

### Positionnement des Chapeaux
- **Problème** : Offset incorrect après centrage de la hitbox
- **Solution** : Offset ajusté à (0.0f, -20.0f) pour centrage correct

### Explosions de Boss
- **Problème** : Explosions non déclenchées lors de la mort des boss
- **Solution** : Callback ajouté dans `setOnEnemyHit` pour détecter `remaining_hp == 0`

### Animation de Nuke
- **Décalage** : Position ajustée de +200px en X pour meilleur centrage visuel

---

## 📝 Messages Réseau Ajoutés

### POWERUP_SPAWN (0x1A)
Annonce l'apparition d'un power-up.

### POWERUP_COLLECT (0x1B)
Confirmation de collecte d'un power-up.

### PLAYER_SHIELD (0x1C)
État du bouclier d'un joueur (actif/inactif).

### NUKE_ACTIVATION (0x1D)
Activation du power-up Nuke, déclenche l'explosion visuelle.

### BOSS_ANIMATION (0x1E)
Animation d'apparition d'un boss (protection temporaire).

---

## 🎮 Contrôles Étendus

### Nouvelles touches
- **R** : Tir laser traversant (Input 0x08)
- **F** : Missile chargé (Input 0x09)

### Touches existantes
- **Z** : Haut
- **Q** : Gauche
- **S** : Bas
- **D** : Droite
- **SPACE** : Tir basique
- **A** : Tir rocket
- **E** : Tir lourd

---

## 📈 Statistiques de Jeu

### Tracking ajouté
- **Ennemis tués** : Compteur global
- **Temps de jeu** : Chronomètre
- **Stage actuel** : Basé sur progression
- **Power-ups collectés** : Statistiques (non affichées pour l'instant)

---

## 🐛 Bugs Connus Résolus

1. ✅ **Chapeau mal positionné** : Offset corrigé à -20px en Y
2. ✅ **Boss explosions manquantes** : Callback ajouté dans collision system
3. ✅ **Boss multiples simultanés** : Vérification `isBoss1Alive()` ajoutée
4. ✅ **Explosion missile chargé** : Sprite sheet `explode3.png` utilisé
5. ✅ **Nuke mal centré** : Position ajustée de +200px en X

---

## 🔮 Fonctionnalités à Venir

- [ ] Menu de sélection de chapeau amélioré
- [ ] Statistiques de fin de partie
- [ ] Leaderboard global
- [ ] Sauvegarde des meilleurs scores
- [ ] Power-ups temporaires visuels (bouclier, vitesse)
- [ ] Effets de particules supplémentaires
- [ ] Sons d'explosion différenciés par type

---

## 📚 Documentation Associée

- [BINARY_PROTOCOL.md](BINARY_PROTOCOL.md) - Protocole réseau complet
- [ECS/STRUCTURE.md](ECS/STRUCTURE.md) - Architecture ECS
- [CallBacksSystem.md](CallBacksSystem.md) - Système de callbacks
- [ERROR_HANDLER.md](ERROR_HANDLER.md) - Gestion d'erreurs

---

**Dernière mise à jour** : 13 janvier 2026  
**Version** : 2.5.0
