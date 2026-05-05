# Arcade

> Plateforme de jeux rétro modulaire en C++17, avec chargement dynamique de bibliothèques graphiques et de jeux via `.so`.

Projet **G-OOP-400 — Arcade** (Epitech, Tek2, 2026).

[![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![Build](https://img.shields.io/badge/build-CMake%20%2F%20Make-success)](https://cmake.org/)
[![Platforms](https://img.shields.io/badge/platforms-Linux%20%7C%20macOS-lightgrey)]()

---

## Sommaire

1. [Aperçu](#1-aperçu)
2. [Architecture](#2-architecture)
3. [Prérequis](#3-prérequis)
4. [Compilation](#4-compilation)
5. [Lancement](#5-lancement)
6. [Contrôles](#6-contrôles)
7. [Structure du projet](#7-structure-du-projet)
8. [Contrat plugin (.so)](#8-contrat-plugin-so)
9. [Ajouter un jeu / une lib graphique](#9-ajouter-un-jeu--une-lib-graphique)
10. [Dépannage](#10-dépannage)
11. [Auteurs](#11-auteurs)

---

## 1. Aperçu

Arcade est une plateforme qui charge **dynamiquement** des bibliothèques de jeux et de rendu. Le binaire `arcade` ne dépend d'aucune lib graphique au moment du link : tout est résolu par `dlopen()` à l'exécution. Cela permet de :

- changer de **lib graphique** en plein jeu (ncurses ↔ SDL2 ↔ SFML),
- changer de **jeu** sans relancer le programme,
- ajouter de nouveaux jeux / nouveaux moteurs de rendu sans toucher au core.

### Jeux livrés
- **Snake** — `arcade_snake.so`
- **Pacman** — `arcade_pacman.so`
- **Menu** — `arcade_menu.so` (utilisé comme "jeu" pour la home)

### Libs graphiques livrées
- **ncurses** — `arcade_ncurses.so`
- **SDL2** — `arcade_sdl2.so`
- **SFML** — `arcade_sfml.so`

---

## 2. Architecture

```
                  +-----------------------------+
                  |        ./arcade (core)      |
                  |  - dlopen / dlsym / dlclose |
                  |  - boucle principale        |
                  |  - pause / switch lib & jeu |
                  +--------------+--------------+
                                 |
                 +---------------+----------------+
                 |                                |
        +--------v--------+              +--------v--------+
        |  IGraphical     |              |     IGame       |
        |  (.so plugins)  |              |  (.so plugins)  |
        +--------+--------+              +--------+--------+
                 |                                |
   ncurses  /  SDL2  /  SFML            menu  /  snake  /  pacman
```

Le **Core** ne connaît que les interfaces `IGame` et `IGraphical`. Tout le reste est dans des `.so` chargés à chaud depuis `./lib/`.

---

## 3. Prérequis

### Linux (Debian / Ubuntu / Fedora)
```bash
# Debian / Ubuntu
sudo apt update
sudo apt install -y build-essential cmake libncurses-dev \
                    libsdl2-dev libsdl2-ttf-dev libsfml-dev

# Fedora
sudo dnf install -y gcc-c++ cmake ncurses-devel \
                    SDL2-devel SDL2_ttf-devel SFML-devel
```

### macOS (Homebrew)
```bash
brew install cmake ncurses sdl2 sdl2_ttf sfml
```

> Le projet est testé sur **macOS (Clang)** et **Fedora (GCC)**. La sortie est forcée en `.so` même sur macOS pour respecter le sujet.

---

## 4. Compilation

```bash
make            # build complet (core + libs graphiques + jeux)
make core       # core seul (binaire ./arcade)
make graphicals # ncurses + SDL2 + SFML
make games      # snake + pacman + menu
make re         # fclean + all
make clean      # nettoie les objets CMake
make fclean     # supprime build/, ./arcade et lib/*.so
```

Sortie attendue :
- binaire `./arcade` à la racine,
- `./lib/arcade_*.so` pour chaque jeu / lib graphique.

---

## 5. Lancement

Depuis la racine du dépôt :

```bash
./arcade ./lib/arcade_sfml.so
./arcade ./lib/arcade_sdl2.so
./arcade ./lib/arcade_ncurses.so
```

Le programme retourne **84** si :
- mauvais nombre d'arguments,
- l'argument n'est pas une lib graphique valide.

---

## 6. Contrôles

### Globaux (interceptés par le Core)

| Touche      | Effet                                          |
|-------------|------------------------------------------------|
| `TAB` / `1` | Lib graphique suivante                         |
| `4`         | Lib graphique suivante (alias)                 |
| `2`         | Jeu suivant                                    |
| `3`         | Restart du jeu courant                         |
| `5`         | Retour au menu principal                       |
| `ESC`       | En jeu : ouvre la pause — Au menu : quitter    |

### Menu principal

| Touche       | Effet                                        |
|--------------|----------------------------------------------|
| `↑` / `↓`    | Sélection dans le panneau actif              |
| `←` / `→`    | Changer de panneau                           |
| `Entrée`     | Valider                                      |
| `A-Z`        | Saisie du pseudo                             |
| `Backspace`  | Supprimer un caractère                       |

### En jeu

- **Snake** : `↑ ↓ ← →`
- **Pacman** : `↑ ↓ ← →`

### Menu pause

`↑/↓` pour naviguer, `Entrée` pour valider, `ESC` pour reprendre.
Options : **REPRENDRE · CHANGER LIB · MENU · QUITTER**.

---

## 7. Structure du projet

```
.
├── arcade                  # binaire produit
├── CMakeLists.txt          # build principal (CMake)
├── Makefile                # wrapper Make → CMake
├── include/arcade/         # interfaces & types partagés
│   ├── IGame.hpp
│   ├── IGraphical.hpp
│   ├── GameState.hpp
│   ├── Event.hpp
│   ├── core/  games/  graphicals/
├── src/
│   ├── core/               # Core, DLLoader, Scoreboard, main
│   ├── common/             # PluginEntry.cpp (export générique)
│   ├── games/              # menu / snake / pacman
│   ├── graphicals/         # ncurses / sdl2 / sfml
│   └── asset/              # sprites & sons
├── lib/                    # .so générés
├── scores.dat              # scoreboard persistant
└── DEVELOPER.md            # doc dev (ajout de jeux/libs)
```

> Convention équipe : tous les `.hpp` dans `include/arcade/`, tous les `.cpp` dans `src/`. Jamais de mélange.

---

## 8. Contrat plugin (.so)

Chaque `.so` doit exposer deux symboles C :

```cpp
extern "C" void *create();        // retourne IGame* ou IGraphical*
extern "C" const char *getType(); // "game" ou "graphical"
```

Ces exports sont centralisés dans [`src/common/PluginEntry.cpp`](src/common/PluginEntry.cpp) et configurés au build via des `target_compile_definitions` (`ARCADE_ENTRY_KIND_*`, `ARCADE_ENTRY_CLASS`, `ARCADE_ENTRY_CLASS_HEADER`).

Le Core scanne `./lib/`, classe chaque `.so` via `getType()`, puis instancie ce qu'il faut au démarrage et au switch.

`ldd ./arcade` ne montre **aucune** dépendance aux libs graphiques ni aux jeux : tout passe par `dlopen()`.

---

## 9. Ajouter un jeu / une lib graphique

Procédure complète (header, source, cible CMake) dans [DEVELOPER.md](DEVELOPER.md).

Vue rapide :

1. Créer `include/arcade/games/MonJeu.hpp` qui implémente `IGame` (ou `include/arcade/graphicals/MaLib.hpp` pour `IGraphical`).
2. Créer le `.cpp` correspondant dans `src/games/monjeu/` (ou `src/graphicals/malib/`).
3. Ajouter la cible dans `CMakeLists.txt` avec les `target_compile_definitions` qui pointent vers la classe et son header.
4. `make` : le `.so` apparaît dans `lib/` et est détecté automatiquement.

---

## 10. Dépannage

| Symptôme | Piste |
|---|---|
| `no graphical library found in ./lib` | Vérifier que `make` a produit les `.so` dans `lib/`. |
| Crash / écran noir au démarrage | Dépendances système manquantes (SFML / SDL2 / ncurses). |
| ncurses ne reçoit pas le clavier | Cliquer dans le terminal pour récupérer le focus. |
| Build échoue sur Linux | S'assurer d'être en GCC ≥ 9 avec `-fno-gnu-unique` (déjà géré côté CMake). |

---

## 11. Auteurs

Projet réalisé en équipe à **Epitech (Tek2)** — promotion 2026.

- Sakhr Lameiti — [@sakhr-tech](https://github.com/sakhr-tech)
- Louis Vasselin — [@louisvasselin](https://github.com/louisvasselin)
- Yassine

---

*Projet académique, distribué tel quel à des fins pédagogiques.*
