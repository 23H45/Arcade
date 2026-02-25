/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Generic plugin entry point implementation
*/

#include "arcade/EntryPoint.hpp"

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

namespace arcade
{
    namespace entry
    {
        template<typename T>
        IGame *makeGame()
        {
            return new T();
        }

        template<typename T>
        IGraphical *makeGraphical()
        {
            return new T();
        }

        const char *gameType()
        {
            return "game";
        }

        const char *graphicalType()
        {
            return "graphical";
        }
    }
}

extern "C"
{
#if defined(ARCADE_ENTRY_KIND_GAME)
    arcade::IGame *create()
    {
        return arcade::entry::makeGame<ARCADE_ENTRY_CLASS>();
    }
#else
    arcade::IGraphical *create()
    {
        return arcade::entry::makeGraphical<ARCADE_ENTRY_CLASS>();
    }
#endif

    const char *getType()
    {
#if defined(ARCADE_ENTRY_KIND_GAME)
        return arcade::entry::gameType();
#else
        return arcade::entry::graphicalType();
#endif
    }
}
