/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Common color representation
*/

#ifndef ARCADE_COLOR_HPP
#define ARCADE_COLOR_HPP

namespace arcade
{

    struct Color
    {
        unsigned char r = 255;
        unsigned char g = 255;
        unsigned char b = 255;
        unsigned char a = 255;

        static Color white() { return {255, 255, 255, 255}; }
        static Color black() { return {0,   0,   0,   255}; }
        static Color red() { return {255, 0,   0,   255}; }
        static Color green() { return {0,   255, 0,   255}; }
        static Color blue() { return {0,   0,   255, 255}; }
        static Color yellow() { return {255, 255, 0,   255}; }
        static Color cyan() { return {0,   255, 255, 255}; }
        static Color magenta() { return {255, 0,   255, 255}; }
    };
}

#endif // ARCADE_COLOR_HPP