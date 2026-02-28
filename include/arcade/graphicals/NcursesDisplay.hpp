/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** NCurses graphical library
*/

#ifndef ARCADE_NCURSES_DISPLAY_HPP
#define ARCADE_NCURSES_DISPLAY_HPP

#include "arcade/IGraphical.hpp"

namespace arcade
{
    class NcursesDisplay : public IGraphical {
    public:
        NcursesDisplay();
        ~NcursesDisplay();

        void init() override;
        void close() override;
        std::vector<Event> pollEvents() override;
        void clear() override;
        void render(const GameState &state) override;
        void display() override;
        std::string getName() const override;

    private:
        void renderMenu(const GameState &state);
        void renderGameOver(const GameState &state);

        int _width;
        int _height;
        std::string _name;
    };
}

#endif // ARCADE_NCURSES_DISPLAY_HPP
