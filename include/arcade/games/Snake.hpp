/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Snake game
*/

#ifndef ARCADE_SNAKE_HPP
#define ARCADE_SNAKE_HPP

#include <deque>
#include "arcade/IGame.hpp"

namespace arcade
{
    enum class Direction { Up, Down, Left, Right };

    struct Position {
        int x;
        int y;
        bool operator==(const Position &o) const { return x == o.x && y == o.y; }
    };

    class Snake : public IGame {
    public:
        Snake();
        ~Snake() = default;

        void init() override;
        void handleEvent(const Event &event) override;
        void update(float deltaTime) override;
        GameState   getState() const override;
        std::string getName() const override;

    private:
        void move();
        void placeFood();
        void buildState();

        std::deque<Position> _body;
        Position _food;
        Direction _dir;
        Direction _nextDir;
        float _speed;
        float _timer;
        int _gameOverOption; // 0 = Rejouer, 1 = Menu
        GameState _state;
    };
}

#endif // ARCADE_SNAKE_HPP
