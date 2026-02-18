/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Abstract graphical library interface
*/

#ifndef ARCADE_IGRAPHICAL_HPP
#define ARCADE_IGRAPHICAL_HPP

#include <vector>
#include <string>
#include "Event.hpp"
#include "GameState.hpp"

namespace arcade
{
    class IGraphical
    {
    public:
        virtual ~IGraphical() = default;

        virtual void init() = 0;
        virtual void close() = 0;
        virtual std::vector<Event> pollEvents() = 0;
        virtual void clear() = 0;
        virtual void render(const GameState &state) = 0;
        virtual void display() = 0;
        virtual std::string getName() const = 0;
    };
}

#endif // ARCADE_IGRAPHICAL_HPP
