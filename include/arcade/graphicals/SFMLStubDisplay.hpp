/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Fallback graphical library used when SFML is unavailable
*/

#ifndef ARCADE_SFML_STUB_DISPLAY_HPP
#define ARCADE_SFML_STUB_DISPLAY_HPP

#include <string>
#include <vector>
#include "arcade/IGraphical.hpp"

namespace arcade
{
    class SFMLStubDisplay : public IGraphical
    {
    public:
        SFMLStubDisplay() = default;
        ~SFMLStubDisplay() override = default;

        void init() override {}
        void close() override {}
        std::vector<Event> pollEvents() override { return {}; }
        void clear() override {}
        void render(const GameState &) override {}
        void display() override {}
        std::string getName() const override { return "sfml"; }
    };
}

#endif // ARCADE_SFML_STUB_DISPLAY_HPP
