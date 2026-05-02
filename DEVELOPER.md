# Documentation Développeur - Arcade

Ce document explique l’architecture du projet et la marche à suivre pour ajouter des jeux ou des bibliothèques graphiques.

## 1) Vue d’ensemble

Le projet est séparé en 3 couches:
- **Core**: charge dynamiquement les `.so`, orchestre la boucle, gère pause/menu/switch.
- **Game plugins**: implémentent `arcade::IGame` et produisent un `GameState`.
- **Graphical plugins**: implémentent `arcade::IGraphical` et rendent le `GameState`.

### Dossiers principaux
- `src/core/`: moteur principal (`Core`, `DLLoader`, `main`)
- `src/games/`: jeux (`menu`, `snake`, `pacman`)
- `src/graphicals/`: libs graphiques (`ncurses`, `sdl2`, `sfml`)
- `src/common/PluginEntry.cpp`: point d’entrée plugin générique
- `include/arcade/`: interfaces et types partagés
- `src/asset/`: ressources (sprites, sons)

## 2) Contrat plugin (obligatoire)

Chaque `.so` doit exposer:
- `create()`
- `getType()` qui retourne `"game"` ou `"graphical"`

Ce contrat est fourni par `src/common/PluginEntry.cpp` et configuré via `CMakeLists.txt`.

## 3) Interfaces à respecter

### IGame
Fichier: `include/arcade/IGame.hpp`
- `init()`
- `handleEvent(const Event &)`
- `update(float dt)`
- `GameState getState() const`
- `std::string getName() const`

### IGraphical
Fichier: `include/arcade/IGraphical.hpp`
- `init()`
- `close()`
- `std::vector<Event> pollEvents()`
- `clear()`
- `render(const GameState &)`
- `display()`
- `std::string getName() const`

## 4) Flux d’exécution

1. `main` choisit une lib graphique de départ.
2. `Core` scanne `./lib` et classe les `.so` via `DLLoader::getType()`.
3. `Core` charge un `IGraphical` + le jeu `menu`.
4. Le menu peut demander:
   - un changement de jeu (`requestedGame`)
   - un changement de lib (`requestedGraphical`)
5. En partie, `ESC` ouvre le menu pause (resume/change lib/menu/quit).

## 5) Ajouter un nouveau jeu

Exemple: `Tetris`

### Étape A - Header
Créer `include/arcade/games/Tetris.hpp` avec une classe qui implémente `IGame`.

### Étape B - Source
Créer `src/games/tetris/Tetris.cpp`.
Le jeu doit:
- gérer ses entrées via `Event` dans `handleEvent`
- mettre à jour sa logique dans `update`
- remplir `GameState` dans `getState` (drawables, score, gameOver, title...)

### Étape C - CMake
Ajouter la cible dans `CMakeLists.txt`:

```cmake
add_library(arcade_tetris SHARED
    src/games/tetris/Tetris.cpp
    src/common/PluginEntry.cpp
)
target_include_directories(arcade_tetris PRIVATE include/)
target_compile_definitions(arcade_tetris PRIVATE
    ARCADE_ENTRY_KIND_GAME
    ARCADE_ENTRY_CLASS=arcade::Tetris
    ARCADE_ENTRY_CLASS_HEADER=\"arcade/games/Tetris.hpp\"
)
set_target_properties(arcade_tetris PROPERTIES PREFIX "")
```

### Étape D - Build
```bash
make
```

Le jeu sera détecté automatiquement par le menu/core si la `.so` est dans `lib/`.

## 6) Ajouter une nouvelle lib graphique

Exemple: `RaylibDisplay`

### Étape A - Header
Créer `include/arcade/graphicals/RaylibDisplay.hpp` qui implémente `IGraphical`.

### Étape B - Source
Créer `src/graphicals/raylib/RaylibDisplay.cpp`.
La lib doit:
- convertir les entrées natives vers `arcade::Event`
- afficher le `GameState` (menu, pause, snake, pacman, game over)

### Étape C - CMake
Ajouter:

```cmake
add_library(arcade_raylib SHARED
    src/graphicals/raylib/RaylibDisplay.cpp
    src/common/PluginEntry.cpp
)
target_include_directories(arcade_raylib PRIVATE include/)
# target_link_libraries(...) selon la techno

target_compile_definitions(arcade_raylib PRIVATE
    ARCADE_ENTRY_KIND_GRAPHICAL
    ARCADE_ENTRY_CLASS=arcade::RaylibDisplay
    ARCADE_ENTRY_CLASS_HEADER=\"arcade/graphicals/RaylibDisplay.hpp\"
)
set_target_properties(arcade_raylib PROPERTIES PREFIX "")
```

## 7) Convention d’événements

Les entrées passent par `include/arcade/Event.hpp` (`enum class Key`).

Événements système (capturés par Core):
- `NextGraphics`, `NextGame`, `RestartGame`, `GoToMenu`, `Quit`, `Escape`

Le reste est transmis aux jeux.

## 8) GameState: ce que doit remplir un jeu

Le minimum en jeu:
- `drawables`
- `score`
- `isGameOver`
- `gameTitle`
- `mapWidth`, `mapHeight`

Pour revenir au menu:
- `goToMenu = true`

Pour switch depuis le menu:
- `requestedGame`
- `requestedGraphical`
- `playerName`

## 9) Règles projet importantes

- Ne pas casser les signatures de `IGame` / `IGraphical`.
- Garder les exports plugin via `PluginEntry.cpp` (pas de duplication par plugin).
- Les ressources doivent être relatives (`src/asset/...`) pour rester portables.
- Tester au moins une fois avec plusieurs libs graphiques.
- Éviter le code inutile/superflu: supprimer les chemins morts et doublons.

## 10) Build & exécution rapide

```bash
make
./arcade ./lib/arcade_sfml.so
```

Autres démarrages:
```bash
./arcade ./lib/arcade_sdl2.so
./arcade ./lib/arcade_ncurses.so
```

## 11) Interop avec d’autres groupes

Pour qu’un autre groupe branche vos libs chez eux, fournir:
- `include/arcade/` (interfaces + types partagés)
- vos `.so` dans `lib/`
- cette doc + README

Leur core doit respecter le même contrat `create/getType`.
