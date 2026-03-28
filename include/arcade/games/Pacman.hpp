/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Pacman game
*/

#ifndef ARCADE_PACMAN_HPP
#define ARCADE_PACMAN_HPP

#include <vector>
#include <string>
#include "arcade/IGame.hpp"

namespace arcade
{
    struct PacPos {
        int x, y;
        bool operator==(const PacPos &o) const { return x == o.x && y == o.y; }
    };

    enum class GhostMode { Chase, Frightened };

    struct Ghost {
        PacPos pos;
        PacPos dir;
        GhostMode mode;
        float frightenTimer;
        float moveTimer;
        bool inHouse; // true = dans la ghost house
        float releaseTimer; // secondes avant de sortir de la house
    };

    class Pacman : public IGame {
    public:
        Pacman();
        ~Pacman() = default;

        void init() override;
        void handleEvent(const Event &event) override;
        void update(float deltaTime) override;
        GameState getState() const override;
        std::string getName() const override;

    private:
        void movePlayer();
        void moveGhost(Ghost &ghost);
        void checkCollisions();
        void buildState();
        // forGhost=true : seul '#' bloque | forGhost=false : '#','@','D' bloquent
        bool isWall(int x, int y, bool forGhost = false) const;

        std::vector<std::string> _map;
        int _totalPellets;
        int _pelletsEaten;

        PacPos _playerPos;
        PacPos _playerDir;
        PacPos _nextDir;
        float _playerTimer;
        int _lives;

        std::vector<Ghost> _ghosts;
        std::vector<PacPos> _ghostStarts;

        int _gameOverOption;
        GameState _state;
    };
}

#endif // ARCADE_PACMAN_HPP
