/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Game state shared between game and core
*/

#ifndef ARCADE_GAMESTATE_HPP
#define ARCADE_GAMESTATE_HPP

#include <vector>
#include <string>
#include "Drawable.hpp"

namespace arcade {

    struct GameState
    {
        std::vector<Drawable> drawables;

        int score = 0;

        bool isGameOver = false;
        bool hasWon = false;
        bool goToMenu = false;
        int  gameOverOption = 0;     // 0 = Rejouer, 1 = Menu

        std::string gameTitle;

        int mapWidth  = 20;
        int mapHeight = 20;

        bool isMenu = false;

        // Données structurées pour le rendu du menu (remplies par Menu game)
        std::vector<std::string> menuGameNames;
        std::vector<std::string> menuGraphicalNames;
        int  menuSelectedGame = 0;
        int  menuSelectedGraphical = 0;
        int  menuSelectedSwitch = 0;     // 3rd panel: switch display now
        int  menuFocusedPanel = 0;  // 0 = jeux, 1 = graphiques, 2 = affichage
        std::string menuPlayerName;

        // Scoreboard display (rempli par Menu)
        struct ScoreEntry { std::string name; int score; };
        std::vector<ScoreEntry> menuSnakeScores;
        std::vector<ScoreEntry> menuPacmanScores;
        std::string menuWarning;   // message d'erreur (pseudo manquant, etc.)

        // Menu game → Core communication
        std::string requestedGame;
        std::string requestedGraphical;
        std::string playerName;

        // Pause menu (piloté par Core)
        bool isPauseMenu = false;
        int  pauseOption = 0; // 0=Resume, 1=Change lib, 2=Menu, 3=Quit
        std::string pauseCurrentGraphical;
        std::vector<std::string> pauseGraphicalNames;
        bool pauseSelectingGraphical = false;
        int  pauseSelectedGraphical = 0;
    };
}

#endif // ARCADE_GAMESTATE_HPP
