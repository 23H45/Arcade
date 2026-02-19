/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Abstract drawable objects for rendering
*/

#ifndef ARCADE_DRAWABLE_HPP
#define ARCADE_DRAWABLE_HPP

#include <string>
#include "Color.hpp"

namespace arcade
{

    enum class DrawableType
    {
        Rectangle,
        Text,
        Circle
    };

    struct Drawable
    {
        DrawableType type = DrawableType::Rectangle;

        int x = 0;
        int y = 0;

        int width = 1;
        int height = 1;

        Color color = Color::white();
        std::string text;
        char asciiChar = '#';
        std::string spritePath;
    };
}

#endif // ARCADE_DRAWABLE_HPP