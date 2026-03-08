/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Snake game implementation
*/

#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <string>
#include "arcade/games/Snake.hpp"


static const int MAP_W = 30;
static const int MAP_H = 20;

namespace arcade
{
    Snake::Snake()
        : _food({0, 0}), _dir(Direction::Right), _nextDir(Direction::Right),
          _speed(0.15f), _timer(0.0f), _gameOverOption(0)
    {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        _state.mapWidth  = MAP_W;
        _state.mapHeight = MAP_H;
        _state.gameTitle = "Snake";
    }

    void Snake::init()
    {
        _body.clear();
        _dir = Direction::Right;
        _nextDir = Direction::Right;
        _speed = 0.15f;
        _timer = 0.0f;
        _gameOverOption = 0;

        int cx = MAP_W / 2;
        int cy = MAP_H / 2;
        for (int i = 0; i < 4; i++)
            _body.push_back({cx - i, cy});

        _state.score = 0;
        _state.isGameOver = false;
        _state.hasWon = false;
        _state.goToMenu = false;
        _state.gameOverOption = 0;

        placeFood();
        buildState();
    }

    void Snake::handleEvent(const Event &event)
    {
        if (_state.isGameOver) {
            if (event.key == Key::Up || event.key == Key::Down) {
                _gameOverOption = 1 - _gameOverOption;
                _state.gameOverOption = _gameOverOption;
                buildState();
            } else if (event.key == Key::Enter) {
                if (_gameOverOption == 0)
                    init();
                else
                    _state.goToMenu = true;
            }
            return;
        }

        switch (event.key) {
            case Key::Up:
                if (_dir != Direction::Down) _nextDir = Direction::Up; break;
            case Key::Down:
                if (_dir != Direction::Up) _nextDir = Direction::Down; break;
            case Key::Left:
                if (_dir != Direction::Right) _nextDir = Direction::Left; break;
            case Key::Right:
                if (_dir != Direction::Left) _nextDir = Direction::Right; break;
            default: break;
        }
    }

    void Snake::update(float deltaTime)
    {
        if (_state.isGameOver)
            return;

        _timer += deltaTime;
        if (_timer < _speed)
            return;

        _timer = 0.0f;
        _dir = _nextDir;
        move();
        buildState();
    }

    void Snake::move()
    {
        Position head = _body.front();

        switch (_dir) {
            case Direction::Up: head.y -= 1; break;
            case Direction::Down: head.y += 1; break;
            case Direction::Left: head.x -= 1; break;
            case Direction::Right: head.x += 1; break;
        }

        if (head.x < 0 || head.x >= MAP_W || head.y < 0 || head.y >= MAP_H) {
            _state.isGameOver = true;
            return;
        }

        for (const auto &seg : _body) {
            if (head == seg) {
                _state.isGameOver = true;
                return;
            }
        }

        _body.push_front(head);

        if (head == _food) {
            _state.score += 10;
            _speed = std::max(0.05f, _speed - 0.002f);
            placeFood();
        } else {
            _body.pop_back();
        }
    }

    void Snake::placeFood()
    {
        Position pos;
        do {
            pos.x = std::rand() % MAP_W;
            pos.y = std::rand() % MAP_H;
        } while (std::find(_body.begin(), _body.end(), pos) != _body.end());
        _food = pos;
    }

    void Snake::buildState()
    {
        _state.drawables.clear();
        if (_state.isGameOver)
            return;

        // Nourriture
        Drawable food;
        food.type = DrawableType::Rectangle;
        food.x = _food.x;
        food.y = _food.y;
        food.asciiChar = '*';
        food.color = {255, 60, 60, 255};
        _state.drawables.push_back(food);

        // Corps
        for (int i = 0; i < (int)_body.size(); i++) {
            Drawable seg;
            seg.type = DrawableType::Rectangle;
            seg.x = _body[i].x;
            seg.y = _body[i].y;

            if (i == 0) {
                switch (_dir) {
                    case Direction::Right: seg.asciiChar = '>'; break;
                    case Direction::Left: seg.asciiChar = '<'; break;
                    case Direction::Up: seg.asciiChar = '^'; break;
                    case Direction::Down: seg.asciiChar = 'v'; break;
                }
                seg.color = {50, 255, 50, 255};
            } else if (i == (int)_body.size() - 1) {
                seg.asciiChar = '.';
                seg.color     = {80, 160, 80, 255};
            } else {
                seg.asciiChar = 'O';
                seg.color = {100, 200, 100, 255};
            }
            _state.drawables.push_back(seg);
        }
    }

    GameState Snake::getState() const
    {
        return _state;
    }

    std::string Snake::getName() const
    {
        return "snake";
    }
}
