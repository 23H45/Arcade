/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Abstract game interface
*/

#ifndef ARCADE_IGAME_HPP
#define ARCADE_IGAME_HPP

#include <string>
#include "Event.hpp"
#include "GameState.hpp"

namespace arcade
{

    class IGame
    {
    public:
        virtual ~IGame() = default;

        virtual void init() = 0;
        virtual void handleEvent(const Event &event) = 0;
        virtual void update(float deltaTime) = 0;
        virtual GameState getState() const = 0;
        virtual std::string getName() const = 0;
    };
}

#endif // ARCADE_IGAME_HPP