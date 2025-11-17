# R-Type

Projet R-Type - Implémentation serveur/client en UDP avec SFML

## Prérequis

- CMake 3.16 ou supérieur
- Compilateur C++17 (GCC, Clang, MSVC)
- Git

### Installation des dépendances

#### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install cmake g++ libsfml-dev
```

#### macOS
```bash
brew install cmake sfml
```

#### Windows
- Installez CMake depuis https://cmake.org/download/
- Installez Visual Studio 2019 ou supérieur avec support C++
- SFML sera automatiquement téléchargé par CMake

## Compilation

### Configuration et build
```bash
# Créer un dossier de build
mkdir build && cd build

# Configurer le projet
cmake ..

# Compiler (Linux/macOS)
make

# Compiler (Windows avec Visual Studio)
cmake --build . --config Release
```

### Build rapide
```bash
# Linux/macOS
mkdir build && cd build && cmake .. && make

# Windows
mkdir build && cd build && cmake .. && cmake --build . --config Release
```

## Utilisation

### Lancer le serveur
```bash
# Depuis la racine du projet (après compilation)
./r-type_server <port> [-d]

# Exemple
./r-type_server 4242
```

### Lancer le client
```bash
# Depuis la racine du projet (après compilation)
./r-type_client [-d]
```

### Scripts de lancement
```bash
# Build automatique
./build.sh

# Lancement interactif (serveur/client)
./run.sh
```

Le client ouvrira une fenêtre SFML où vous pourrez:
1. Entrer l'adresse IP du serveur (par défaut: 127.0.0.1)
2. Cliquer sur "Connecter" pour se connecter au serveur
3. Une fois connecté, vous verrez l'écran de jeu affichant votre ID client

## Architecture

### Serveur UDP
- Écoute sur le port spécifié
- Gère les connexions clients via UDP
- Envoie "HELLO\r\n" à chaque nouveau client
- Attribue un ID unique à chaque client
- Affiche les messages reçus et envoyés dans la console

### Client SFML
- Fenêtre de connexion pour saisir l'IP du serveur
- Connexion UDP au serveur
- Réception du message "HELLO\r\n"
- Fenêtre de jeu affichant les informations de connexion
- Affiche les messages reçus et envoyés dans la console

## Protocole

Messages client -> serveur:
- `CONNECT\r\n` : Demande de connexion
- `PING\r\n` : Ping

Messages serveur -> client:
- `HELLO\r\n` : Message de bienvenue
- `ID:<id>\r\n` : Attribution d'un ID client
- `PONG\r\n` : Réponse au ping
