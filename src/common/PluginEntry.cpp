/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Generic plugin entry point — single source for create()/getType()
**
** Configured at build time via target_compile_definitions:
**   ARCADE_ENTRY_KIND_GAME  | ARCADE_ENTRY_KIND_GRAPHICAL
**   ARCADE_ENTRY_CLASS         (e.g. arcade::Snake)
**   ARCADE_ENTRY_CLASS_HEADER  (e.g. "arcade/games/Snake.hpp")
*/

#include "arcade/IGame.hpp"
#include "arcade/IGraphical.hpp"

#ifndef ARCADE_ENTRY_CLASS_HEADER
#error "ARCADE_ENTRY_CLASS_HEADER must be defined for plugin entry point"
#endif

#ifndef ARCADE_ENTRY_CLASS
#error "ARCADE_ENTRY_CLASS must be defined for plugin entry point"
#endif

#if !defined(ARCADE_ENTRY_KIND_GAME) && !defined(ARCADE_ENTRY_KIND_GRAPHICAL)
#error "Define ARCADE_ENTRY_KIND_GAME or ARCADE_ENTRY_KIND_GRAPHICAL"
#endif

#if defined(ARCADE_ENTRY_KIND_GAME) && defined(ARCADE_ENTRY_KIND_GRAPHICAL)
#error "Only one of ARCADE_ENTRY_KIND_GAME / ARCADE_ENTRY_KIND_GRAPHICAL must be defined"
#endif

#include ARCADE_ENTRY_CLASS_HEADER

extern "C"
{
#if defined(ARCADE_ENTRY_KIND_GAME)
    arcade::IGame *create()
    {
        return new ARCADE_ENTRY_CLASS();
    }

    const char *getType()
    {
        return "game";
    }
#else
    arcade::IGraphical *create()
    {
        return new ARCADE_ENTRY_CLASS();
    }

    const char *getType()
    {
        return "graphical";
    }
#endif
}
