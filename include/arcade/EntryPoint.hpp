/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Entry point declarations for shared libraries
*/

#ifndef ARCADE_ENTRYPOINT_HPP
#define ARCADE_ENTRYPOINT_HPP

#include "arcade/IGame.hpp"
#include "arcade/IGraphical.hpp"

namespace arcade
{
    namespace entry
    {
        template<typename T>
        IGame *makeGame();

        template<typename T>
        IGraphical *makeGraphical();

        const char *gameType();
        const char *graphicalType();
    }
}

#endif // ARCADE_ENTRYPOINT_HPP
